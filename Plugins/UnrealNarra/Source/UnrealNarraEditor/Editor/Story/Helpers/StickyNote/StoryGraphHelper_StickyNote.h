#pragma once
#include "../StoryGraphHelper.h"
#include "StoryGraphHelper_StickyNote.generated.h"

UCLASS()
class UNStoryGraphHelper_StickyNote : public UNStoryGraphHelper
{
	GENERATED_BODY()

public:
    //~ Begin UEdGraphNode Interface
    virtual FString GetDesc() override { return "Your custom note"; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    //~ End UEdGraphNode Interface

    virtual void SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const override;
    virtual void LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};