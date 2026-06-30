/// Actor only for testing online functions !!!

#pragma once

#include "GameFramework/Actor.h"
#include "Runtime/Online/NarraOnline.h"
#include "NarraOnlineTest.generated.h"

UCLASS()
class UNREALNARRAEDITOR_API ANarraOnlineTest : public AActor
{
    GENERATED_BODY()

public:
      
    ANarraOnlineTest();

    ANarraOnlineTest (const class FObjectInitializer& ObjectInitializer);

private:

    void Initialize();

     // Called when the game starts or when spawned
    virtual void BeginPlay() override;

    void OnReceiveLogin (OnlineReturnCode Code, const FString & Msg);

};