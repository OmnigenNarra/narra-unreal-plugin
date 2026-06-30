#pragma once
#include "../StoryGraphHelper.h"
#include "StoryGraphHelper_Sequence.generated.h"

UCLASS()
class UNStoryGraphHelper_Sequence : public UNStoryGraphHelper
{
    GENERATED_BODY()

public:
    UNStoryGraphHelper_Sequence(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    //~ Begin UObject Interface
    static void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);
    //~ End UObject Interface

    //~ Begin UEdGraphNode Interface
    virtual FString GetDesc() override { return "Sequencer support WIP"; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    //~ End UEdGraphNode Interface

    /** Add a node that will be dragged when this comment is dragged */
    virtual void AddNode(UObject* Object) override;
    virtual void RemoveNode(UObject* Object) override;

    void Export() const;

    virtual void SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const override;
    virtual void LoadHelperMetadataFromJSON(UNStoryHelper* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;

protected:
    TArray<class UObject*> NodesInSequence;

    /** Size of the text in the comment box */
    UPROPERTY(EditAnywhere, Category = Group, meta = (ClampMin = 1, ClampMax = 1000))
        int32 FontSize;

    friend class SNStoryGraphHelper_Sequence;
};