// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.
#include "SStoryGraphHelper_Comment.h"
#include "NarraEditorPCH.h"
#include "Widgets/SBoxPanel.h"
#include "Framework/Application/SlateApplication.h"
#include "StoryGraphHelper_Comment.h"
#include "GraphEditorSettings.h"
#include "SGraphPanel.h"
#include "SCommentBubble.h"
#include "TutorialMetaData.h"
#include "Widgets/Text/SInlineEditableTextBlock.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/Nodes/StoryGraphNode.h"
#include "ScopedTransaction.h"
#include "Runtime/Story/Helpers/Comment/StoryHelper_Comment.h"

#define LOCTEXT_NAMESPACE "CommentNode"

namespace SCommentNodeDefs
{

    /** Size of the hit result border for the window borders */
    /* L, T, R, B */
    static const FSlateRect HitResultBorderSize(10, 10, 10, 10);

    /** Minimum resize width for comment */
    static const float MinWidth = 30.0;

    /** Minimum resize height for comment */
    static const float MinHeight = 30.0;

    /** TitleBarColor = CommentColor * TitleBarColorMultiplier */
    static const float TitleBarColorMultiplier = 0.6f;

    /** Titlebar Offset - taken from the widget borders in UpdateGraphNode */
    static const FSlateRect TitleBarOffset(13, 8, -3, 0);
}

void SNStoryGraphHelper_Comment::Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper)
{
    SNStoryGraphHelper::Construct(InArgs, InHelper);
    this->bIsSelected = false;

    // Set up animation
    {
        ZoomCurve = SpawnAnim.AddCurve(0, 0.1f);
        FadeCurve = SpawnAnim.AddCurve(0.15f, 0.15f);
    }

    // Cache these values so they do not force a re-build of the node next tick.
    CachedCommentTitle = GetNodeComment();
    CachedWidth = GraphNode->NodeWidth;

    this->UpdateGraphNode();
}

void SNStoryGraphHelper_Comment::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
{
    SGraphNode::Tick(AllottedGeometry, InCurrentTime, InDeltaTime);

    const FString CurrentCommentTitle = GetNodeComment();
    if (CurrentCommentTitle != CachedCommentTitle)
    {
        CachedCommentTitle = CurrentCommentTitle;
    }

    const int32 CurrentWidth = static_cast<int32>(UserSize.X);
    if (CurrentWidth != CachedWidth)
    {
        CachedWidth = CurrentWidth;
    }

    UNStoryGraphHelper_Comment* CommentNode = CastChecked<UNStoryGraphHelper_Comment>(GraphNode);
    if (CachedFontSize != CommentNode->FontSize)
    {
        UpdateGraphNode();
    }
}

float SNStoryGraphHelper_Comment::GetWrapAt() const
{
    return (float)(CachedWidth - 32.0f);
}

void SNStoryGraphHelper_Comment::OnHelperMoved(const FVector2D& NewPosition, const FVector2D& PositionDelta, FNodeSet& NodeFilter)
{
    SNStoryGraphHelper::OnHelperMoved(NewPosition, PositionDelta, NodeFilter);

    auto* Comment = Cast<UNStoryGraphHelper_Comment>(GetStoryGraphHelper());

    // Now update any nodes which are touching the comment but *not* selected
    // Selected nodes will be moved as part of the normal selection code
    TSharedPtr< SGraphPanel > Panel = GetOwnerPanel();

    for (TArray<UObject*>::TConstIterator NodeIt(Comment->NodesUnderComment); NodeIt; ++NodeIt)
    {
        if (auto* Node = Cast<UEdGraphNode>(*NodeIt))
        {
            if (!Panel->SelectionManager.IsNodeSelected(Node) && !NodeFilter.Find(Node->DEPRECATED_NodeWidget.Pin()))
            {
                NodeFilter.Add(Node->DEPRECATED_NodeWidget.Pin());
                Node->Modify();
                Node->NodePosX += PositionDelta.X;
                Node->NodePosY += PositionDelta.Y;

                if (auto* StoryNode = Cast<UNStoryGraphNode>(Node))
                    StoryNode->SetPosition(StoryNode->GetPosition());
                else if (auto* StoryHelper = Cast<UNStoryGraphHelper>(Node))
                    StoryHelper->SetPosition(StoryHelper->GetPosition());
            }
        }
    }
}

