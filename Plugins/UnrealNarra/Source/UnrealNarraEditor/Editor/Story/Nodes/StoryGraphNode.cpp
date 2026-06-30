#include "StoryGraphNode.h"
#include "NarraEditorPCH.h"

#include "ToolMenu.h"
#include "ToolMenuEntry.h"
#include "Editor/EditorEngine.h"
#include "Framework/Commands/GenericCommands.h"
#include "EdGraph/EdGraphNode.h"
#include "Engine/Font.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "Logging/TokenizedMessage.h"
#include "../StoryGraphSchema.h"
#include "GraphEditorActions.h"
#include "Runtime/Engine/Classes/Sound/SoundCue.h"
#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Entity/NarraEntity.h"
#include "AssetRegistryModule.h"
#include "Story/StoryGraphNode_Story.h"

#include "Runtime/Story/NarraStory.h"
#include "Editor/Story/Helpers/Union/StoryGraphHelper_Union.h"
#include "Editor/Story/StoryEditor.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "Runtime/Story/Blocks/End/StoryBlock_End.h"

#include "SStoryNodeComponent.h"
#include "Editor/Story/Nodes/CustomStoryGraphNode.h"
#include "SStoryGraphNode.h"
#include "Editor/NarraEditorUtils.h"
#include "Editor/Common/NarraStyle.h"

#define LOCTEXT_NAMESPACE "StoryGraphNode"



UNStoryGraphNode::UNStoryGraphNode()
	: bIsLoadingLinks(false)
    , ValidationState(ENValidationState::Valid)
{
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin UObject interface
void UNStoryGraphNode::PostLoad()
{
	Super::PostLoad();

	// Fixup any StoryBlock back pointers that may be out of date
	if (Block)
	{
		Block->SetFlags(RF_Transactional);
	}
}

void UNStoryGraphNode::PostDuplicate(bool bDuplicateForPIE)
{
	Super::PostDuplicate(bDuplicateForPIE);

	if (!bDuplicateForPIE)
		CreateNewGuid();
}

bool UNStoryGraphNode::Modify(bool bAlwaysMarkDirty)
{
	if (!CanModify() || GetStoryGraph()->bIsLoadingStory)
		return false;

	bool bWasModified = Super::Modify(bAlwaysMarkDirty);

	if (Block)
		bWasModified = bWasModified && Block->Modify(bAlwaysMarkDirty);

	return bWasModified;
}

// End UObject interface
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin UEdGraphNode interface
////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin UEdGraphNode interface
void UNStoryGraphNode::AllocateDefaultPins()
{
    CreateInputPin(UNStoryGraphSchema::PC_PhantomAdd, Pins::InPhantom);
    CreateDefaultOutputPins();
}

void UNStoryGraphNode::ReconstructNode()
{
	// Most likely we also need to make sure the new connections are ok
	Modify();

	// Clear previously set messages
	ErrorMsg.Reset();

	// Break any links to 'orphan' pins
	for (UEdGraphPin* Pin : Pins)
	{
		TArray<UEdGraphPin*>& LinkedToRef = Pin->LinkedTo;
		for (UEdGraphPin* OtherPin : LinkedToRef)
		{
			// If we are linked to a pin that its owner doesn't know about, break that link
			if (!OtherPin->GetOwningNode()->Pins.Contains(OtherPin))
			{
				Pin->LinkedTo.Remove(OtherPin);
			}
		}
	}
}

void UNStoryGraphNode::OnPinRemoved(UEdGraphPin* /*InRemovedPin*/)
{
    if (GetStoryGraph()->bIsLoadingStory || bIsLoadingLinks)
        return;

    for (auto* Pin : GetAllPins())
        for(auto* LinkedPin : Pin->LinkedTo)
            LinkedPin->GetOwningNode()->PinConnectionListChanged(LinkedPin);

    NodeConnectionListChanged();
}

bool UNStoryGraphNode::CanCreateUnderSpecifiedSchema(const UEdGraphSchema* Schema) const
{
	return Schema->IsA(UNStoryGraphSchema::StaticClass());
}

FText UNStoryGraphNode::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
    FString ClassName;

    if (GetClass()->IsChildOf(UNCustomStoryGraphNode::StaticClass()))
       ClassName = GetClass()->GetName().Mid(strlen("NCustomStoryGraphNode_"));
    else
       ClassName = GetClass()->GetName().Mid(strlen("NStoryGraphNode_"));

    // Insert spaces.
    for (int32 i = 0; i < ClassName.Len() - 1; ++i)
        if (TChar<WIDECHAR>::IsLower(ClassName[i]) && TChar<WIDECHAR>::IsUpper(ClassName[i + 1]))
            ClassName.InsertAt((i++) + 1, TEXT(" "));

    return FText::FromString(ClassName);
}

