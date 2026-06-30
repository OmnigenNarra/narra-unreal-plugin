#include "SStoryGraphNode_Action.h"
#include "NarraEditorPCH.h"
#include "Editor/Story/Nodes/Action/StoryGraphNode_Action.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"

#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Runtime/Entity/NarraEntityType.h"


#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Common/NarraStyle.h"
#include "Widgets/Layout/SGridPanel.h"

#include "UnrealNarraEditor/Editor/Story/StoryEditor.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_Action"

template<> FText NToText(const TSubclassOf<UNActionBase>& Class)
{
    FString Name = Class->GetName();
    Name.RemoveFromStart(TEXT("NAction_"));
    return FText::FromString(Name);
}

const TArray<TSharedPtr<TSubclassOf<UNActionBase>>>& GetActionTypesForComboBox(UNStoryBlock_Action* Block)
{
    static TArray<TSharedPtr<TSubclassOf<UNActionBase>>> ConditionTypes;

    if (!ConditionTypes.Num())
    {
        TArray<UClass*> ConditionTypesRaw;
        GetDerivedClasses(UNActionBase::StaticClass(), ConditionTypesRaw);

        for (auto* CondClass : ConditionTypesRaw)
            ConditionTypes.Add(MakeShareable(new TSubclassOf<UNActionBase>(CondClass)));
    }

    return ConditionTypes;
}

TSharedRef<SWidget> SNStoryGraphNode_Action::CreateNodeContentArea()
{
    auto ActionSeter = TNFieldComboGS<TSubclassOf<UNActionBase>>::Setter::CreateLambda([this](auto NewClass)
        {
            auto AssetRefs = GetBlock()->GetAssetRefs();
            Cast<UNStoryBlock_Action>(GetBlock())->SetActionType(NewClass);

            // Try restore asset refs.
            for (auto&& RefIt : AssetRefs)
                for (auto&& AssetPath : RefIt.Value.Refs)
                    if (auto* Asset = GetObjectFromPath(AssetPath))
                        TryReinsertAsset(Asset);

            GetStoryNode()->ReconstructNode();
            GetStoryNode()->GetGraph()->NotifyGraphChanged();
        });

    NFIELD_Combo_GS(NSID::Node::Action::TYPE, GetActionTypesForComboBox(Cast<UNStoryBlock_Action>(GetBlock())),
        TNFieldComboGS<TSubclassOf<UNActionBase>>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_Action>(GetBlock())->GetActionType(); }),
        ActionSeter
    );

 	CreateActionSpecificContent();

    return MakeContentArea();
}

void SNStoryGraphNode_Action::CreateActionSpecificContent()
{
    auto* Action = Cast<UNStoryBlock_Action>(GetBlock());
    auto Params = Action->GetFieldParams();

    for (int32 i = 0; i < Params.Num(); ++i)
    {
        if (Params[i].AssetClass == UNEntity::StaticClass())
        {
            check(Params[i].EntityTypes.Num() && "Entity asset field has undefined accepted types!");
            Fields.Add(MakeShareable(new FNFieldAsset(GetStoryNode(), GetBlock(), Params[i].Label, Params[i].AssetClass, i, CreateEntityAssetFilter(Params[i].EntityTypes))));
        }
        else
        {
            Fields.Add(MakeShareable(new FNFieldAsset(GetStoryNode(), GetBlock(), Params[i].Label, Params[i].AssetClass, i)));
        }
    }

    auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(GetBlock()->GetStory());
    Editor->RefreshOutliner();
}

void SNStoryGraphNode_Action::TryReinsertAsset(UObject* Asset)
{
    auto& NewParams = Cast<UNStoryBlock_Action>(GetBlock())->GetActionType()->GetDefaultObject<UNActionBase>()->ParamsMap;

    for (int32 i = 0; i < NewParams.Num(); ++i)
        if (!GetObjectFromPath<UObject>(GetInBlockAssetPath(GetBlock(), Asset->GetClass(), i)))
            if (CreateEntityAssetFilter(NewParams[i].EntityTypes).Execute(Asset))
                return GetBlock()->SetAsset(FAssetData(Asset), i);
}

#undef LOCTEXT_NAMESPACE