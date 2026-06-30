#pragma once

#include "CoreTypes.h"
#include "EdGraph/EdGraphNode.h"


#include "../StoryGraph.h"
#include "../StoryGraphSchema.h"

#include "StoryGraphNode.generated.h"

// Narra Serialization IDs
namespace NSID
{
    namespace Node
    {
        const FString ID                = "Id";
        const FString NAME              = "Name";
        const FString DESC              = "Description";
        const FString META              = "Meta";
        const FString TYPE              = "Type";
        const FString POSX              = "PosX";
        const FString POSY              = "PosY";
        const FString IN_LINKS          = "InLinks";
        const FString OUT_LINKS         = "OutLinks";
        const FString COMPONENTS        = "Components";
        const FString TAGS              = "Tags";
        const FString TRIGGER_TAGS      = "TriggerTags";
        const FString ASSETS            = "Assets";
        const FString OUTPUT_PINS       = "OutPins";

        namespace Link
        {
            const FString LINKED_NODE_ID    = "LinkedNodeId";
            const FString PIN_IDX           = "MyPinIndex";
            const FString LINKED_PIN_IDX    = "OtherPinIndex";
        }
        
        namespace Asset
        {
            const FString CLASS = "Class";
            const FString URIS = "Uris";
        }
    }
}

DECLARE_DELEGATE(FOnStoryNodeChanged)

UCLASS()
class UNREALNARRAEDITOR_API UNStoryGraphNode : public UEdGraphNode
{
	GENERATED_BODY()

public:
	UNStoryGraphNode();

    // Begin UObject interface
    virtual FString GetDesc() override { return FString::Printf(TEXT("Implement U%s::GetDesc()"), *GetClass()->GetName()); }
    // End UObject interface

    // Begin UEdGraphNode interface
	virtual void PostLoad() override;
	virtual void PostDuplicate(bool bDuplicateForPIE) override;
	virtual bool Modify(bool bAlwaysMarkDirty = true) override;
    virtual void ReconstructNode() override;
    virtual void OnPinRemoved(UEdGraphPin* InRemovedPin) override;
    virtual bool CanSplitPin(const UEdGraphPin* Pin) const override { return false; }
    virtual bool CanCreateUnderSpecifiedSchema(const UEdGraphSchema* Schema) const override;
    virtual bool ShowPaletteIconOnNode() const override { return true; }
    virtual void AllocateDefaultPins() override;
    virtual FLinearColor GetNodeTitleColor() const override { return FLinearColor::Gray; }
    virtual FSlateIcon GetIconAndTint(FLinearColor& OutColor) const override;
    virtual FText GetNodeTitle(ENodeTitleType::Type TitleType) const override;
    virtual FText GetTooltipText() const override;
    virtual bool CanDuplicateNode() const override { return true; }
    virtual bool CanUserDeleteNode() const override { return !IsRootNode(); }
    virtual void NodeConnectionListChanged() override;
    virtual void PinConnectionListChanged(UEdGraphPin* Pin) override;
    virtual void GetNodeContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;
    // End UEdGraphNode interface

    // Begin UNStoryGraphNode interface
    virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
    virtual TSharedPtr<SWidget> CreateComponentPreview(UNStoryGraphNode* InOwnerNode, UNStoryBlock* InBlock);
    virtual bool IsRootNode() const { return false; }
    virtual bool CanConvertToComponent() const { return true; }
    virtual bool CanHaveComponents() const { return true; }
    virtual void CreateDefaultOutputPins();
    virtual FString GetCategory() const { return TEXT("Dialogue"); }
    virtual bool HasAdvancedView() const { return true; }
    virtual bool InvertHeaderTextColor() const { return false; }
    virtual void PostInitialize();
    virtual void PreDestroy();
    virtual void SetBlock(UNStoryBlock* InNode);
    virtual UEdGraphPin* CreateInputPin(const FName& Type, const FString& Name, const FString& DisplayName = FString(), const FCreatePinParams& PinParams = FCreatePinParams());
    virtual UEdGraphPin* CreateOutputPin(const FName& Type, const FString& Name, const FString& DisplayName = FString(), const FCreatePinParams& PinParams = FCreatePinParams());
    virtual UEdGraphPin* CreateCustomPin(EEdGraphPinDirection Dir, const FString& DisplayName = FString(), const FCreatePinParams& PinParams = FCreatePinParams());
    virtual void OnRemoveCustomPin(UEdGraphPin* PinAboutToBeRemoved) {};
    virtual void SaveToJSON(UNStoryBlock* BlockToSave, class FJsonObject& JSONObj) const;
    virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& MetaObj) const {};
    virtual void LoadBlockContentFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> NodeJSON) const;
    virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const {};
    virtual void HandleExternalPropertyChange(const FPropertyChangedEvent& PropertyChangedEvent, class FProperty* PropertyThatChanged) {};
    virtual const FSlateBrush* GetIconBrush(int32 Size, const FLinearColor& Color = FLinearColor::Transparent) const;
    // End UNStoryGraphNode interface

    // General
    UNStoryBlock* GetBlock() const { return Block; }
    UNStory* GetStory() const { return GetStoryGraph()->GetStory(); }
    UNStoryGraph* GetStoryGraph() const { return CastChecked<UNStoryGraph>(GetGraph()); }
    const UNStoryGraphSchema* GetStoryGraphSchema() const { return GetStoryGraph()->GetStoryGraphSchema(); }
    void UpdateHelpers();
    FOnStoryNodeChanged OnNodeChanged;

    // Position
	FVector2D GetPosition() const { return FVector2D(NodePosX, NodePosY); }
	void SetPosition(const FVector2D& NewPosition);

    // Pins and links
    UEdGraphPin* GetInputPin(const FString& Name) const;
    UEdGraphPin* GetOutputPin(const FString& Name) const;
    TArray<UEdGraphPin*> GetInputPins(bool IncludePhantomAdd = true) const;
    TArray<UEdGraphPin*> GetOutputPins(bool IncludePhantomAdd = true) const;
    void CreateCasePin(const FName& Type, const FString& Name, const FString& StaticName = FString(), int32 PinIndex = -1);
    void ResetOutputPins();
    bool LoadLinksFromBlock();

    // Validator
    void SetValidationState(ENValidationState State, const FString& Message = "");
	ENValidationState GetValidationState() const { return ValidationState; }
	const FString& GetValidationMessage() const { return ValidationMessage; }
    void SetTraction(ENNodeTraction InTraction);
	ENNodeTraction GetTraction() const { return Traction; }

    // Serialization helpers.
    UClass* LoadNodeClassFromJSON(TSharedPtr<FJsonObject> NodeJSON) const;
    void LoadBlockLinksFromJSON(UNStoryBlock* Block, TSharedPtr<FJsonObject> NodeJSON) const;
    void PasteLinksFromJSON(UNStoryBlock* Block, TSharedPtr<FJsonObject> NodeJSON) const;

    mutable bool bIsLoadingLinks;

protected:
    /** The Story Node this graph node references.  */
    UPROPERTY(EditAnywhere, Instanced, Category = StoryGraphNode, Meta = (ShowOnlyInnerProperties))
        UNStoryBlock* Block;

	ENValidationState ValidationState;
	FString ValidationMessage;
	ENNodeTraction Traction;
};

