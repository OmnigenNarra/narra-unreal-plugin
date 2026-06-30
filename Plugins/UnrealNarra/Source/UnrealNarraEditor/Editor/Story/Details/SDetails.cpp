#include "SDetails.h"
#include "NarraEditorPCH.h"
#include "PropertyEditorModule.h"
#include "IDetailsView.h"
#include "Editor/Story/StoryEditor.h"

void SNDetails::Construct(const FArguments& Args, FNStoryEditor* InEditor)
{
    Node = nullptr;
    Block = nullptr;

    FPropertyEditorModule& PropertyEditorModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
    const FDetailsViewArgs DetailsViewArgs(true, false, false, FDetailsViewArgs::ObjectsUseNameArea, false, InEditor);
    DetailsView = PropertyEditorModule.CreateDetailView(DetailsViewArgs);
    Update();
}

void SNDetails::SetNode(UNStoryGraphNode* InNode)
{
    Node = InNode;
    Block = nullptr;
    Update();
}

void SNDetails::SetBlock(UNStoryBlock* InBlock)
{
    Block = InBlock;
    Node = nullptr;
    Update();
}

void SNDetails::Update()
{
    DetailsView->SetObject(Node ? Node->GetBlock() : Block);
    ChildSlot
    [
        DetailsView.ToSharedRef()
    ];
}