void SNStoryGraphHelper_Comment::UpdateGraphNode()
{
    SNStoryGraphHelper::UpdateGraphNode();

    // Remember if we should be showing the bubble
    UNStoryGraphHelper_Comment* CommentNode = CastChecked<UNStoryGraphHelper_Comment>(GraphNode);

    CommentStyle = FEditorStyle::Get().GetWidgetStyle<FInlineEditableTextBlockStyle>("Graph.CommentBlock.TitleInlineEditableText");
    CommentStyle.EditableTextBoxStyle.Font.Size = CommentNode->FontSize;
    CommentStyle.TextStyle.Font.Size = CommentNode->FontSize;
    CachedFontSize = CommentNode->FontSize;

    bool bIsSet = GraphNode->IsA(UNStoryGraphHelper_Comment::StaticClass());
    this->ContentScale.Bind(this, &SGraphNode::GetContentScale);
    this->GetOrAddSlot(ENodeZone::Center)
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Fill)
        [
            SNew(SBorder)
            .BorderImage(FEditorStyle::GetBrush("Kismet.Comment.Background"))
        .ColorAndOpacity(FLinearColor::White)
        .BorderBackgroundColor(this, &SNStoryGraphHelper_Comment::GetCommentBodyColor)
        .Padding(FMargin(3.0f))
        [
            SNew(SVerticalBox)
            .ToolTipText(this, &SGraphNode::GetNodeTooltip)
        + SVerticalBox::Slot()
        .AutoHeight()
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Top)
        [
            SAssignNew(TitleBar, SBorder)
            .BorderImage(FEditorStyle::GetBrush("Graph.Node.TitleBackground"))
        .BorderBackgroundColor(this, &SNStoryGraphHelper_Comment::GetCommentTitleBarColor)
        .Padding(FMargin(10, 5, 5, 3))
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Center)
        [
            SAssignNew(InlineEditableText, SInlineEditableTextBlock)
            .Style(&CommentStyle)
        .Text(this, &SNStoryGraphHelper_Comment::GetEditableNodeTitleAsText)
        .OnVerifyTextChanged(this, &SNStoryGraphHelper_Comment::OnVerifyNameTextChanged)
        //.OnTextCommitted(this, &SNCommentNode::OnNameTextCommited)
        .OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type InCommitType)
            {
                SNStoryGraphHelper_Comment::OnNameTextCommited(NewText, InCommitType);
            })
        .IsReadOnly(this, &SNStoryGraphHelper_Comment::IsNameReadOnly)
                .IsSelected(this, &SNStoryGraphHelper_Comment::IsSelectedExclusively)
                .WrapTextAt(this, &SNStoryGraphHelper_Comment::GetWrapAt)
                .MultiLine(true)
                .ModiferKeyForNewLine(EModifierKey::Shift)
        ]
        ]
    + SVerticalBox::Slot()
        .AutoHeight()
        .Padding(1.0f)
        [
            ErrorReporting->AsWidget()
        ]
    + SVerticalBox::Slot()
        .AutoHeight()
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Fill)
        [
            // NODE CONTENT AREA
            SNew(SBorder)
            .BorderImage(FEditorStyle::GetBrush("NoBorder"))
        ]
        ]
        ];

    // Create comment bubble
    CommentBubble = SNew(SCommentBubble)
        .GraphNode(GraphNode)
        .Text(this, &SNStoryGraphHelper_Comment::GetNodeComment)
        .OnTextCommitted(this, &SNStoryGraphHelper_Comment::OnNameTextCommited)
        .ColorAndOpacity(this, &SNStoryGraphHelper_Comment::GetCommentBubbleColor)
        .AllowPinning(true)
        .EnableTitleBarBubble(false)
        .EnableBubbleCtrls(false)
        .GraphLOD(this, &SGraphNode::GetCurrentLOD)
        .InvertLODCulling(true)
        .IsGraphNodeHovered(this, &SGraphNode::IsHovered);

    GetOrAddSlot(ENodeZone::TopCenter)
        .SlotOffset(TAttribute<FVector2D>(CommentBubble.Get(), &SCommentBubble::GetOffset))
        .SlotSize(TAttribute<FVector2D>(CommentBubble.Get(), &SCommentBubble::GetSize))
        .AllowScaling(TAttribute<bool>(CommentBubble.Get(), &SCommentBubble::IsScalingAllowed))
        .VAlign(VAlign_Top)
        [
            CommentBubble.ToSharedRef()
        ];
}

void SNStoryGraphHelper_Comment::OnNameTextCommited(const FText& InText, ETextCommit::Type CommitInfo)
{
    if (InText.EqualTo(GraphNode->GetNodeTitle(ENodeTitleType::EditableTitle), ETextComparisonLevel::Quinary))
        return;

    FScopedTransaction const Transaction(LOCTEXT("StoryEditNameComment", "Change comment name"));
    UNStoryGraphHelper_Comment* CommentNode = Cast<UNStoryGraphHelper_Comment>(GraphNode);
    CommentNode->Modify();

    OnTextCommitted.ExecuteIfBound(InText, CommitInfo, GraphNode);

    UpdateErrorInfo();
    if (ErrorReporting.IsValid())
    {
        ErrorReporting->SetError(ErrorMsg);
    }
}

