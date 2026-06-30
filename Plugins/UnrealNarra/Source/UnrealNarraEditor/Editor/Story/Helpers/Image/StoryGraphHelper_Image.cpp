#include "StoryGraphHelper_Image.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphHelper_Image.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Helpers/Image/StoryHelper_Image.h"

UNStoryGraphHelper_Image::UNStoryGraphHelper_Image()
{
    bCommentBubbleVisible = true;
    bCommentBubblePinned = true;
}

TSharedPtr<SGraphNode> UNStoryGraphHelper_Image::CreateVisualWidget()
{
    return SNew(SNStoryGraphHelper_Image, this);
}

void UNStoryGraphHelper_Image::SaveToJSONMeta(UNStoryHelper* HelperToSave, FJsonObject& MetaObj) const
{
    auto* HelperISave = Cast<UNStoryHelper_Image>(HelperToSave);

    MetaObj.SetStringField("Uri", HelperISave->GetURL());
    MetaObj.SetStringField("Description", HelperISave->GetDescription());
}

void UNStoryGraphHelper_Image::LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* HelperILoad = Cast<UNStoryHelper_Image>(HelperToLoad);

    HelperILoad->SetURL(MetaObj->GetStringField("Uri"));
    HelperILoad->SetDescription(MetaObj->GetStringField("Description"));
}