void UNStoryGraphNode::PostInitialize()
{
}

void UNStoryGraphNode::PreDestroy()
{
    NodePosX = INT_MIN;
    NodePosY = INT_MIN;
    UpdateHelpers();
}

void UNStoryGraphNode::SetBlock(UNStoryBlock* InNode)
{
	Block = InNode;
	Block->SetFlags(RF_Transactional);

	if (Block->GetEditorName().IsEmpty())
	{
		Block->SetEditorName(GetNodeTitle(ENodeTitleType::FullTitle).ToString(), false);
	}
}

bool UNStoryGraphNode::LoadLinksFromBlock()
{
	bIsLoadingLinks = true;
    bool bCleanConnections = false;

    // Clear
    if (!GetStoryGraph()->bIsLoadingStory && !GetStoryGraph()->bIsPastingNodes)
        GetSchema()->BreakNodeLinks(*this);

    ///////////////////////////////////////////////////////////////////////////
    // In Links
	for (auto Link : Block->GetInLinks())
	{
        UNStoryGraphNode* LinkedNode = nullptr;
        auto* LinkedBlock = Link.LinkedBlockPath.ResolveObject();

        for (auto* Node : GetGraph()->Nodes)
        {
            auto* StoryNode = Cast<UNStoryGraphNode>(Node);
            if (StoryNode && (StoryNode->Block == LinkedBlock))
                LinkedNode = StoryNode;
        }

        // Might whiff on pasting nodes
        if (!LinkedNode)
        {
            check(GetStoryGraph()->bIsPastingNodes);
            bCleanConnections = true;
            continue;
        }

        FCreatePinParams Params;

        // Recreate this node's input pins
        while (Link.PinIdx >= GetInputPins().Num())
        {
            Params.Index = ::GetPinIndex(GetInputPin(Pins::InPhantom));
            CreateCustomPin(EGPD_Input, FString(), Params);
        }

        // Recreate linked node's output pins
        while (Link.LinkedPinIdx >= LinkedNode->GetOutputPins().Num())
        {
            Params.Index = ::GetPinIndex(LinkedNode->GetOutputPin(Pins::OutPhantom));
            LinkedNode->CreateCustomPin(EGPD_Output, FString(), Params);
        }

		GetSchema()->TryCreateConnection(GetPinFromDirIndex(this, Link.PinIdx, EGPD_Input), GetPinFromDirIndex(LinkedNode, Link.LinkedPinIdx, EGPD_Output));
	}

    ///////////////////////////////////////////////////////////////////////////
    // Out Links
	for (auto Link : Block->GetOutLinks())
	{
        UNStoryGraphNode* LinkedNode = nullptr;
        auto* LinkedBlock = Link.LinkedBlockPath.ResolveObject();

        for (auto* Node : GetGraph()->Nodes)
        {
            auto* StoryNode = Cast<UNStoryGraphNode>(Node);
            if (StoryNode && (StoryNode->Block == LinkedBlock))
                LinkedNode = StoryNode;
        }

        // Might whiff on pasting nodes
        if (!LinkedNode)
        {
            check(GetStoryGraph()->bIsPastingNodes);
            bCleanConnections = true;
            continue;
        }

        FCreatePinParams Params;

        // Recreate this node's output pins
        while (Link.PinIdx >= GetOutputPins().Num())
        {
            if (auto* StoryBlock = Cast<UNStoryBlock_Story>(Block))
            {
                auto* SubStory = GetAssetFromBlock<UNStory>(Block);
                if (SubStory)
                {
                    FPlatformMisc::MessageBoxExt(EAppMsgType::Ok, *FString::Printf(TEXT("Nested Story %s is CORRUPTED: Expected at least %d End nodes. Got %d"),
                        *SubStory->GetName(), Block->GetLastOutputPinIdx() + 1, GetAllBlocksOfClass<UNStoryBlock_End>(SubStory).Num()),
                        TEXT("Data Corrupted"));
                }
                else
                {
                    FPlatformMisc::MessageBoxExt(EAppMsgType::Ok, *FString::Printf(TEXT("Missing Story: [%s]"),
                        *Block->GetAssetRefs()[UNStory::StaticClass()->GetName()].Refs[0].GetAssetPathString()),
                        TEXT("Data Corrupted"));
                }
                checkNoEntry();
            }

            Params.Index = ::GetPinIndex(GetOutputPin(Pins::OutPhantom));
            CreateCustomPin(EGPD_Output, FString(), Params);
        }

        // Recreate linked node's input pins
        while (Link.LinkedPinIdx >= LinkedNode->GetInputPins().Num())
        {
            Params.Index = ::GetPinIndex(LinkedNode->GetInputPin(Pins::InPhantom));
            LinkedNode->CreateCustomPin(EGPD_Input, FString(), Params);
        }

        // Might whiff on asset-based lookup desync.
        if (!GetSchema()->TryCreateConnection(GetPinFromDirIndex(this, Link.PinIdx, EGPD_Output), GetPinFromDirIndex(LinkedNode, Link.LinkedPinIdx, EGPD_Input)))
        {
            check(Cast<UNStoryGraphNode_Story>(this));
            bCleanConnections = true;
        }
	}

	bIsLoadingLinks = false;

    return bCleanConnections;
}

