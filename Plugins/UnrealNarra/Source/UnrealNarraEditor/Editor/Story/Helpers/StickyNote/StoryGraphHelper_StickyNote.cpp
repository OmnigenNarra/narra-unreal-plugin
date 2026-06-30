#include "StoryGraphHelper_StickyNote.h"
#include "NarraEditorPCH.h"
#include "SStoryGraphHelper_StickyNote.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Story/Helpers/StickyNote/StoryHelper_StickyNote.h"

TSharedPtr<SGraphNode> UNStoryGraphHelper_StickyNote::CreateVisualWidget()
{
    return SNew(SNStoryGraphHelper_StickyNote, this);
}

void UNStoryGraphHelper_StickyNote::SaveToJSONMeta(UNStoryHelper* HelperToSave, class FJsonObject& MetaObj) const
{
    auto* HelperISave = Cast<UNStoryHelper_StickyNote>(HelperToSave);

    MetaObj.SetStringField("Text", HelperISave->GetText().ToString());
}

void UNStoryGraphHelper_StickyNote::LoadHelperMetadataFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
    auto* HelperILoad = Cast<UNStoryHelper_StickyNote>(HelperToLoad);

    HelperILoad->SetText(FText::FromString(MetaObj->GetStringField("Text")));
}
