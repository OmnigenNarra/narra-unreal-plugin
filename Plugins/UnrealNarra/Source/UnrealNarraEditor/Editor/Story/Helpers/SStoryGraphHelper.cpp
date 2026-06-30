#include "SStoryGraphHelper.h"
#include "NarraEditorPCH.h"
#include "StoryGraphHelper.h"
#include "Runtime/Story/Helpers/StoryHelper.h"
#include "TutorialMetaData.h"
#include "SGraphPanel.h"
#include "Framework/Application/SlateApplication.h"

namespace SNCommentNodeDefs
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

void SNStoryGraphHelper::Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper)
{
    Initialize(InHelper);
}

void SNStoryGraphHelper::Initialize(UNStoryGraphHelper* InHelper)
{
    GraphNode = InHelper;
    GetStoryGraphHelper()->OnGraphHelperChanged.BindSP(SharedThis(this), &SNStoryGraphHelper::UpdateGraphNode);

    // Pull out sizes
    UserSize.X = GraphNode->NodeWidth;
    UserSize.Y = GraphNode->NodeHeight;

    MouseZone = CRWZ_NotInWindow;
    bUserIsDragging = false;
}

void SNStoryGraphHelper::UpdateGraphNode()
{
    // No pins in a comment box
    InputPins.Empty();
    OutputPins.Empty();

    // Avoid standard box model too
    RightNodeBox.Reset();
    LeftNodeBox.Reset();

    // Setup a tag for this node
    FString TagName;

    // We want the name of the blueprint as our name - we can find the node from the GUID
    UObject* Package = GraphNode->GetOutermost();
    UObject* LastOuter = GraphNode->GetOuter();
    while (LastOuter->GetOuter() != Package)
    {
        LastOuter = LastOuter->GetOuter();
    }
    TagName = FString::Printf(TEXT("GraphNode,%s,%s"), *LastOuter->GetFullName(), *GraphNode->NodeGuid.ToString());

    SetupErrorReporting();
}

FReply SNStoryGraphHelper::OnDrop(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent)
{
    return FReply::Unhandled();
}

void SNStoryGraphHelper::OnDragEnter(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent)
{
}

FReply SNStoryGraphHelper::OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
    if ((MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton) && bUserIsDragging)
    {
        bUserIsDragging = false;

        // Resize the node	
        UserSize.X = FMath::RoundToFloat(UserSize.X);
        UserSize.Y = FMath::RoundToFloat(UserSize.Y);

        GetNodeObj()->ResizeNode(UserSize);

        // End resize transaction
        ResizeTransactionPtr.Reset();

        // Update contained child Nodes
        HandleSelection(bIsSelected, true);

        return FReply::Handled().ReleaseMouseCapture();
    }
    return FReply::Unhandled();
}

float SNStoryGraphHelper::GetTitleBarHeight() const
{
    return TitleBar.IsValid() ? TitleBar->GetDesiredSize().Y : 0.0f;
}

FSlateRect SNStoryGraphHelper::GetHitTestingBorder() const
{
    return FSlateRect(10, 10, 10, 10);
}

FVector2D SNStoryGraphHelper::GetNodeMaximumSize() const
{
    return FVector2D(UserSize.X + 100, UserSize.Y + 100);
}

const FSlateBrush* SNStoryGraphHelper::GetShadowBrush(bool bSelected) const
{
    HandleSelection(bSelected);
    return SGraphNode::GetShadowBrush(bSelected);
}

void SNStoryGraphHelper::GetOverlayBrushes(bool bSelected, const FVector2D WidgetSize, TArray<FOverlayBrushInfo>& Brushes) const
{
    const float Fudge = 3.0f;

    HandleSelection(bSelected);

    FOverlayBrushInfo HandleBrush = FEditorStyle::GetBrush(TEXT("Kismet.Comment.Handle"));

    HandleBrush.OverlayOffset.X = WidgetSize.X - HandleBrush.Brush->ImageSize.X - Fudge;
    HandleBrush.OverlayOffset.Y = WidgetSize.Y - HandleBrush.Brush->ImageSize.Y - Fudge;

    Brushes.Add(HandleBrush);
    return SGraphNode::GetOverlayBrushes(bSelected, WidgetSize, Brushes);
}

