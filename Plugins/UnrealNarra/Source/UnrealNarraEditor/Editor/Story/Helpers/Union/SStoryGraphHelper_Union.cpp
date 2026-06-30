// Copyright 1998-2018 Epic Games, Inc. All Rights Reserved.
#include "SStoryGraphHelper_Union.h"
#include "NarraEditorPCH.h"
#include "Widgets/SBoxPanel.h"
#include "Framework/Application/SlateApplication.h"
#include "StoryGraphHelper_Union.h"
#include "GraphEditorSettings.h"
#include "SGraphPanel.h"
#include "SCommentBubble.h"
#include "TutorialMetaData.h"
#include "Widgets/Text/SInlineEditableTextBlock.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/Nodes/StoryGraphNode.h"
#include "Runtime/Story/Helpers/Union/StoryHelper_Union.h"

namespace SNUnionNodeDefs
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

void SNStoryGraphHelper_Union::Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper)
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

void SNStoryGraphHelper_Union::Tick(const FGeometry& AllottedGeometry, const double InCurrentTime, const float InDeltaTime)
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

    UNStoryGraphHelper_Union* CommentNode = CastChecked<UNStoryGraphHelper_Union>(GraphNode);
    if (CachedFontSize != CommentNode->FontSize)
    {
        UpdateGraphNode();
    }
}

float SNStoryGraphHelper_Union::GetWrapAt() const
{
    return (float)(CachedWidth - 32.0f);
}