UEdGraphPin* UNStoryGraphNode::CreateInputPin(const FName& Type, const FString& Name, const FString& DisplayName DV(FString()), const FCreatePinParams& PinParams DV(FCreatePinParams()))
{
	auto* Pin = CreatePin(EGPD_Input, Type, FName(*DisplayName), PinParams);
	Pin->DefaultValue = Name;
	return Pin;
}

UEdGraphPin* UNStoryGraphNode::CreateOutputPin(const FName& Type, const FString& Name, const FString& DisplayName DV(FString()), const FCreatePinParams& PinParams DV(FCreatePinParams()))
{
	auto* Pin = CreatePin(EGPD_Output, Type, FName(*DisplayName), PinParams);
	Pin->DefaultValue = Name;
	return Pin;
}

UEdGraphPin* UNStoryGraphNode::CreateCustomPin(EEdGraphPinDirection Dir, const FString& DisplayName /*= FString()*/, const FCreatePinParams& PinParams /*= FCreatePinParams()*/)
{
    static int32 DetailIndex = 0;
    if (Dir == EGPD_Input)
        return CreateInputPin(UNStoryGraphSchema::PC_CustomExec, FString::Printf(TEXT("custom_pin_%d"), ++DetailIndex), DisplayName, PinParams);
    else
        return CreateOutputPin(UNStoryGraphSchema::PC_CustomExec, FString::Printf(TEXT("custom_pin_%d"), ++DetailIndex), DisplayName, PinParams);
}

