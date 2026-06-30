#include "StoryGraphHelper_Comment.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphHelper_Comment.h"
#include "Layout/SlateRect.h"

#include "GraphEditorSettings.h"
#include "Kismet2/Kismet2NameValidators.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/StoryGraph.h"

#define LOCTEXT_NAMESPACE "EdGraph"

UNStoryGraphHelper_Comment::UNStoryGraphHelper_Comment(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
    , CommentColor(GetDefault<UGraphEditorSettings>()->DefaultCommentNodeTitleColor)
    , FontSize(18)
    , CommentDepth(-1)
{
    bCommentBubblePinned = true;
    bCommentBubbleVisible = true;
}

void UNStoryGraphHelper_Comment::AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector)
{
    UNStoryGraphHelper_Comment* This = CastChecked<UNStoryGraphHelper_Comment>(InThis);
    for (auto It = This->NodesUnderComment.CreateIterator(); It; ++It)
    {
        Collector.AddReferencedObject(*It, This);
    }

    Super::AddReferencedObjects(InThis, Collector);
}

FText UNStoryGraphHelper_Comment::GetTooltipText() const
{
    if (CachedTooltip.IsOutOfDate(this))
    {
        CachedTooltip.SetCachedText(FText::Format(NSLOCTEXT("K2Node", "CommentBlock_Tooltip", "Comment:\n{0}"), FText::FromString(NodeComment)), this);
    }
    return CachedTooltip;
}

TSharedPtr<SGraphNode> UNStoryGraphHelper_Comment::CreateVisualWidget()
{
    auto NewWidget = SNew(SNStoryGraphHelper_Comment, this);
    return NewWidget;
}

void UNStoryGraphHelper_Comment::AddNode(UObject* Object)
{
    if (UNStoryGraphHelper_Comment* ChildComment = Cast<UNStoryGraphHelper_Comment>(Object))
    {
        CommentDepth = FMath::Min(CommentDepth, ChildComment->CommentDepth - 1);
    }

    NodesUnderComment.Add(Object);
}

void UNStoryGraphHelper_Comment::RemoveNode(UObject* Object)
{
    NodesUnderComment.Remove(Object);
}

void UNStoryGraphHelper_Comment::ClearNodesUnderComment()
{
    NodesUnderComment.Empty();
}

/////////////////////////////////////////////////////

#undef LOCTEXT_NAMESPACE