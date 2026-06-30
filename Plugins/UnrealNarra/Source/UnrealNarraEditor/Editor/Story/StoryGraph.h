#pragma once

#include "CoreMinimal.h"
#include "EdGraph/EdGraph.h"

#include "Runtime/Story/NarraStory.h"
#include "Editor/NarraEditorUtils.h"

#include "StoryGraph.generated.h"

class UNStoryGraphNode;
class UNStoryGraphSchema;
class FNStoryEditor;

UCLASS()
class UNREALNARRAEDITOR_API UNStoryGraph : public UEdGraph
{
	GENERATED_BODY()

public:
    // Statics
    static void SetConnectionValidationState(UEdGraphPin* InputPin, UEdGraphPin* OutputPin, ENValidationState State);

    // Begin UObject interface
    bool Modify(bool bAlwaysMarkDirty = true) override;
    // End UObject interface
    
	// Begin UEdGraph interface
	bool RemoveGraphNode(UEdGraphNode* NodeToRemove);
    // End UEdGraphInterface

    void SetStoryEditor(const FNStoryEditor* SEditor);
	UNStory* GetStory() const;
    const UNStoryGraphSchema* GetStoryGraphSchema() const;

	// Creates the graph nodes from the Story
	void CreateGraphNodesFromStory();
    UNStoryGraphNode* LoadStoryBlock(UNStoryBlock* Block);
    UEdGraphNode* LoadStoryHelper(UNStoryHelper* Helper);
    UNStoryGraphNode* FindStoryNode(UNStoryBlock* Block);

	// Remove all nodes from the graph. No notification.
	void RemoveAllNodes();

    // Export
    TSharedPtr<FJsonObject> ExportToJSON() const;
    void ExportToJSONFile() const;
    static TSharedPtr<FJsonObject> SerializeEntityType(UClass* Type);

	// Creates a graph node.
    // @param Location: On graph canvas location
    // @param EditorClass: Node/Helper class to spawn
    // @param RuntimeClass: Matching Block/Helper class to spawn
    // @param RuntimeObjectToSet: Existing block/helper to pair with newly created node; Use this with RuntimeClass = nullptr
	UEdGraphNode* CreateNodeInEditor(const FVector2D& Location, TSubclassOf<UEdGraphNode> EditorClass, UClass* RuntimeClass, UObject* RuntimeObjectToSet = nullptr);

	bool bIsLoadingStory;
	bool bIsPastingNodes;

private:
	UNStoryGraph(const FObjectInitializer& ObjectInitializer);
    const FNStoryEditor* StoryEditor;
};