void SNStoryGraphHelper_Union::UpdateGraphNode()
{
    SNStoryGraphHelper::UpdateGraphNode();
    UNStoryGraphHelper_Union* CommentNode = CastChecked<UNStoryGraphHelper_Union>(GraphNode);
    bCachedBubbleVisibility = false;

    CommentStyle = FEditorStyle::Get().GetWidgetStyle<FInlineEditableTextBlockStyle>("Graph.CommentBlock.TitleInlineEditableText");
    CommentStyle.EditableTextBoxStyle.Font.Size = CommentNode->FontSize;
    CommentStyle.TextStyle.Font.Size = CommentNode->FontSize;
    CachedFontSize = CommentNode->FontSize;

    bool bIsSet = GraphNode->IsA(UNStoryGraphHelper_Union::StaticClass());
    this->ContentScale.Bind(this, &SGraphNode::GetContentScale);
    this->GetOrAddSlot(ENodeZone::Center)
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Fill)
        [
            SNew(SBorder)
            .BorderImage(FEditorStyle::GetBrush("Kismet.Comment.Background"))
        .ColorAndOpacity(FLinearColor::White)
        .BorderBackgroundColor(this, &SNStoryGraphHelper_Union::GetCommentBodyColor)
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
        .BorderBackgroundColor(this, &SNStoryGraphHelper_Union::GetCommentTitleBarColor)
        .Padding(FMargin(10, 5, 5, 3))
        .HAlign(HAlign_Fill)
        .VAlign(VAlign_Center)
        [
            SAssignNew(InlineEditableText, SInlineEditableTextBlock)
            .Style(&CommentStyle)
        .Text(this, &SNStoryGraphHelper_Union::GetEditableNodeTitleAsText)
        .OnVerifyTextChanged(this, &SNStoryGraphHelper_Union::OnVerifyNameTextChanged)
        .OnTextCommitted(this, &SNStoryGraphHelper_Union::OnNameTextCommited)
        .IsReadOnly(this, &SNStoryGraphHelper_Union::IsNameReadOnly)
        .IsSelected(this, &SNStoryGraphHelper_Union::IsSelectedExclusively)
        .WrapTextAt(this, &SNStoryGraphHelper_Union::GetWrapAt)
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
}

FReply SNStoryGraphHelper_Union::OnMouseButtonDoubleClick(const FGeometry& InMyGeometry, const FPointerEvent& InMouseEvent)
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

FReply SNStoryGraphHelper_Union::OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    // Always update nodes under group
    HandleSelection(bIsSelected, true);

    if ((MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton) && bUserIsDragging)
    {
        bUserIsDragging = false;

        // Resize the node	
        UserSize.X = FMath::RoundToFloat(UserSize.X);
        UserSize.Y = FMath::RoundToFloat(UserSize.Y);

        GetNodeObj()->ResizeNode(UserSize);

        // End resize transaction
        ResizeTransactionPtr.Reset();

        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

int32 SNStoryGraphHelper_Union::GetSortDepth() const
{
    return -1;
}

void SNStoryGraphHelper_Union::HandleSelection(bool bSelected, bool bUpdateNodesInUnion) const
{
    const FVector2D NodeSize = GetDesiredSize();
    // we only want to do this after the comment has a valid desired size
    if (!NodeSize.IsZero())
    {
        if ((!this->bIsSelected && bSelected) || bUpdateNodesInUnion)
        {
            SNStoryGraphHelper_Union* MyWidget = const_cast<SNStoryGraphHelper_Union*> (this);
            UNStoryGraphHelper_Union* Union = Cast<UNStoryGraphHelper_Union>(GraphNode);

            if (Union)
            {
                // Get our geo
                const FVector2D NodePosition = GetPosition();
                const FSlateRect UnionRect(NodePosition.X, NodePosition.Y, NodePosition.X + NodeSize.X, NodePosition.Y + NodeSize.Y);

                TSharedPtr<SGraphPanel> Panel = MyWidget->GetOwnerPanel();
                FChildren* PanelChildren = Panel->GetAllChildren();
                int32 NumChildren = PanelChildren->Num();
                Cast<UNStoryHelper_Union>(Union->GetHelper())->Clear();

                for (int32 NodeIndex = 0; NodeIndex < NumChildren; ++NodeIndex)
                {
                    const TSharedRef<SGraphNode> SomeNodeWidget = StaticCastSharedRef<SGraphNode>(PanelChildren->GetChildAt(NodeIndex));

                    UObject* GraphObject = SomeNodeWidget->GetObjectBeingDisplayed();

                    if (GraphObject != Union)
                    {
                        const FVector2D SomeNodePosition = SomeNodeWidget->GetPosition();
                        const FVector2D SomeNodeSize = SomeNodeWidget->GetDesiredSize();

                        const FSlateRect NodeGeometryGraphSpace(SomeNodePosition.X, SomeNodePosition.Y, SomeNodePosition.X + SomeNodeSize.X, SomeNodePosition.Y + SomeNodeSize.Y);
                        if (FSlateRect::IsRectangleContained(UnionRect, NodeGeometryGraphSpace))
                        {
                            Union->AddNode(GraphObject);
                        }
                    }
                }
            }
        }
        bIsSelected = bSelected;
    }
}



void SNStoryGraphHelper_Union::OnHelperMoved(const FVector2D& NewPosition, const FVector2D& PositionDelta, FNodeSet& NodeFilter)
{
    SNStoryGraphHelper::OnHelperMoved(NewPosition, PositionDelta, NodeFilter);

    auto* Union = Cast<UNStoryGraphHelper_Union>(GetStoryGraphHelper());
    Cast<UNStoryGraph>(Union->GetGraph())->GetStory()->Modify();

    // Now update any nodes which are touching the comment but *not* selected
    // Selected nodes will be moved as part of the normal selection code
    TSharedPtr< SGraphPanel > Panel = GetOwnerPanel();

    for (TArray<UObject*>::TConstIterator NodeIt(Union->NodesUnited); NodeIt; ++NodeIt)
    {
        if (UEdGraphNode* Node = Cast<UEdGraphNode>(*NodeIt))
        {
            if (!Panel->SelectionManager.IsNodeSelected(Node) && !NodeFilter.Find(Node->DEPRECATED_NodeWidget.Pin()))
            {
                NodeFilter.Add(Node->DEPRECATED_NodeWidget.Pin());
                Node->Modify();
                Node->NodePosX += PositionDelta.X;
                Node->NodePosY += PositionDelta.Y;

                if (auto* StoryNode = Cast<UNStoryGraphNode>(Node))
                    StoryNode->SetPosition(StoryNode->GetPosition());
                else if (auto* Helper = Cast<UNStoryGraphHelper>(Node))
                    Helper->SetPosition(Helper->GetPosition());
            }
        }
    }
}



FSlateColor SNStoryGraphHelper_Union::GetCommentBodyColor() const
{
    UNStoryGraphHelper_Union* Union = Cast<UNStoryGraphHelper_Union>(GraphNode);
    if (Union)
        return Cast<UNStoryHelper_Union>(GetStoryGraphHelper()->GetHelper())->GetColor();
    else
        return FLinearColor::White;
}

FSlateColor SNStoryGraphHelper_Union::GetCommentTitleBarColor() const
{
    UNStoryGraphHelper_Union* Union = Cast<UNStoryGraphHelper_Union>(GraphNode);
    if (Union)
    {
        auto& UnionColor = Cast<UNStoryHelper_Union>(GetStoryGraphHelper()->GetHelper())->GetColor();
        const FLinearColor Color = UnionColor * SNUnionNodeDefs::TitleBarColorMultiplier;
        return FLinearColor(Color.R, Color.G, Color.B);
    }
    else
    {
        const FLinearColor Color = FLinearColor::White * SNUnionNodeDefs::TitleBarColorMultiplier;
        return FLinearColor(Color.R, Color.G, Color.B);
    }
}