#pragma once
#include "../StoryGraphHelper.h"
#include "StoryGraphHelper_Union.generated.h"

UCLASS()
class UNStoryGraphHelper_Union : public UNStoryGraphHelper
{
    GENERATED_BODY()

public:
    UNStoryGraphHelper_Union(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

    //~ Begin UObject Interface
    static void AddReferencedObjects(UObject* InThis, FReferenceCollector& Collector);
    //~ End UObject Interface

    //~ Begin UEdGraphNode Interface
    virtual FString GetDesc() override;;
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    //~ End UEdGraphNode Interface

    /** Add a node that will be dragged when this comment is dragged */
    virtual void AddNode(UObject* Object) override;
    virtual void RemoveNode(UObject* Object) override;

    virtual void SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const override;
    virtual void LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const override;

protected:
    TArray<class UObject*> NodesUnited;

    /** Size of the text in the comment box */
    UPROPERTY(EditAnywhere, Category = Group, meta = (ClampMin = 1, ClampMax = 1000))
        int32 FontSize;

    friend class SNStoryGraphHelper_Union;
};