void UNStoryGraphNode::SaveToJSON(UNStoryBlock* BlockToSave, class FJsonObject& JSONObj) const
{
    // Base attributes
    JSONObj.SetStringField(NSID::Node::ID, BlockToSave->GetName());
    JSONObj.SetStringField(NSID::Node::NAME, BlockToSave->GetEditorName());
    JSONObj.SetStringField(NSID::Node::DESC, BlockToSave->GetEditorDescription());
    JSONObj.SetStringField(NSID::Node::TYPE, BlockToSave->GetCleanClassName());

    // Editor Location
    JSONObj.SetNumberField(NSID::Node::POSX, BlockToSave->GetEditorLocation().X);
    JSONObj.SetNumberField(NSID::Node::POSY, BlockToSave->GetEditorLocation().Y);

    // InLinks
    TArray<TSharedPtr<FJsonValue>> InLinkArray;
    for (auto&& Link : BlockToSave->GetInLinks())
    {
        TSharedPtr<FJsonObject> LinkJSON = MakeShareable(new FJsonObject);

        FString LinkedBlockName, Path_UNUSED;
        Link.LinkedBlockPath.ToString().Split(":", &Path_UNUSED, &LinkedBlockName);

        LinkJSON->SetStringField(NSID::Node::Link::LINKED_NODE_ID, LinkedBlockName);
        LinkJSON->SetNumberField(NSID::Node::Link::PIN_IDX, Link.PinIdx);
        LinkJSON->SetNumberField(NSID::Node::Link::LINKED_PIN_IDX, Link.LinkedPinIdx);

        InLinkArray.Push(MakeShareable(new FJsonValueObject(LinkJSON)));
    }

    JSONObj.SetArrayField(NSID::Node::IN_LINKS, InLinkArray);

    // OutLinks
    TArray<TSharedPtr<FJsonValue>> OutLinkArray;
    for (auto&& Link : BlockToSave->GetOutLinks())
    {
        TSharedPtr<FJsonObject> LinkJSON = MakeShareable(new FJsonObject);

        FString LinkedBlockName, Path_UNUSED;
        Link.LinkedBlockPath.ToString().Split(":", &Path_UNUSED, &LinkedBlockName);

        LinkJSON->SetStringField(NSID::Node::Link::LINKED_NODE_ID, LinkedBlockName);
        LinkJSON->SetNumberField(NSID::Node::Link::PIN_IDX, Link.PinIdx);
        LinkJSON->SetNumberField(NSID::Node::Link::LINKED_PIN_IDX, Link.LinkedPinIdx);

        OutLinkArray.Push(MakeShareable(new FJsonValueObject(LinkJSON)));
    }

    JSONObj.SetNumberField(NSID::Node::OUTPUT_PINS, 0); // Temp until pins are serialized in blocks
    JSONObj.SetArrayField(NSID::Node::OUT_LINKS, OutLinkArray);

    // Components
    TArray<TSharedPtr<FJsonValue>> ComponentsJSONArray;
    for (auto&& C : BlockToSave->GetComponents())
    {
        TSharedPtr<FJsonObject> JSONObject = MakeShareable(new FJsonObject);
        FNStoryEditor::GetMatchingNodeClass(C->GetClass())->GetDefaultObject<UNStoryGraphNode>()->SaveToJSON(C, *JSONObject);
        ComponentsJSONArray.Push(MakeShareable(new FJsonValueObject(JSONObject)));
    }

    JSONObj.SetArrayField(NSID::Node::COMPONENTS, ComponentsJSONArray);

    // Tags
    TArray<TSharedPtr<FJsonValue>> TagsJSONArray;
    for (auto&& T : BlockToSave->GetTags())
        TagsJSONArray.Push(MakeShareable(new FJsonValueString(T)));

    JSONObj.SetArrayField(NSID::Node::TAGS, TagsJSONArray);

    // Trigger Tags
    TArray<TSharedPtr<FJsonValue>> TriggerTagsJSONArray;
    for (auto&& T : BlockToSave->GetTriggerTags())
        TriggerTagsJSONArray.Push(MakeShareable(new FJsonValueString(T)));

    JSONObj.SetArrayField(NSID::Node::TRIGGER_TAGS, TriggerTagsJSONArray);

    // Assets
    TArray<TSharedPtr<FJsonValue>> AssetsJSON;

    auto SerializeAssetClass = [BlockToSave, &AssetsJSON](UClass* AssetClass)
    {
        if (!BlockToSave->GetAssetRefs().Contains(AssetClass->GetName()))
            return;

        TArray<TSharedPtr<FJsonValue>> AssetsValues;

        auto& Assets = BlockToSave->GetAssetRefs()[AssetClass->GetName()].Refs;
        for (int32 i = 0; i < Assets.Num(); ++i)
            if (auto* Asset = GetObjectFromPath(GetInBlockAssetPath(BlockToSave, AssetClass, i)))
                AssetsValues.Push(MakeShareable(new FJsonValueString(FSoftObjectPath(Asset).ToString())));
            else
                AssetsValues.Push(MakeShareable(new FJsonValueString("")));

        if (!AssetsValues.Num())
            return;

        TSharedPtr<FJsonObject> JSON = MakeShareable(new FJsonObject);
        JSON->SetStringField(NSID::Node::Asset::CLASS, AssetClass->GetName());
        JSON->SetArrayField(NSID::Node::Asset::URIS, AssetsValues);
        AssetsJSON.Push(MakeShareable(new FJsonValueObject(JSON)));
    };

    SerializeAssetClass(UNStory::StaticClass());
    SerializeAssetClass(UNFact::StaticClass());
    SerializeAssetClass(UNObjective::StaticClass());
    SerializeAssetClass(UNEntity::StaticClass());

    // Special case: Sound Cue
    if (BlockToSave->GetAssetRefs().Contains(USoundCue::StaticClass()->GetName()))
    {
        TArray<TSharedPtr<FJsonValue>> SoundAssetsValues;
        auto& SoundAssets = BlockToSave->GetAssetRefs()[USoundCue::StaticClass()->GetName()].Refs;
        for (int32 i = 0; i < SoundAssets.Num(); ++i)
            if (auto* Asset = GetAssetFromBlock<USoundCue>(BlockToSave, i))
                SoundAssetsValues.Push(MakeShareable(new FJsonValueString(FSoftObjectPath(Asset).ToString())));
            else
                SoundAssetsValues.Push(MakeShareable(new FJsonValueString("")));

        if (SoundAssetsValues.Num())
        {
            TSharedPtr<FJsonObject> JSON = MakeShareable(new FJsonObject);
            JSON->SetStringField(NSID::Node::Asset::CLASS, USoundCue::StaticClass()->GetName());
            JSON->SetArrayField(NSID::Node::Asset::URIS, SoundAssetsValues);
            AssetsJSON.Push(MakeShareable(new FJsonValueObject(JSON)));
        }
    }

    JSONObj.SetArrayField(NSID::Node::ASSETS, AssetsJSON);

    TSharedPtr<FJsonObject> JSONMeta = MakeShareable(new FJsonObject);
    SaveToJSONMeta(BlockToSave, *JSONMeta);
    JSONObj.SetObjectField(NSID::Node::META, JSONMeta);
}

