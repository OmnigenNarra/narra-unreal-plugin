#pragma once
#include "UObject/Interface.h"
#include "Delegates/DelegateCombinations.h"
#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Runtime/Objective/NarraObjective.h"
#include "GameFramework/HUD.h"
#include "NarraHUD.generated.h"

class UNStoryBlock_Choice;

UINTERFACE(BlueprintType)
class UNarraHUDInterface : public UInterface
{
    GENERATED_BODY()
};

class INarraHUDInterface
{
public:
    GENERATED_BODY()

    // C++
	virtual void AddDialogueLine(const FString& Key, const FText& TextToDisplay, class UNEntity* Character = nullptr) = 0;
	virtual void RemoveDialogueLine(const FString& Key) = 0;
	virtual void AddChoiceOption(const FText& Option, const UNStoryBlock_Choice* OptionBlock, float Timeout = -1.0f) = 0;
    virtual void UpdateObjective(class UNObjective* Objective, ENObjectiveState PreviousState, ENObjectiveState NewState) = 0;
	virtual void SetCurrentInteractions(const TMap<FString, class UNarraEntityComponent*>& Interactions) = 0;
    
    // BP
    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Narra|HUD")
        void Narra_AddDialogueLine(const FString& Key, const FText& TextToDisplay, class UNEntity* Character = nullptr);

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Narra|HUD")
        void Narra_RemoveDialogueLine(const FString& Key);

    UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Narra|HUD")
        void Narra_AddChoiceOption(const FText& Option, const UNStoryBlock_Choice* OptionBlock, float Timeout = -1.0f);

    UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Narra|HUD")
        void Narra_UpdateObjective(class UNObjective* Objective, ENObjectiveState PreviousState, ENObjectiveState NewState);

    UFUNCTION(BlueprintImplementableEvent, BlueprintCallable, Category = "Narra|HUD")
        void Narra_SetCurrentInteractions(const TMap<FString, class UNarraEntityComponent*>& Interactions);
};

#define CALL_NARRA_HUD(Method, ...) \
    if (auto* CppHudInterface = FNarra::GetInstance()->GetHUDInterface()) \
        CppHudInterface->##Method##(__VA_ARGS__); \
    else if (FNarra::GetInstance()->GetHUD() && FNarra::GetInstance()->GetHUD()->GetClass()->ImplementsInterface(UNarraHUDInterface::StaticClass())) \
        INarraHUDInterface::Execute_Narra_##Method##(FNarra::GetInstance()->GetHUD(), __VA_ARGS__); \
    else \
        UE_LOG(LogNarra, Error, TEXT("Game HUD does not implement UNarraHUDInterface!"));