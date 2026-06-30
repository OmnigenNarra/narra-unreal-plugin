#pragma once

#include "UnrealNarra/Runtime/Narra.h"
#include "UnrealNarra/Runtime/Story/Blocks/CustomStoryBlock.h"
#include "GameFramework/SaveGame.h"

#if WITH_EDITOR
#include "UnrealNarraEditor/Editor/Story/Nodes/CustomStoryGraphNode.h"
#include "UnrealNarraEditor/Editor/Story/Nodes/SCustomStoryGraphNode.h"
#endif

#include "NarraCustomBlockExtensions.generated.h"

//************* test block with various fields **********
struct TestStruct
{
	TestStruct() = default;
	bool operator==(const TestStruct& Other) const { return TheInt == Other.TheInt; }

	int32 TheInt;
};

UENUM()
enum class TestEnum
{
	A,
	B,
	C
};

UCLASS()
class UNCustomStoryBlock_Test : public UNCustomStoryBlock
{
	GENERATED_BODY()

public:
	UNCustomStoryBlock_Test();

	TestStruct StructValue;
	FString StringValue;
	TestEnum EnumValue;
};

#if WITH_EDITOR
UCLASS()
class UNCustomStoryGraphNode_Test : public UNCustomStoryGraphNode
{
	GENERATED_BODY()

	virtual FLinearColor GetNodeTitleColor() const override;
	virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;

	virtual void SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const override;
	virtual void LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const override;
};

class SNCustomStoryGraphNode_Test : public SNCustomStoryGraphNode
{
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
};
#endif


//************* print log *******************************
//block
UCLASS()
class UNCustomStoryBlock_PrintLog : public UNCustomStoryBlock
{
	GENERATED_BODY()
public:
	virtual void Complete() const override;

	FString LogMessage;
};

#if WITH_EDITOR
//node
UCLASS()
class UNCustomStoryGraphNode_PrintLog : public UNCustomStoryGraphNode
{
	GENERATED_BODY()

	virtual FLinearColor GetNodeTitleColor() const override;
	virtual TSharedPtr<SGraphNode> CreateVisualWidget() override;
};

//custom slate appearance for node
class SNCustomStoryGraphNode_PrintLog : public SNCustomStoryGraphNode
{
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
};
#endif



//************* SlowdDown/Speed up Game time *************
//block
UCLASS()
class UNCustomStoryBlock_ScopedSlowTime : public UNCustomStoryBlock
{
	GENERATED_BODY()

public:
	virtual bool IsBlocking() const override { return true; }
	virtual void Activate() const override
	{
		Super::Activate();

		UGameplayStatics::SetGlobalTimeDilation(FNarra::GetInstance()->GetPlayerController()->GetWorld(), DilationAmount);
	}
	virtual void Deactivate() const override
	{
		Super::Deactivate();

		if (FNarra::GetInstance() && FNarra::GetInstance()->GetPlayerController())
			UGameplayStatics::SetGlobalTimeDilation(FNarra::GetInstance()->GetPlayerController()->GetWorld(), 1.0f);
	}

	UPROPERTY()
		float DilationAmount;
};

#if WITH_EDITOR
//node
class SNCustomStoryGraphNode_ScopedSlowTime : public SNCustomStoryGraphNode
{
	virtual TSharedRef<SWidget> CreateNodeContentArea() override
	{
		NFIELD_Ref("Value", Cast<UNCustomStoryBlock_ScopedSlowTime>(GetBlock())->DilationAmount);
		return MakeContentArea();
	}
};

UCLASS()
class UNCustomStoryGraphNode_ScopedSlowTime : public UNCustomStoryGraphNode
{
	GENERATED_BODY()

	virtual TSharedPtr<SGraphNode> CreateVisualWidget() override
	{
		return SNew(SNCustomStoryGraphNode_ScopedSlowTime, this);
	}

	virtual void CreateDefaultOutputPins() override {};
};
#endif

// EXAMPLE NODES TO SAVE THE STATE OF NARRA GAPH STORIES AND CURRENT PLAYER LOCATION
UCLASS()
class UTestSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
		FVector Position;

	UPROPERTY(SaveGame)
		FNarraSaveGame NarraSave;
};

//************* Save Game *************
UCLASS()
class UNCustomStoryBlock_SaveGame : public UNCustomStoryBlock
{
	GENERATED_BODY()

public:
	virtual void PostComplete() const override;
};

#if WITH_EDITOR
UCLASS()
class UNCustomStoryGraphNode_SaveGame : public UNCustomStoryGraphNode
{
	GENERATED_BODY()
};
#endif



//************* Load Game *************
UCLASS()
class UNCustomStoryBlock_LoadGame : public UNCustomStoryBlock
{
	GENERATED_BODY()

public:
	virtual void PostComplete() const override;
};

#if WITH_EDITOR
UCLASS()
class UNCustomStoryGraphNode_LoadGame : public UNCustomStoryGraphNode
{
	GENERATED_BODY()
	//no output pins on load game, returns to old state of graph
	virtual void CreateDefaultOutputPins() override {}
};
#endif