void SNStoryGraphHelper::EndUserInteraction() const
{
    // Find any parent comments and their list of child nodes
    const FVector2D NodeSize = GetDesiredSize();
    if (!NodeSize.IsZero())
    {
        const FVector2D NodePosition = GetPosition();
        const FSlateRect CommentRect(NodePosition.X, NodePosition.Y, NodePosition.X + NodeSize.X, NodePosition.Y + NodeSize.Y);

        TSharedPtr<SGraphPanel> Panel = GetOwnerPanel();
        FChildren* PanelChildren = Panel->GetAllChildren();
        int32 NumChildren = PanelChildren->Num();

        for (int32 NodeIndex = 0; NodeIndex < NumChildren; ++NodeIndex)
        {
            TSharedPtr<SGraphNode> Child = StaticCastSharedRef<SGraphNode>(PanelChildren->GetChildAt(NodeIndex));
            if (!Cast<UNStoryGraphHelper>(Child->GetNodeObj()))
                continue;

            TSharedPtr<SNStoryGraphHelper> HelperWidget = StaticCastSharedPtr<SNStoryGraphHelper>(Child);

            const FVector2D SomeNodePosition = HelperWidget->GetPosition();
            const FVector2D SomeNodeSize = HelperWidget->GetDesiredSize();

            const FSlateRect NodeGeometryGraphSpace(SomeNodePosition.X, SomeNodePosition.Y, SomeNodePosition.X + SomeNodeSize.X, SomeNodePosition.Y + SomeNodeSize.Y);
            if (FSlateRect::DoRectanglesIntersect(CommentRect, NodeGeometryGraphSpace))
            {
                HelperWidget->HandleSelection(HelperWidget->bIsSelected, true);
            }
        }
    }
}

FString SNStoryGraphHelper::GetNodeComment() const
{
    return GetEditableNodeTitle();
}

bool SNStoryGraphHelper::IsNameReadOnly() const
{
    return false;
}

bool SNStoryGraphHelper::CanBeSelected(const FVector2D& MousePositionInNode) const
{
    const EResizableWindowZone InMouseZone = FindMouseZone(MousePositionInNode);
    return CRWZ_TitleBar == InMouseZone;
}

void SNStoryGraphHelper::MoveTo(const FVector2D& NewPosition, FNodeSet& NodeFilter)
{
    FVector2D PositionDelta = NewPosition - GetPosition();
    SGraphNode::MoveTo(NewPosition, NodeFilter);

    // Don't drag note content if either of the shift keys are down.
    FModifierKeysState KeysState = FSlateApplication::Get().GetModifierKeys();
    if (!KeysState.IsShiftDown())
    {
        OnHelperMoved(NewPosition, PositionDelta, NodeFilter);
    }
}

void SNStoryGraphHelper::OnHelperMoved(const FVector2D& NewPosition, const FVector2D& PositionDelta, FNodeSet& NodeFilter)
{
    // Update runtime class.
    GetStoryGraphHelper()->GetHelper()->SetPosition({ GetStoryGraphHelper()->NodePosX, GetStoryGraphHelper()->NodePosY });
}

FVector2D SNStoryGraphHelper::GetDesiredSizeForMarquee() const
{
    const float TitleBarHeight = TitleBar.IsValid() ? TitleBar->GetDesiredSize().Y : 0.0f;
    return FVector2D(UserSize.X, TitleBarHeight);
}

FVector2D SNStoryGraphHelper::ComputeDesiredSize(float) const
{
    return UserSize;
}

FSlateRect SNStoryGraphHelper::GetTitleRect() const
{
    const FVector2D NodePosition = GetPosition();
    FVector2D NodeSize = TitleBar.IsValid() ? TitleBar->GetDesiredSize() : GetDesiredSize();
    return FSlateRect(NodePosition.X, NodePosition.Y, NodePosition.X + NodeSize.X, NodePosition.Y + NodeSize.Y) + SNCommentNodeDefs::TitleBarOffset;
}

void SNStoryGraphHelper::PopulateMetaTag(FGraphNodeMetaData* TagMeta) const
{
    if (GraphNode != nullptr)
    {
        // We want the name of the blueprint as our name - we can find the node from the GUID
        UObject* Package = GraphNode->GetOutermost();
        UObject* LastOuter = GraphNode->GetOuter();
        while (LastOuter->GetOuter() != Package)
        {
            LastOuter = LastOuter->GetOuter();
        }
        TagMeta->Tag = FName(*FString::Printf(TEXT("GraphNode_%s_%s"), *LastOuter->GetFullName(), *GraphNode->NodeGuid.ToString()));
        TagMeta->OuterName = LastOuter->GetFullName();
        TagMeta->GUID = GraphNode->NodeGuid;
        TagMeta->FriendlyName = FString::Printf(TEXT("%s in %s"), *GraphNode->GetNodeTitle(ENodeTitleType::FullTitle).ToString(), *TagMeta->OuterName);
    }
}

UNStoryGraphHelper* SNStoryGraphHelper::GetStoryGraphHelper() const
{
    return Cast<UNStoryGraphHelper>(GraphNode);
}