FReply SNStoryGraphHelper_Comment::OnMouseButtonDoubleClick(const FGeometry& InMyGeometry, const FPointerEvent& InMouseEvent)
{
    // If user double-clicked in the title bar area
    if (FindMouseZone(InMyGeometry.AbsoluteToLocal(InMouseEvent.GetScreenSpacePosition())) == CRWZ_TitleBar && IsEditable.Get())
    {
        // Request a rename
        RequestRename();

        // Set the keyboard focus
        if (!HasKeyboardFocus())
        {
            FSlateApplication::Get().SetKeyboardFocus(SharedThis(this), EFocusCause::SetDirectly);
        }

        return FReply::Handled();
    }
    else
    {
        // Otherwise let the graph handle it, to allow spline interactions to work when they overlap with a comment node
        return FReply::Unhandled();
    }
}

int32 SNStoryGraphHelper_Comment::GetSortDepth() const
{
    UNStoryGraphHelper_Comment* CommentNode = Cast<UNStoryGraphHelper_Comment>(GraphNode);
    return CommentNode ? CommentNode->CommentDepth : -1;
}

void SNStoryGraphHelper_Comment::HandleSelection(bool bSelected, bool bUpdateNodesUnderComment) const
{
    const FVector2D NodeSize = GetDesiredSize();
    // we only want to do this after the comment has a valid desired size
    if (!NodeSize.IsZero())
    {
        if ((!this->bIsSelected && bSelected) || bUpdateNodesUnderComment)
        {
            SNStoryGraphHelper_Comment* Comment = const_cast<SNStoryGraphHelper_Comment*> (this);
            UNStoryGraphHelper_Comment* CommentNode = Cast<UNStoryGraphHelper_Comment>(GraphNode);

            if (CommentNode)
            {
                // Get our geo
                const FVector2D NodePosition = GetPosition();
                const FSlateRect CommentRect(NodePosition.X, NodePosition.Y, NodePosition.X + NodeSize.X, NodePosition.Y + NodeSize.Y);

                TSharedPtr<SGraphPanel> Panel = Comment->GetOwnerPanel();
                FChildren* PanelChildren = Panel->GetAllChildren();
                int32 NumChildren = PanelChildren->Num();
                CommentNode->ClearNodesUnderComment();

                for (int32 NodeIndex = 0; NodeIndex < NumChildren; ++NodeIndex)
                {
                    const TSharedRef<SGraphNode> SomeNodeWidget = StaticCastSharedRef<SGraphNode>(PanelChildren->GetChildAt(NodeIndex));

                    UObject* GraphObject = SomeNodeWidget->GetObjectBeingDisplayed();

                    if (GraphObject != CommentNode)
                    {
                        const FVector2D SomeNodePosition = SomeNodeWidget->GetPosition();
                        const FVector2D SomeNodeSize = SomeNodeWidget->GetDesiredSize();

                        const FSlateRect NodeGeometryGraphSpace(SomeNodePosition.X, SomeNodePosition.Y, SomeNodePosition.X + SomeNodeSize.X, SomeNodePosition.Y + SomeNodeSize.Y);
                        if (FSlateRect::IsRectangleContained(CommentRect, NodeGeometryGraphSpace))
                        {
                            CommentNode->AddNode(GraphObject);
                        }
                    }
                }
            }
        }
        bIsSelected = bSelected;
    }
}

FSlateColor SNStoryGraphHelper_Comment::GetCommentBodyColor() const
{
    UNStoryGraphHelper_Comment* CommentNode = Cast<UNStoryGraphHelper_Comment>(GraphNode);

    if (CommentNode)
    {
        return CommentNode->CommentColor;
    }
    else
    {
        return FLinearColor::White;
    }
}

FSlateColor SNStoryGraphHelper_Comment::GetCommentTitleBarColor() const
{
    UNStoryGraphHelper_Comment* CommentNode = Cast<UNStoryGraphHelper_Comment>(GraphNode);
    if (CommentNode)
    {
        const FLinearColor Color = CommentNode->CommentColor * SCommentNodeDefs::TitleBarColorMultiplier;
        return FLinearColor(Color.R, Color.G, Color.B);
    }
    else
    {
        const FLinearColor Color = FLinearColor::White * SCommentNodeDefs::TitleBarColorMultiplier;
        return FLinearColor(Color.R, Color.G, Color.B);
    }
}

FSlateColor SNStoryGraphHelper_Comment::GetCommentBubbleColor() const
{
    UNStoryGraphHelper_Comment* CommentNode = Cast<UNStoryGraphHelper_Comment>(GraphNode);
    if (CommentNode)
    {
        const FLinearColor& Color = GetDefault<UGraphEditorSettings>()->DefaultCommentNodeTitleColor;
        return FLinearColor(Color.R, Color.G, Color.B);
    }
    else
    {
        const FLinearColor Color = FLinearColor::White * SCommentNodeDefs::TitleBarColorMultiplier;
        return FLinearColor(Color.R, Color.G, Color.B);
    }
}

#undef LOCTEXT_NAMESPACE
