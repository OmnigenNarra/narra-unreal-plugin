#include "SStoryGraphNode_Sound.h"
#include "NarraEditorPCH.h"

#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/Sound/StoryGraphNode_Sound.h"
#include "Runtime/Story/Blocks/Sound/StoryBlock_Sound.h"
#include "Editor/Common/NarraStyle.h"
#include "Runtime/Engine/Classes/Sound/SoundCue.h"
#include "Runtime/Entity/NarraEntity.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Sound"

TSharedRef<SWidget> SNStoryGraphNode_Sound::CreateNodeContentArea()
{
    NFIELD_GS(NSID::Node::Sound::IS_3D,
        TNFieldGS<bool>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Sound>(GetBlock())->Is3D(); }),
        TNFieldGS<bool>::Setter::CreateLambda([this](auto B) 
        { 
            Cast<UNStoryBlock_Sound>(GetBlock())->Set3D(B);
            GetStoryNode()->GetGraph()->NotifyGraphChanged();
        }));

    if (Cast<UNStoryBlock_Sound>(GetBlock())->Is3D())
    {
        NFIELD_Asset("Emitter", UNEntity::StaticClass());
    }
    else
    {
        NFIELD_Asset("Sound", USoundCue::StaticClass());
    }

    return MakeContentArea();
}

#undef LOCTEXT_NAMESPACE