UClass* UNStoryGraphNode::LoadNodeClassFromJSON(TSharedPtr<FJsonObject> NodeJSON) const
{
    FString TypeName = NodeJSON->GetStringField("Type");
    UClass* NodeClass = nullptr;
    if (TypeName == TEXT("Custom"))
    {
        const TSharedPtr<FJsonObject> MetaObj = NodeJSON->GetObjectField("Meta");
        TypeName = MetaObj->GetStringField("Type");
        auto** NodeClassIt = FNStoryEditor::NodeClasses.FindByPredicate([&TypeName](auto* BlockClass) { return BlockClass->GetName().Mid(strlen("NCustomStoryGraphNode_")) == TypeName; });
        if (!NodeClassIt)
        {
            UE_LOG(LogNarra, Error, TEXT("Unable to load custom block: %s"), *TypeName);
        }
        else
        {
            NodeClass = *NodeClassIt;
        }
    }
    else
    {
        auto** NodeClassIt = FNStoryEditor::NodeClasses.FindByPredicate([&TypeName](auto* BlockClass) { return BlockClass->GetName().Mid(strlen("NStoryGraphNode_")) == TypeName; });
        if (!NodeClassIt)
        {
            UE_LOG(LogNarra, Error, TEXT("Unable to load block: %s"), *TypeName);
        }
        else
        {
            NodeClass = *NodeClassIt;
        }
    }

    return NodeClass;
}

void UNStoryGraphNode::LoadBlockContentFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> NodeJSON) const
{
    BlockToLoad->SetEditorName(NodeJSON->GetStringField(NSID::Node::NAME));
    BlockToLoad->SetEditorDescription(NodeJSON->GetStringField(NSID::Node::DESC));
    BlockToLoad->SetEditorLocation({ (int32)NodeJSON->GetNumberField(NSID::Node::POSX), (int32)NodeJSON->GetNumberField(NSID::Node::POSY) });
    LoadBlockMetadataFromJSON(BlockToLoad, NodeJSON->GetObjectField(NSID::Node::META));

    // Components
    auto ComponentsArray = NodeJSON->GetArrayField(NSID::Node::COMPONENTS);
    for (auto&& Component : ComponentsArray)
    {
        auto* NodeClass = LoadNodeClassFromJSON(Component->AsObject());
        auto* ComponentBlock = BlockToLoad->GetStory()->CreateBlock(FNStoryEditor::GetMatchingBlockClass(NodeClass)/*, *Component->AsObject()->GetStringField(NSID::Node::ID)*/);
        NodeClass->GetDefaultObject<UNStoryGraphNode>()->LoadBlockContentFromJSON(ComponentBlock, Component->AsObject());
        BlockToLoad->GetStory()->RemoveBlock(ComponentBlock);
        BlockToLoad->AddComponent(ComponentBlock);
    }

    // Tags
    auto TagsArray = NodeJSON->GetArrayField(NSID::Node::TAGS);
    for (auto&& Tag : TagsArray)
        BlockToLoad->AddTag(Tag->AsString());

    // Trigger Tags
    auto TriggerTagsArray = NodeJSON->GetArrayField(NSID::Node::TRIGGER_TAGS);
    for (auto&& TTag : TriggerTagsArray)
        BlockToLoad->AddTag(TTag->AsString());

    // Assets
    auto AssetsArray = NodeJSON->GetArrayField(NSID::Node::ASSETS);
    for (auto&& AssetValue : AssetsArray)
    {
        FString AssetClass = AssetValue->AsObject()->GetStringField(NSID::Node::Asset::CLASS);

        auto AssetPathsArray = AssetValue->AsObject()->GetArrayField(NSID::Node::Asset::URIS);
        TArray<FString> AssetPaths;
        for (auto&& AssetNameObj : AssetPathsArray)
            AssetPaths.Push(AssetNameObj->AsString());
        
        // Put assets into Block
        for (auto&& AssetPath : AssetPaths)
        {
            FSoftObjectPath AP = AssetPath;
            if (!BlockToLoad->GetAssetRefs().Contains(AssetClass))
                continue;

            const_cast<TArray<FSoftObjectPath>&>(BlockToLoad->GetAssetRefs()[AssetClass].Refs).Push(AP);
            if (!GetObjectFromPath(AP))
                UE_LOG(LogNarra, Warning, TEXT("Failed to import asset: [%s] into [%s] node [%s]"), *AssetPath, *BlockToLoad->GetStory()->GetName(), *BlockToLoad->GetEditorName());
        }
    }
}

