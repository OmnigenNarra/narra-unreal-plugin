#include "SStoryGraphNode_Choice.h"
#include "StoryGraphNode_Choice.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"
#include "Runtime/Entity/NarraEntity.h"

TSharedRef<SWidget> SNStoryGraphNode_Choice::CreateNodeContentArea()
{
    NFIELD_GS(NSID::Node::Option::ORDER,
        TNFieldGS<int32>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Choice>(GetBlock())->GetOrder(); }),
        TNFieldGS<int32>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Choice>(GetBlock())->SetOrder(FMath::Clamp(NewValue, 0, INT_MAX)); }));

    NFIELD_Asset("Character", UNEntity::StaticClass(), 0,
        CreateEntityAssetFilter({ UNEntityTypeCharacter::StaticClass() }),
        CreateEntityOnSetAsset(UNEntityTypeCharacter::StaticClass()));

    NFIELD_GS(NSID::Node::Option::LABEL,
        TNFieldGS<FText>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Choice>(GetBlock())->GetLabel(); }),
        TNFieldGS<FText>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_Choice>(GetBlock())->SetLabel(NewValue); })
    );

    return MakeContentArea();
}
