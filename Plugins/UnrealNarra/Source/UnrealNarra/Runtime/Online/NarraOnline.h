#pragma once

///TODO: This should not happen, but... when we correct login, then receive some answer from server with response we are not logged in, we should detect it and show login window !
///TODO: We need to do something when we save on cloud but on disk we can't
///TODO: We can close login window !!!!! (after open story editor, we shouldn't!!!)
///TODO: RequestStoryMap - trzeba w którymœ momencie to zabezpieczenie sprawdzaæ i nie odpalaæ kolejnych eventów jeœli jest wype³nione. Mo¿e trzeba podzieliæ t¹ zmienn¹ na kilka w zale¿noœci od typu requestu
///TODO: RequestStoryMap - trzeba czyœciæ jeœli jest niepowodzenie requestu
///TODO: RequestStoryMap - sprawdziæ czy wszystkie wyjœcia if...else... czy jest czyszczone
///TODO: Do function w Compare Time checking uasset time corrupt


#include "GameFramework/Actor.h"
#include "Runtime/Online/HTTP/Public/Http.h"
#include "NarraOnline.generated.h"

UENUM()
enum class OnlineReturnCode
{
    Successful = 0,
    Wrong,              /// WrongAuthorization
    ServerError,
    Unknown
};

struct FRequestSend
{
    bool                        IsSent;
    TSharedPtr<IHttpRequest>    Request;
};


/// Delegate broadcasted when receive answer from serwer
/// When Code == Successful, we do're not interesting Message
/// When Code != Successful, we can use Message parameter
//DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnNarraOnlineReceived_Login, OnlineReturnCode, Code, const FString&, Message);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnNarraOnlineReceived_Login, OnlineReturnCode, const FString&);
DECLARE_MULTICAST_DELEGATE_FiveParams(FOnNarraOnlineReceived_PackageSendNew, TSharedPtr<IHttpRequest>, OnlineReturnCode, const FString&, const FString&, const FString&);
DECLARE_MULTICAST_DELEGATE_FiveParams(FOnNarraOnlineReceived_PackageSendUpdate, TSharedPtr<IHttpRequest>, OnlineReturnCode, const FString&, const FString&, const FString&);
DECLARE_MULTICAST_DELEGATE_EightParams(FOnNarraOnlineReceived_PackageFetch, TSharedPtr<IHttpRequest>, OnlineReturnCode, const FString&, const FString&, const FString&, bool, int64, TSharedPtr<FJsonObject>);


UCLASS()
class UNREALNARRA_API UNarraOnline : public UObject
{
    GENERATED_BODY()

    ///#######################################################
    ///################################  General working stuff

    ///##### Methods
public:

    static UNarraOnline* GetInstance();

    static void DestroyInstance();

    UNarraOnline();
    UNarraOnline(const class FObjectInitializer& ObjectInitializer);
    void PostConstructor();

private:

    void Initialize();

    ///##### Variables and consts

private:

    static TUniquePtr<UNarraOnline> Instance;
    static bool bInitialized;


    ///#######################################################
    ///#########################################  Online stuff

    ///##### Methods
public:

    void InitializeOnline();
    void Login (FString Username, FString Password);
    bool IsLogged();
    FString GetLoggedUser();                            /// Return user when logged, if not return empty string
    void Logout();
    FRequestSend PackageSendNew (FString RawJson);
    FRequestSend PackageSendUpdate (FString RawJson, FString Uri);
    FRequestSend PackageFetch (FString Uri);


    // The actual HTTP call 
    void MyHttpCall();

    // Assign this function to call when the GET request processes sucessfully
    void OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);


    /// Method assigned when received message: Login
    void OnResponseReceived_Login (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    /// Method assigned when received message: Package Send New
    void OnResponseReceived_PackageSendNew (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    /// Method assigned when received message: Package Send Update
    void OnResponseReceived_PackageSendUpdate (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    /// Method assigned when received message: Get Package
    void OnResponseReceived_PackageFetch (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful);

    FOnNarraOnlineReceived_Login                OnNarraOnlineReceived_Login;
    FOnNarraOnlineReceived_PackageSendNew       OnNarraOnlineReceived_PackageSendNew;
    FOnNarraOnlineReceived_PackageSendUpdate    OnNarraOnlineReceived_PackageSendUpdate;
    FOnNarraOnlineReceived_PackageFetch         OnNarraOnlineReceived_PackageFetch;



private:

    ///##### Variables and consts
public:

private:

    FHttpModule *       Http;
    FString             Url;

    static bool         TokenLoaded;
    static FString      Token;
    static FString      User;


};