const FSlateBrush* UNStoryGraphNode::GetIconBrush(int32 Size, const FLinearColor& Color) const
{
    FString NodeClass = GetClass()->GetName().Mid(strlen("NStoryGraphNode_"));
    auto* Icon = FNarraStyle::Get()->CreateColoredImageBrush("Editor/Icons/Node/" + NodeClass + "256", { (float)Size, (float)Size }, (Color == FLinearColor::Transparent) ? GetNodeTitleColor() : Color);
    return Icon;
}

void UNStoryGraphNode::LoadBlockLinksFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> NodeJSON) const
{
    // In links
    auto InLinksArray = NodeJSON->GetArrayField(NSID::Node::IN_LINKS);
    TArray<FNStoryBlockLink> InLinks;

    for (auto&& InLinkData : InLinksArray)
    {
        const TSharedPtr<FJsonObject>* InLinkObj;
        InLinkData->TryGetObject(InLinkObj);

        FString LinkedBlockName = (*InLinkObj)->GetStringField(NSID::Node::Link::LINKED_NODE_ID);
        UNStoryBlock* LinkedBlock = *BlockToLoad->GetStory()->GetBlocks().FindByPredicate([&LinkedBlockName](auto* B) { return B->GetName() == LinkedBlockName; });
        int32 PinIdx = (*InLinkObj)->GetNumberField(NSID::Node::Link::PIN_IDX);
        int32 LinkedPinIdx = (*InLinkObj)->GetNumberField(NSID::Node::Link::LINKED_PIN_IDX);

        InLinks.Add({ LinkedBlock, PinIdx, LinkedPinIdx });
    }

    // Out links
    auto OutLinksArray = NodeJSON->GetArrayField(NSID::Node::OUT_LINKS);
    TArray<FNStoryBlockLink> OutLinks;

    for (auto&& OutLinkData : OutLinksArray)
    {
        const TSharedPtr<FJsonObject>* OutLinkObj;
        OutLinkData->TryGetObject(OutLinkObj);

        FString LinkedBlockName = (*OutLinkObj)->GetStringField(NSID::Node::Link::LINKED_NODE_ID);
        UNStoryBlock* LinkedBlock = *BlockToLoad->GetStory()->GetBlocks().FindByPredicate([&LinkedBlockName](auto* B) { return B->GetName() == LinkedBlockName; });
        int32 PinIdx = (*OutLinkObj)->GetNumberField(NSID::Node::Link::PIN_IDX);
        int32 LinkedPinIdx = (*OutLinkObj)->GetNumberField(NSID::Node::Link::LINKED_PIN_IDX);

        OutLinks.Add({ LinkedBlock, PinIdx, LinkedPinIdx });
    }

    // Set to block
    BlockToLoad->SetLinks(InLinks, OutLinks);
}

void UNStoryGraphNode::CreateCasePin(const FName& Type, const FString& Name, const FString& StaticName, int32 PinIndex /*=-1*/)
{
	FCreatePinParams Params;
	Params.Index = PinIndex;

	auto* Pin = CreateOutputPin(Type, Name, FString(), Params);
	Pin->bAdvancedView = true;
	Pin->DefaultValue = StaticName;
}

void UNStoryGraphNode::ResetOutputPins()
{
	static int32 DetailIdx = 0;

	// Remove all output pins.
	for (int32 i = 0; i < Pins.Num(); ++i)
	{
		if (Pins[i]->Direction == EGPD_Output)
		{
			GetGraph()->GetSchema()->BreakPinLinks(*Pins[i], false);
			RemovePin(Pins[i--]);
		}
	}

	CreateDefaultOutputPins();

	GetGraph()->NotifyGraphChanged();
}

void UNStoryGraphNode::CreateDefaultOutputPins()
{
	CreateOutputPin(UNStoryGraphSchema::PC_Exec, Pins::OutDefault);
}

void UNStoryGraphNode::SetValidationState(ENValidationState State, const FString& Message)
{
	if (State == ValidationState && Message == ValidationMessage)
		return;

	ValidationState = State;
	ValidationMessage = Message;

	GetGraph()->NotifyGraphChanged();
}

void UNStoryGraphNode::SetTraction(ENNodeTraction InTraction)
{
	Traction = InTraction;
	GetGraph()->NotifyGraphChanged();
}

void UNStoryGraphNode::UpdateHelpers()
{
	// Update unions to see this node.
	for (auto* GNode : GetStoryGraph()->Nodes)
		if (auto* Helper = Cast<UNStoryGraphHelper>(GNode))
			if (NodePosX > Helper->NodePosX && NodePosX < Helper->NodePosX + Helper->NodeWidth && NodePosY > Helper->NodePosY && NodePosY < Helper->NodePosY + Helper->NodeHeight)
				Helper->AddNode(this);
			else
				Helper->RemoveNode(this);
}

