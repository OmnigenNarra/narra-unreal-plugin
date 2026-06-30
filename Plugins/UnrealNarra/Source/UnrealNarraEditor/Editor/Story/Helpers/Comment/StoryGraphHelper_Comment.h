#pragma once
#include "../StoryGraphHelper.h"
#include "StoryGraphHelper_Comment.generated.h"

UCLASS()
class UNStoryGraphHelper_Comment : public UNStoryGraphHelper
{
    GENERATED_BODY()

public:
    UNStoryGraphHelper_Comment(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    static void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);

    //~ Begin UEdGraphNode Interface
    virtual FText GetTooltipText() const override;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    //~ End UEdGraphNode Interface

    /** Add a node that will be dragged when this comment is dragged */
    virtual void AddNode(UObject* Object) override;
    virtual void RemoveNode(UObject* Object) override;

    /** Clear all of the nodes which are currently being dragged with this comment */
    void ClearNodesUnderComment();

protected:
    TArray<class UObject*> NodesUnderComment;

    /** Color to style comment with */
    UPROPERTY(EditAnywhere, Category = Comment)
        FLinearColor CommentColor;

    /** Size of the text in the comment box */
    UPROPERTY(EditAnywhere, Category = Comment, meta = (ClampMin = 1, ClampMax = 1000))
        int32 FontSize;

    /** comment Depth */
    UPROPERTY()
        int32 CommentDepth;

    friend class SNStoryGraphHelper_Comment;
};