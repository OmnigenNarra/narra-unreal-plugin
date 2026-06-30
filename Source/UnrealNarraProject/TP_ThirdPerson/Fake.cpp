#include "Fake.h"
#include "UnrealNarra/Runtime/Story/NarraStory.h"
#include "TimerManager.h"
#include "UnrealNarra/Runtime/ProtagonistComponent.h"
#include "UnrealNarra/Runtime/NarraBlueprintLibrary.h"
#include "CoreUObject/Public/UObject/ConstructorHelpers.h"
#include "Engine/Classes/Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"

///////////////////////////////////////////////////////////////////////
// Everything done here is purely for development debugging purposes.  //
///////////////////////////////////////////////////////////////////////

ANarraFake::ANarraFake()
{
	static ConstructorHelpers::FObjectFinder<UNStory> Story(TEXT("/Game/Narra/SampleAssets/Stories/TestStory"));
	TestStory = Story.Object;
	
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void ANarraFake::BeginPlay()
{
	Super::BeginPlay();

	// Setup
	Narra = FNarra::GetInstance();
    UNarraProtagonistComponent::FindInteractableEntities.BindUFunction(UNarraBlueprintLibrary::StaticClass()->GetDefaultObject(), "NarraFindInteractableEntitiesTPP");
	Narra->SetPlayerController(UGameplayStatics::GetPlayerController(GetWorld(), 0));
	//Narra->BindInput(UNAction_Interact::StaticClass(), EKeys::I);
	//Narra->BindInput(UNAction_Collect::StaticClass(), EKeys::T);
	//Narra->BindInput(UNAction_Destroy::StaticClass(), EKeys::Y);
    //Narra->SetLocation(FindAssetByName<UNEntity>(TEXT("World")));

	/*FInputActionKeyMapping& ActionMappingsToAdd

	for (const FInputActionKeyMapping& ActionKeyMapping : ActionMappingsToAdd)
	{
		InputSettingsCDO->AddActionMapping(ActionKeyMapping);
	}*/

	// Play
	Narra->StartStory(TestStory);
}

void ANarraFake::BeginDestroy()
{
	if (Narra)
		Narra->EndStory(TestStory, TEXT(""));

	FNarra::DestroyInstance();

	Super::BeginDestroy();
}

void ANarraFake::Tick(float)
{
	auto* PlayerCharacter = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0);
    if (PlayerCharacter)
    {
        auto PlayerPos = PlayerCharacter->GetActorLocation();
        GEngine->AddOnScreenDebugMessage(88888, 1, FColor::Cyan, FString::Printf(TEXT("Player Position: %.0f, %.0f, %.0f"), PlayerPos.X, PlayerPos.Y, PlayerPos.Z));
    }
}