FText UNStoryGraphNode::GetTooltipText() const
{
	FFormatNamedArguments Args;
	Args.Add(TEXT("Description"), FText::FromString(const_cast<UNStoryGraphNode*>(this)->GetDesc()));

    if (!GetValidationMessage().IsEmpty())
    {
        Args.Add(TEXT("Validation"), FText::FromString(GetValidationMessage()));
        return FText::Format(LOCTEXT("GraphNodeTooltip", "{Description}\n{Validation}"), Args);
    }
    else
    {
        return FText::Format(LOCTEXT("GraphNodeTooltip", "{Description}"), Args);
    }
}

void UNStoryGraphNode::NodeConnectionListChanged()
{
    // Save links to the block.
    if (GetStoryGraph()->bIsLoadingStory || GetStoryGraph()->bIsPastingNodes || bIsLoadingLinks)
        return;

    TArray<FNStoryBlockLink> InLinks, OutLinks;

    for (auto* Pin : Pins)
    {
        for (auto* LinkedPin : Pin->LinkedTo)
        {
            auto* LinkedBlock = Cast<UNStoryGraphNode>(LinkedPin->GetOwningNode())->GetBlock();

            if (Pin->Direction == EGPD_Input)
                InLinks.Push({ LinkedBlock, GetPinIndexInDirection(Pin, EGPD_Input), GetPinIndexInDirection(LinkedPin, EGPD_Output) });
            else
                OutLinks.Push({ LinkedBlock, GetPinIndexInDirection(Pin, EGPD_Output), GetPinIndexInDirection(LinkedPin, EGPD_Input) });
        }
    }

    Block->SetLinks(InLinks, OutLinks);
}

void UNStoryGraphNode::PinConnectionListChanged(UEdGraphPin* ChangedPin)
{
	// NOTE: GraphNode.OutputPin.LinkedTo are kept in sync with the StoryBlock.Children
	check(ChangedPin->GetOwningNode() == this);

    NodeConnectionListChanged();
}

void UNStoryGraphNode::GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const
{
	// These actions (commands) are handled and registered in the FStoryEditor class
    if (!Context->Node || IsRootNode())
        return;

    // Menu for right clicking on node
	auto&& GeneralSection = Menu->AddSection("General");
	{
        GeneralSection.AddMenuEntry(FGenericCommands::Get().Delete);
		// Menu->AddMenuEntry(FGenericCommands::Get().Cut);
        GeneralSection.AddMenuEntry(FGenericCommands::Get().Copy);
	}

	auto&& BreakpointsSection = Menu->AddSection("EdGraphSchemaBreakpoints", LOCTEXT("BreakpointsHeader", "Breakpoints"));
	{
        BreakpointsSection.AddMenuEntry(FGraphEditorCommands::Get().ToggleBreakpoint);
        BreakpointsSection.AddMenuEntry(FGraphEditorCommands::Get().AddBreakpoint);
        BreakpointsSection.AddMenuEntry(FGraphEditorCommands::Get().RemoveBreakpoint);
        BreakpointsSection.AddMenuEntry(FGraphEditorCommands::Get().EnableBreakpoint);
        BreakpointsSection.AddMenuEntry(FGraphEditorCommands::Get().DisableBreakpoint);
	}

    // Tags
    if (Block->IsBlocking())
    {
        auto&& TagsSection = Menu->AddSection("Tags");
        {
            auto newTagLambda = [this]()
            {
                FScopedTransaction const Transaction(LOCTEXT("StoryEditCreateTag", "Create Tag"));
                const_cast<UNStoryGraphNode*>(this)->Modify();

                Block->AddTag(TEXT(""));
                GetStoryGraph()->NotifyGraphChanged();
            };

            TagsSection.AddMenuSeparator("preTagSep");
            TagsSection.AddMenuEntry("AddNewTag", FText::FromString(TEXT("Add new tag")), FText(), FSlateIcon(), FExecuteAction::CreateLambda(newTagLambda));

            TSet<FString> AllTags;

            for (auto* B : GetStory()->GetBlocks())
                for (auto&& Tag : B->GetTags())
                    AllTags.Add(Tag);

            if (AllTags.Num())
            {
                auto FillTagsSubmenu = [this, AllTags](FMenuBuilder& InMenuBuilder)
                {
                    InMenuBuilder.BeginSection("NodeTagAddition", FText());
                    for (auto&& Tag : AllTags)
                    {
                        if (Block->GetTags().Contains(Tag))
                            continue;

                        InMenuBuilder.AddMenuEntry(FText::FromString(Tag), FText(), FSlateIcon(), FExecuteAction::CreateLambda([this, Tag]
                            {
                                FScopedTransaction const Transaction(LOCTEXT("StoryEditAddTag", "Add Tag"));
                                const_cast<UNStoryGraphNode*>(this)->Modify();

                                Block->RemoveTriggerTag(Tag);
                                Block->AddTag(Tag);
                                GetStoryGraph()->NotifyGraphChanged();
                            }));
                    }
                    InMenuBuilder.EndSection();
                };

                TagsSection.AddSubMenu(
                    TEXT("Add tag"),
                    FText::FromString(TEXT("Add tag")),
                    FText(),
                    FNewMenuDelegate::CreateLambda(FillTagsSubmenu),
                    false,
                    FSlateIcon(),
                    false
                );

                auto FillTriggerTagsSubmenu = [this, AllTags](FMenuBuilder& InMenuBuilder)
                {
                    InMenuBuilder.BeginSection("NodeTriggerTagAddition", FText());
                    for (auto&& Tag : AllTags)
                    {
                        if (Block->GetTriggerTags().Contains(Tag))
                            continue;

                        InMenuBuilder.AddMenuEntry(FText::FromString(Tag), FText(), FSlateIcon(), FExecuteAction::CreateLambda([this, Tag]
                            {
                                FScopedTransaction const Transaction(LOCTEXT("StoryEditAddTag", "Add Trigger Tag"));
                                const_cast<UNStoryGraphNode*>(this)->Modify();

                                Block->RemoveTag(Tag);
                                Block->AddTriggerTag(Tag);
                                GetStoryGraph()->NotifyGraphChanged();
                            }));
                    }
                    InMenuBuilder.EndSection();
                };

                TagsSection.AddSubMenu(
                    TEXT("Add trigger tag"),
                    FText::FromString(TEXT("Add trigger tag")),
                    FText(),
                    FNewMenuDelegate::CreateLambda(FillTagsSubmenu),
                    false,
                    FSlateIcon(),
                    false
                );
            }
        }
    }
}

