#include "NarraCustomBlockExtensions.h"

#include "UnrealNarra/Runtime/Fact/NarraFact.h"

#if WITH_EDITOR
#include "Json/Public/Dom/JsonObject.h"
#include "Json/Public/Dom/JsonValue.h"
#endif

//************* test block with various fields ***************************************************

template<>
FText NToText(const TestStruct& TS)
{
	return NToText(TS.TheInt);
}

template<>
TestStruct NFromText(const FText& Text)
{
	TestStruct TS;
	TS.TheInt = NFromText<int32>(Text);
	return TS;
}

IMPLEMENT_UENUM_TEXT_CONVERSION(TestEnum)

UNCustomStoryBlock_Test::UNCustomStoryBlock_Test()
{
	RegisterAssetType(UNFact::StaticClass());
	RegisterAssetType(UNEntity::StaticClass());
}

#if WITH_EDITOR

FLinearColor UNCustomStoryGraphNode_Test::GetNodeTitleColor() const
{
	return FLinearColor::Black;
}

TSharedPtr<SGraphNode> UNCustomStoryGraphNode_Test::CreateVisualWidget()
{
	return SNew(SNCustomStoryGraphNode_Test, this);
}

void UNCustomStoryGraphNode_Test::SaveToJSONMeta(UNStoryBlock* BlockToSave, class FJsonObject& JSONMeta) const
{
	auto* BlockISave = Cast<UNCustomStoryBlock_Test>(BlockToSave);

	Super::SaveToJSONMeta(BlockToSave, JSONMeta);
	JSONMeta.SetStringField("Enum", NToText(BlockISave->EnumValue).ToString());
	JSONMeta.SetStringField("String", BlockISave->StringValue);
	JSONMeta.SetStringField("Struct", NToText(BlockISave->StructValue).ToString());
}

void UNCustomStoryGraphNode_Test::LoadBlockMetadataFromJSON(UNStoryBlock* BlockToLoad, TSharedPtr<FJsonObject> MetaObj) const
{
	auto* BlockILoad = Cast<UNCustomStoryBlock_Test>(BlockToLoad);

	Super::LoadBlockMetadataFromJSON(BlockToLoad, MetaObj);
	BlockILoad->EnumValue = NFromText<TestEnum>(FText::FromString(MetaObj->GetStringField("Enum")));
	BlockILoad->StringValue = MetaObj->GetStringField("String");
	BlockILoad->StructValue = NFromText<TestStruct>(FText::FromString(MetaObj->GetStringField("Struct")));
}

TSharedRef<SWidget> SNCustomStoryGraphNode_Test::CreateNodeContentArea()
{
	NFIELD_Ref("Test String Simple Field", Cast<UNCustomStoryBlock_Test>(GetBlock())->StringValue);
	NFIELD_GS("Test String Field",
		TNFieldGS<FString>::Getter::CreateLambda([this]() { return Cast<UNCustomStoryBlock_Test>(GetBlock())->StringValue; }),
		TNFieldGS<FString>::Setter::CreateLambda([this](auto NewValue) { Cast<UNCustomStoryBlock_Test>(GetBlock())->StringValue = NewValue.Left(100); })
	);

	NFIELD_Ref("Custom Class Field", Cast<UNCustomStoryBlock_Test>(GetBlock())->StructValue);

	NFIELD_Combo_Ref("Enum Simple Field", GET_ENUMS_FOR_COMBO_BOX(TestEnum), Cast<UNCustomStoryBlock_Test>(GetBlock())->EnumValue);
	NFIELD_Combo_GS("Enum Field", GET_ENUMS_FOR_COMBO_BOX(TestEnum),
		TNFieldComboGS<TestEnum>::Getter::CreateLambda([this]() {return Cast<UNCustomStoryBlock_Test>(GetBlock())->EnumValue; }),
		TNFieldComboGS<TestEnum>::Setter::CreateLambda([this](auto NewValue) { Cast<UNCustomStoryBlock_Test>(GetBlock())->EnumValue = NewValue; })
	);

	NFIELD_Asset("Fact Asset Field", UNFact::StaticClass());
	NFIELD_Asset("Character Asset Field", UNEntity::StaticClass(), 0, CreateEntityAssetFilter({ UNEntityTypeCharacter::StaticClass() }));

	return MakeContentArea();
}
#endif


/********************** print log **********************************************************/

void UNCustomStoryBlock_PrintLog::Complete() const
{
	UE_LOG(LogNarra, Warning, TEXT("%s"), *LogMessage);
	Super::Complete();
}

#if WITH_EDITOR
FLinearColor UNCustomStoryGraphNode_PrintLog::GetNodeTitleColor() const
{
	return FLinearColor::Blue;
}

TSharedPtr<SGraphNode> UNCustomStoryGraphNode_PrintLog::CreateVisualWidget()
{
	return SNew(SNCustomStoryGraphNode_PrintLog, this);
}

TSharedRef<SWidget> SNCustomStoryGraphNode_PrintLog::CreateNodeContentArea()
{
	NFIELD_Ref("Message Log", Cast<UNCustomStoryBlock_PrintLog>(GetBlock())->LogMessage);
	return MakeContentArea();
}
#endif

/************************* Save and Load Game *************************************************/

void UNCustomStoryBlock_SaveGame::PostComplete() const
{
	UTestSaveGame* SaveGameInstance = Cast<UTestSaveGame>(UGameplayStatics::CreateSaveGameObject(UTestSaveGame::StaticClass()));

	// Save position.
	SaveGameInstance->Position = FNarra::GetInstance()->GetPlayerController()->GetPawn()->GetActorLocation();
	SaveGameInstance->NarraSave = FNarra::GetInstance()->Save();

	UGameplayStatics::SaveGameToSlot(SaveGameInstance, TEXT("TestSaveSlot"), 0);
}

void UNCustomStoryBlock_LoadGame::PostComplete() const
{
	UTestSaveGame* LoadGameInstance = Cast<UTestSaveGame>(UGameplayStatics::CreateSaveGameObject(UTestSaveGame::StaticClass()));
	LoadGameInstance = Cast<UTestSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("TestSaveSlot"), 0));

	// Load position
	FNarra::GetInstance()->GetPlayerController()->GetPawn()->SetActorLocation(LoadGameInstance->Position, false, nullptr, ETeleportType::TeleportPhysics);
	FNarra::GetInstance()->Load(LoadGameInstance->NarraSave);
}
