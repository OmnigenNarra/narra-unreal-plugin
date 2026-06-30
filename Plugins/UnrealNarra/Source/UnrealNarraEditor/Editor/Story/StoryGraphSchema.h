#pragma once

#include "CoreTypes.h"
#include "EdGraph/EdGraphSchema.h"

#include "Runtime/Story/Blocks/StoryBlock.h"
#include "ConnectionDrawingPolicy.h"

#include "UnrealNarraEditor/UnrealNarraEditor.h"

#include "StoryGraphSchema.generated.h"

class UNStoryBlock;
class UNStoryGraphNode;

struct FStoryGraphConnectionDrawingPolicy : FConnectionDrawingPolicy
{
	FStoryGraphConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID, float InZoomFactor, const FSlateRect& InClippingRect, class FSlateWindowElementList& InDrawElements);

	virtual void DetermineWiringStyle(UEdGraphPin* OutputPin, UEdGraphPin* InputPin, /*inout*/ FConnectionParams& Params) override;

	virtual void DrawConnection(int32 LayerId, const FVector2D& Start, const FVector2D& End, const FConnectionParams& Params) override;

	FLinearColor ActiveColor;
	FLinearColor InactiveColor;

	float ActiveWireThickness;
	float InactiveWireThickness;

	bool bDrawAnimatedBubbles = 1;
	
	/****** Custom colors *****/
	FLinearColor CompleteNodeColor;
	FLinearColor ActiveNodeColor;

};

UCLASS()
class UNREALNARRAEDITOR_API UNStoryGraphSchema : public UEdGraphSchema
{
	GENERATED_BODY()

public:
	// Allowable PinType.PinCategory values
	static const FName PC_Exec;
	static const FName PC_CustomExec;
    static const FName PC_ContentExec;
    static const FName PC_PhantomAdd;
    static const FName PC_ContentPhantomAdd;

	/** Check whether connecting these pins would cause a loop */
	bool ConnectionCausesLoop(const UEdGraphPin* InputPin, const UEdGraphPin* OutputPin) const;

	// Begin EdGraphSchema Interface
    virtual void GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const override;
	virtual void GetContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const override;
    virtual void CreateDefaultNodesForGraph(UEdGraph& Graph) const override;

    virtual FPinConnectionResponse CopyPinLinks(UEdGraphPin& CopyFromPin, UEdGraphPin& CopyToPin, bool bIsIntermediateCopy = false) const override;
    virtual const FPinConnectionResponse CanCreateConnection(const UEdGraphPin* PinA, const UEdGraphPin* PinB) const override;
    virtual bool TryCreateConnection(UEdGraphPin* PinA, UEdGraphPin* PinB) const override;
    virtual bool ShouldHidePinDefaultValue(UEdGraphPin* Pin) const override;
    virtual void OnPinConnectionDoubleCicked(UEdGraphPin* PinA, UEdGraphPin* PinB, const FVector2D& GraphPosition) const override;

    virtual void BreakNodeLinks(UEdGraphNode& TargetNode) const override;
    virtual void BreakPinLinks(UEdGraphPin& TargetPin, bool bSendsNodeNotifcation) const override;
    virtual void BreakSinglePinLink(UEdGraphPin* SourcePin, UEdGraphPin* TargetPin) const override;
    void BreakLinkTo(UEdGraphPin* TargetPin, UEdGraphPin* ToPin, bool bSendsNodeNotifcation) const;

	/** Called when asset(s) are dropped onto the specified node */
    virtual void DroppedAssetsOnGraph(const TArray<FAssetData>& Assets, const FVector2D& GraphPosition, UEdGraph* Graph) const override;
    virtual void GetAssetsGraphHoverMessage(const TArray<FAssetData>& Assets, const UEdGraph* HoverGraph, FString& OutTooltipText, bool& OutOkIcon) const override;

    // TODO: Check if we can go with false
    virtual bool ShouldAlwaysPurgeOnModification() const override { return true; }

	/* Returns new FConnectionDrawingPolicy from this schema */
    virtual FConnectionDrawingPolicy* CreateConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID,
		float InZoomFactor, const FSlateRect& InClippingRect,
		class FSlateWindowElementList& InDrawElements, class UEdGraph* InGraphObj) const override;
    //~ End EdGraphSchema Interface


private:
	/** Adds actions for creating every type of StoryNode */
	void GetAllStoryNodeActions(FGraphActionMenuBuilder& ActionMenuBuilder) const;

public:
	// Allowed PinType.PinCategory values
	static const FName PIN_CATEGORY_Input;
	static const FName PIN_CATEGORY_Output;

	// Categories for actions
	static const FText NODE_CATEGORY_Story;
	static const FText NODE_CATEGORY_Graph;
	static const FText NODE_CATEGORY_Convert;
};

USTRUCT()
struct FNStoryGraphCreateNodeAction : public FEdGraphSchemaAction
{
	GENERATED_BODY()

	FNStoryGraphCreateNodeAction() = default;
	FNStoryGraphCreateNodeAction(FText InNodeCategory, FText InMenuDesc, FText InToolTip, const int32 InGrouping, UClass* InNodeClass, UClass* InBlockClass, FText InKeywords = FText(), int32 InSectionID = 0);

	virtual UEdGraphNode* PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode) override;

	UClass* NodeClass = nullptr;
	UClass* BlockClass = nullptr;
};

USTRUCT()
struct FNStoryGraphCreateHelperAction : public FEdGraphSchemaAction
{
	GENERATED_BODY()

	FNStoryGraphCreateHelperAction() = default;
	FNStoryGraphCreateHelperAction(FText InNodeCategory, FText InMenuDesc, FText InToolTip, const int32 InGrouping, UClass* InEditorClass, UClass* InRuntimeClass, FText InKeywords = FText(), int32 InSectionID = 0);

	virtual UEdGraphNode* PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode) override;

    UClass* EditorClass = nullptr;
    UClass* RuntimeClass = nullptr;
};

