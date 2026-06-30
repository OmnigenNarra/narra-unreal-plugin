#include "NarraOnline.h"
#include "NarraPCH.h"
#include "Json/Public/Dom/JsonObject.h"
#include "Json/Public/Serialization/JsonReader.h"
#include "Json/Public/Serialization/JsonSerializer.h"




TUniquePtr<UNarraOnline> UNarraOnline::Instance;
bool UNarraOnline::bInitialized = false;

bool UNarraOnline::TokenLoaded = false;
FString UNarraOnline::Token = "";
FString UNarraOnline::User = "";


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///                                                            GENERAL
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
UNarraOnline * UNarraOnline::GetInstance()
{
    if (!bInitialized)
    {
        Instance = TUniquePtr<UNarraOnline>(NewObject<UNarraOnline>(GetTransientPackage()));
        Instance->Initialize();
        bInitialized = true;
    }

    return Instance.Get();
} /// END  GetInstance()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UNarraOnline::DestroyInstance()
{
    Instance->ConditionalBeginDestroy();
    bInitialized = false;
} /// END  DestroyInstance()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UNarraOnline::Initialize()
{
    /// Prevent GC from clearing this.
    AddToRoot();
} /// END  Initialize()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
UNarraOnline::UNarraOnline()
{
    PostConstructor();
} /// END  Constructor


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
UNarraOnline::UNarraOnline(const class FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    PostConstructor();
} /// END  Constructor


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UNarraOnline::PostConstructor()
{
    ///When the object is constructed, Get the HTTP module
    Http = &FHttpModule::Get();

    Url = FString("https://narra-webapp-test.herokuapp.com");
}


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Http call
void UNarraOnline::MyHttpCall()
{
    TSharedRef<IHttpRequest> Request = Http->CreateRequest();
    Request->OnProcessRequestComplete().BindUObject(this, &UNarraOnline::OnResponseReceived);
    //This is the url on which to process the request
    Request->SetURL ("https://narra-webapp-test.herokuapp.com/api/v1/token-auth");
    Request->SetVerb ("POST");
    Request->SetHeader (TEXT("User-Agent"), "X-UnrealEngine-Agent");
    Request->SetHeader ("Content-Type", TEXT("application/json;charset=UTF-8"));
    Request->SetHeader ("Authorization", TEXT("Basic TmFycmE6R08hTmFycmE="));
    FString ContentStr = "{\
    \"password\": \"narrapass\",\
    \"username\" : \"narraadmin\"\
    }";
    Request->SetContentAsString (ContentStr);
    Request->ProcessRequest();
}


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Assigned function on successfull http call
void UNarraOnline::OnResponseReceived(FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{

    //Create a pointer to hold the json serialized data
    TSharedPtr<FJsonObject> JsonObject;

    //Create a reader pointer to read the json data
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create(Response->GetContentAsString());

    //Deserialize the json data given Reader and the actual object to deserialize
    if (FJsonSerializer::Deserialize(Reader, JsonObject))
    {
        //Get the value of the json object by field name
        //int32 recievedInt = JsonObject->GetIntegerField("customInt");

        FString ReceiveToken = JsonObject->GetStringField("token");

        //Output it to the engine
        //GEngine->AddOnScreenDebugMessage(1, 2.0f, FColor::Green, FString::FromInt(recievedInt));

        GEngine->AddOnScreenDebugMessage(1, 2.0f, FColor::Green, ReceiveToken);
    }
}



/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///                                                           ONLINE
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UNarraOnline::InitializeOnline()
{
    TokenLoaded = false;
    Token = "";
    User = "";

    /// Get the HTTP module
    //Http = &FHttpModule::Get();

} /// END  InitializeOnline()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
FRequestSend UNarraOnline::PackageSendNew (FString RawJson)
{
    FRequestSend RS = { false, nullptr };

    if (!IsLogged())
        return RS;

    TSharedRef<IHttpRequest> Request = Http->CreateRequest();
    Request->OnProcessRequestComplete().BindUObject(this, &UNarraOnline::OnResponseReceived_PackageSendNew);
    ///This is the url on which to process the request
    Request->SetURL ("https://narra-webapp-test.herokuapp.com/api/v1/package");
    Request->SetVerb ("POST");
    Request->SetHeader (TEXT("User-Agent"), "X-UnrealEngine-Agent");
    Request->SetHeader ("Content-Type", TEXT("application/json;charset=UTF-8"));
    Request->SetHeader ("Authorization", FString::Printf(TEXT("Token %s"), *Token ));
    Request->SetContentAsString (RawJson);
    Request->ProcessRequest(); 

    RS.IsSent = true;
    RS.Request = Request;

    return RS;
} /// END  PackageSendNew()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Assigned function on successfull http call - PackageSendNew
void UNarraOnline::OnResponseReceived_PackageSendNew (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    OnlineReturnCode Code = OnlineReturnCode::Unknown;
    FString Msg;

    FString Id, Uri;

    /// Create a pointer to hold the json serialized data
    TSharedPtr<FJsonObject> JsonObject;

    /// Create a reader pointer to read the json data
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create (Response->GetContentAsString());

    /// Response code
    int32 RCode = Response->GetResponseCode();

    if (RCode >= 200 && RCode <= 399)
    {
        Code = OnlineReturnCode::Successful;
    };
    if (RCode >= 400 && RCode <= 499)
    {
        Code = OnlineReturnCode::Wrong;
    };
    if (RCode >= 500 && RCode <= 599)
    {
        Code = OnlineReturnCode::ServerError;
    };

    /// Response content
    Msg = Response->GetContentAsString();

    ///Deserialize the json data given Reader and the actual object to deserialize
    if (FJsonSerializer::Deserialize (Reader, JsonObject))
    {
        Id = JsonObject->GetStringField("id");
        Uri = JsonObject->GetStringField("uri");
    };


    OnNarraOnlineReceived_PackageSendNew.Broadcast (Request, Code, Msg, Id, Uri);
} /// END  OnResponseReceived_PackageSendNew()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
FRequestSend UNarraOnline::PackageSendUpdate (FString RawJson, FString Uri)
{
    FRequestSend RS = { false, nullptr };

    if (!IsLogged())
        return RS;

    TSharedRef<IHttpRequest> Request = Http->CreateRequest();
    Request->OnProcessRequestComplete().BindUObject(this, &UNarraOnline::OnResponseReceived_PackageSendUpdate);
    ///This is the url on which to process the request
    Request->SetURL (Url+Uri);
    Request->SetVerb ("PUT");
    Request->SetHeader (TEXT("User-Agent"), "X-UnrealEngine-Agent");
    Request->SetHeader ("Content-Type", TEXT("application/json;charset=UTF-8"));
    Request->SetHeader ("Authorization", FString::Printf(TEXT("Token %s"), *Token));
    Request->SetContentAsString (RawJson);
    Request->ProcessRequest();

    RS.IsSent = true;
    RS.Request = Request;

    return RS;
} /// END  PackageSendUpdate()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Assigned function on successfull http call - PackageSendUpdate
void UNarraOnline::OnResponseReceived_PackageSendUpdate (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    OnlineReturnCode Code = OnlineReturnCode::Unknown;
    FString Msg;

    FString Id, Uri;

    /// Create a pointer to hold the json serialized data
    TSharedPtr<FJsonObject> JsonObject;

    /// Create a reader pointer to read the json data
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create (Response->GetContentAsString());

    /// Response code
    int32 RCode = Response->GetResponseCode();

    if (RCode >= 200 && RCode <= 399)
    {
        Code = OnlineReturnCode::Successful;
    };
    if (RCode >= 400 && RCode <= 499)
    {
        Code = OnlineReturnCode::Wrong;
    };
    if (RCode >= 500 && RCode <= 599)
    {
        Code = OnlineReturnCode::ServerError;
    };

    /// Response content
    Msg = Response->GetContentAsString();

    ///Deserialize the json data given Reader and the actual object to deserialize
    if (FJsonSerializer::Deserialize (Reader, JsonObject))
    {
        Id = JsonObject->GetStringField("id");
        Uri = JsonObject->GetStringField("uri");
    };


    OnNarraOnlineReceived_PackageSendUpdate.Broadcast (Request, Code, Msg, Id, Uri);
} /// END  OnResponseReceived_PackageSendUpdate()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
FRequestSend UNarraOnline::PackageFetch (FString Uri)
{
    FRequestSend RS = { false, nullptr };

    if (!IsLogged())
        return RS;

    TSharedRef<IHttpRequest> Request = Http->CreateRequest();
    Request->OnProcessRequestComplete().BindUObject(this, &UNarraOnline::OnResponseReceived_PackageFetch);
    Request->SetURL (Url+Uri);
    Request->SetVerb ("GET");
    Request->SetHeader (TEXT("User-Agent"), "X-UnrealEngine-Agent");
    Request->SetHeader ("Authorization", FString::Printf(TEXT("Token %s"), *Token));
    //Request->SetHeader ("Content-Type", TEXT("application/json;charset=UTF-8"));
    //Request->SetContentAsString (RawJson);
    Request->ProcessRequest();

    RS.IsSent = true;
    RS.Request = Request;

    return RS;
} /// END  PackageFetch()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Assigned function on successfull http call - PackageFetch
void UNarraOnline::OnResponseReceived_PackageFetch (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    OnlineReturnCode Code = OnlineReturnCode::Unknown;
    FString Msg;

    FString Id, Uri;
    //FDateTime MTime;
    int64 MTime = 0;
    bool IsMTimeGood = false;

    /// Create a pointer to hold the json serialized data
    TSharedPtr<FJsonObject> JsonObject;

    /// Create a reader pointer to read the json data
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create (Response->GetContentAsString());

    /// Response code
    int32 RCode = Response->GetResponseCode();

    if (RCode >= 200 && RCode <= 399)
    {
        Code = OnlineReturnCode::Successful;
    };
    if (RCode >= 400 && RCode <= 499)
    {
        Code = OnlineReturnCode::Wrong;
    };
    if (RCode >= 500 && RCode <= 599)
    {
        Code = OnlineReturnCode::ServerError;
    };

    /// Response content
    Msg = Response->GetContentAsString();

    ///Deserialize the json data given Reader and the actual object to deserialize
    if (FJsonSerializer::Deserialize (Reader, JsonObject))
    {
        FString ModTime = JsonObject->GetStringField("ModTime");
/*
        IsMTimeGood = FDateTime::Parse (*ModTime, MTime);               /// ParseIso8601
        bool IsMTimeGoodb = FDateTime::ParseIso8601 (*ModTime, MTime);               /// ParseIso8601
        FString ModTime2 = FDateTime::UtcNow().ToString();
        bool IsMTimeGood2 = FDateTime::Parse (*ModTime2, MTime);        /// ParseIso8601
        bool IsMTimeGood2b = FDateTime::ParseIso8601 (*ModTime2, MTime);        /// ParseIso8601
        FString ModTime3 = FDateTime::UtcNow().ToIso8601();
        bool IsMTimeGood3 = FDateTime::Parse (*ModTime3, MTime);        /// ParseIso8601
        bool IsMTimeGood3b = FDateTime::ParseIso8601 (*ModTime3, MTime);        /// ParseIso8601
        FString ModTime4 = FDateTime::Now().ToString();
        bool IsMTimeGood4 = FDateTime::Parse (*ModTime4, MTime);        /// ParseIso8601
        bool IsMTimeGood4b = FDateTime::ParseIso8601 (*ModTime4, MTime);        /// ParseIso8601
        FString ModTime5 = FDateTime::Now().ToIso8601();
        bool IsMTimeGood5 = FDateTime::Parse (*ModTime5, MTime);        /// ParseIso8601
        bool IsMTimeGood5b = FDateTime::ParseIso8601 (*ModTime5, MTime);        /// ParseIso8601

        FString ModTime01 = FDateTime::Now().ToHttpDate();
        bool IsMTimeGood01 = FDateTime::Parse(*ModTime01, MTime);
        bool IsMTimeGood01b = FDateTime::ParseHttpDate(*ModTime01, MTime);
        bool IsMTimeGood01c = FDateTime::ParseHttpDate(*ModTime, MTime);
        
        int64 ModTimeT1 = FDateTime::Now().ToUnixTimestamp();
        int64 ModTimeT2 = FDateTime::UtcNow().ToUnixTimestamp();
        FDateTime DT1 = FDateTime::FromUnixTimestamp(ModTimeT1);
        FDateTime DT2 = FDateTime::FromUnixTimestamp(ModTimeT2);
        FString Str1 = DT1.ToString();
        FString Str1b = DT1.ToIso8601();
        FString Str2 = DT2.ToString();
        FString Str2b = DT2.ToIso8601();
*/

        MTime = JsonObject->GetIntegerField("ModTime");
        //MTime = FCString::Atoi64 (*ModTime); // FDateTime::FromUnixTimestamp(ModTime);
        if (MTime != 0) IsMTimeGood = true;

        Id = JsonObject->GetStringField("id");
        Uri = JsonObject->GetStringField("uri");
    };


    OnNarraOnlineReceived_PackageFetch.Broadcast (Request, Code, Msg, Id, Uri, IsMTimeGood, MTime, JsonObject);


} /// END  OnResponseReceived_PackageFetch()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// user: narraadmin
/// pass: narrapass
void UNarraOnline::Login (FString Username, FString Password)
{
    InitializeOnline();

    TSharedRef<IHttpRequest> Request = Http->CreateRequest();
    Request->OnProcessRequestComplete().BindUObject(this, &UNarraOnline::OnResponseReceived_Login);
    //This is the url on which to process the request
    Request->SetURL ("https://narra-webapp-test.herokuapp.com/api/v1/token-auth");
    Request->SetVerb ("POST");
    Request->SetHeader (TEXT("User-Agent"), "X-UnrealEngine-Agent");
    Request->SetHeader ("Content-Type", TEXT("application/json;charset=UTF-8"));
    Request->SetHeader ("Authorization", TEXT("Basic TmFycmE6R08hTmFycmE="));
    FString ContentStr = FString::Printf (TEXT("{\
    \"passwd\": \"%s\",\
    \"email\" : \"%s\"\
    }"), *Password, *Username);
    Request->SetContentAsString (ContentStr);
    Request->ProcessRequest();

    User = Username;    /// TODO: make security issue here
} /// END  Login()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool UNarraOnline::IsLogged ()
{
    return TokenLoaded;
} /// END  IsLogged()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
FString UNarraOnline::GetLoggedUser ()
{
    if (IsLogged())
    {
        return User;
    }
    else
    {
        return FString("");
    };
} /// END  GetLoggedUser()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Assigned function on successfull http call - Login
void UNarraOnline::OnResponseReceived_Login (FHttpRequestPtr Request, FHttpResponsePtr Response, bool bWasSuccessful)
{
    OnlineReturnCode Code = OnlineReturnCode::Unknown;
    FString Msg;

    /// Create a pointer to hold the json serialized data
    TSharedPtr<FJsonObject> JsonObject;

    /// Create a reader pointer to read the json data
    TSharedRef<TJsonReader<>> Reader = TJsonReaderFactory<>::Create (Response->GetContentAsString());

    /// Response code
    int32 RCode = Response->GetResponseCode();

    if (RCode >= 200 && RCode <= 399)
    {
        Code = OnlineReturnCode::Successful;
    };
    if (RCode >= 400 && RCode <= 499)
    {
        Code = OnlineReturnCode::Wrong;
    };
    if (RCode >= 500 && RCode <= 599)
    {
        Code = OnlineReturnCode::ServerError;
    };

    /// Response content
    Msg = Response->GetContentAsString();

    if (Code == OnlineReturnCode::Successful)
    {
        ///Deserialize the json data given Reader and the actual object to deserialize
        if (FJsonSerializer::Deserialize (Reader, JsonObject))
        {
            Token = JsonObject->GetStringField("token");
            //User = "???";       /// TODO: save somehow user logged in
            TokenLoaded = true;
        };
    };


    OnNarraOnlineReceived_Login.Broadcast (Code, Msg);
} /// END  OnResponseReceived_Login()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void UNarraOnline::Logout()
{
    InitializeOnline();
} /// END  Logout()




