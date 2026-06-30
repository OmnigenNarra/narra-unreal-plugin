#pragma once
#include "../StoryGraphHelper.h"
#include "StoryGraphHelper_Image.generated.h"

UCLASS()
class UNStoryGraphHelper_Image : public UNStoryGraphHelper
{
	GENERATED_BODY()

public:
    UNStoryGraphHelper_Image();

    //~ Begin UEdGraphNode Interface
    virtual FString GetDesc() override { return "Visual reference\nUsage: Paste link to image into the bubble above the node"; }
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    //~ End UEdGraphNode Interface

    virtual void SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const override;
    virtual void LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};