TSharedPtr<SGraphNode> UNStoryGraphNode::CreateVisualWidget()
{
    return SNew(SNStoryGraphNode, this);
}

TSharedPtr<SWidget> UNStoryGraphNode::CreateComponentPreview(UNStoryGraphNode* OwnerNode, UNStoryBlock* InBlock)
{
    return SNew(SNStoryNodeComponent, OwnerNode, InBlock);
}

// End UEdGraphNode interface
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void UNStoryGraphNode::SetPosition(const FVector2D& NewPosition)
{
	NodePosX = NewPosition.X;
	NodePosY = NewPosition.Y;
	Block->SetEditorLocation({NodePosX, NodePosY});
}

UEdGraphPin* UNStoryGraphNode::GetInputPin(const FString& Name) const
{
	auto PinIt = Pins.FindByPredicate([&Name](const auto* Pin) { return Pin->Direction == EGPD_Input && Pin->DefaultValue == Name; });
	return PinIt ? *PinIt : nullptr;
}

UEdGraphPin* UNStoryGraphNode::GetOutputPin(const FString& Name) const
{
	auto PinIt = Pins.FindByPredicate([&Name](const auto* Pin) { return Pin->Direction == EGPD_Output && Pin->DefaultValue == Name; });
	return PinIt ? *PinIt : nullptr;
}

TArray<UEdGraphPin*> UNStoryGraphNode::GetInputPins(bool IncludePhantomAdd) const
{
	TArray<UEdGraphPin*> Result;

	for (auto* Pin : Pins)
		if ((Pin->Direction == EGPD_Input) && (IncludePhantomAdd || Pin->PinType.PinCategory != UNStoryGraphSchema::PC_PhantomAdd))
			Result.Push(Pin);

	return Result;
}

TArray<UEdGraphPin*> UNStoryGraphNode::GetOutputPins(bool IncludePhantomAdd) const
{
	TArray<UEdGraphPin*> Result;

	for (auto* Pin : Pins)
		if ((Pin->Direction == EGPD_Output) && (IncludePhantomAdd || (Pin->PinType.PinCategory != UNStoryGraphSchema::PC_PhantomAdd && Pin->PinType.PinCategory != UNStoryGraphSchema::PC_ContentPhantomAdd)))
			Result.Push(Pin);

	return Result;
}

FSlateIcon UNStoryGraphNode::GetIconAndTint(FLinearColor& OutColor) const
{
	OutColor = FLinearColor::White;

	static FSlateIcon Icon("EditorStyle", "GraphEditor.Comment_16x");
	return Icon;
}



#undef LOCTEXT_NAMESPACE
