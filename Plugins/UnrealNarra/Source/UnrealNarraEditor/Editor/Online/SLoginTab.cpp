#include "SLoginTab.h"
#include "Runtime/Slate/Public/Framework/MultiBox/MultiBoxBuilder.h"
#include "Runtime/Slate/Public/Widgets/Layout/SScaleBox.h"
#include "Runtime/SlateCore/Public/Types/SlateStructs.h"
#include "Runtime/Slate/Public/Widgets/Layout/SBox.h"
#include "Widgets/Input/SHyperlink.h"


void SLoginTab::RefreshLoginTab()
{
/*
    if (!LoginButtonText)
    {
        LoginButtonText = SNew(STextBlock);
    }*/

    LoginTextBox = SNew(SEditableTextBox)
    .IsReadOnly(LoginData.bisLoggedSuccessful)
        .OnTextChanged_Lambda([this](const FText& NewValue)
    {
        LoginData.Login = NewValue.ToString();
    });

    LoginButton = SNew(SButton)
    .IsEnabled(!IsLoggingInNow)
    .OnClicked_Lambda([this]
    {
        if (LoginData.bisLoggedSuccessful)
        {
            Logout(); 
        }
        else
        {
            Login();
        }
        return FReply::Handled();
    })
        [
            LoginButtonText.ToSharedRef()
        ];


   MainBox = SNew(SHorizontalBox)
       +SHorizontalBox::Slot()
       .HAlign(HAlign_Fill)
       .MaxWidth(300.0f)
       .Padding(10, 20, 20, 10)
       [
           SNew(SVerticalBox)
           + SVerticalBox::Slot()
            .AutoHeight()
             .Padding(0, 20, 0, 5)
            .HAlign(HAlign_Fill)
              [
                  SNew(SVerticalBox)
                  + SVerticalBox::Slot()
                 .AutoHeight()
                 .Padding(20, 0, 20, 5)
                 .HAlign(HAlign_Fill)
                 [
                     SNew(STextBlock)
                    .Text(FText::FromString("Login"))
                 ]
                 + SVerticalBox::Slot()
                 .AutoHeight()
                 .Padding(20, 0, 20, 5)
                 .HAlign(HAlign_Fill)
                 [
                    LoginTextBox.ToSharedRef()
                 ]
                + SVerticalBox::Slot()
                  .AutoHeight()
                  .Padding(20,10, 20, 5)
                  .HAlign(HAlign_Fill)
                  [
                     SNew(STextBlock)
                     .Text(FText::FromString("Password"))
                 ]
                + SVerticalBox::Slot()
                 .AutoHeight()
                 .Padding(20, 0, 20, 0)
                 .HAlign(HAlign_Fill)
                 [
                    SNew(SEditableTextBox)
                    .IsReadOnly(LoginData.bisLoggedSuccessful)
                    .IsPassword(true)
                    .OnTextChanged_Lambda([this](const FText& NewValue)
                    {
                       LoginData.Password = NewValue.ToString();
                    })
                 ]
                + SVerticalBox::Slot()
                    .AutoHeight()
                    .Padding(20, 2, 20, 5)
                    .HAlign(HAlign_Left)
                    [

                        SNew(SHyperlink)
                        .Text(FText::FromString("Forgot password?"))
                        .OnNavigate_Lambda([=]() { FPlatformProcess::LaunchURL(*FString("www.google.pl"), nullptr, nullptr); })
                    ]
                + SVerticalBox::Slot()
                 .AutoHeight()
                 .Padding(20, 2,20, 5)
                 .HAlign(HAlign_Left)
                  [
                    SNew(STextBlock)
                    .Text(FText::FromString(LoginData.ErrorMsg))
                    .ColorAndOpacity(FSlateColor(FLinearColor::Red))
                    .Visibility(LoginData.bShowError ? EVisibility::Visible : EVisibility::Hidden)
                 ]

                + SVerticalBox::Slot()
                 .AutoHeight()
                 .Padding(90, 5, 90, 5)
                 .HAlign(HAlign_Fill)
                 [
                     LoginButton.ToSharedRef()
                 ]
            ]
       ];

     ChildSlot
       [
           MainBox.ToSharedRef()
       ];
}

/// TODO implementacja backendowego systemu Wojciecha
void SLoginTab::Login()
{
    if (LoginData.Login == "" || LoginData.Password == "")
    {
        LoginButtonText->SetText(FText::FromString("Login"));

        LoginData.bShowError = true;
        LoginData.ErrorMsg = "Empty login or password";
        IsLoggingInNow = false;
        RefreshLoginTab();
    }
    else
    {
        auto NarraOnline = UNarraOnline::GetInstance();

		NarraOnline->OnNarraOnlineReceived_Login.Remove(LoginHandle);
		LoginHandle = NarraOnline->OnNarraOnlineReceived_Login.AddRaw(this, &SLoginTab::WaitForServerResponse);
        NarraOnline->Login(LoginData.Login, LoginData.Password);

        IsLoggingInNow = true;
        LoginButtonText->SetText(FText::FromString("Logging in..."));
        RefreshLoginTab();
        LoginTextBox->SetText(FText::FromString(LoginData.Login));
    }
}

void SLoginTab::Login(FString Login, FString Password)
{

    auto NarraOnline = UNarraOnline::GetInstance();

	NarraOnline->OnNarraOnlineReceived_Login.Remove(LoginHandle);
	LoginHandle = NarraOnline->OnNarraOnlineReceived_Login.AddRaw(this, &SLoginTab::WaitForServerResponse);
    NarraOnline->Login(Login, Password);

    IsLoggingInNow = true;
    RefreshLoginTab();
}

/// TODO implementacja backendowego systemu Wojciecha
void SLoginTab::Logout()
{
    auto NarraOnline = UNarraOnline::GetInstance();
    NarraOnline->Logout();

    LoginData.Login = "";
    LoginData.Password = "";
    LoginData.ErrorMsg = "";
    LoginData.LoginToken = "";
    LoginData.bShowError = false;
    LoginData.bisLoggedSuccessful = false;
    LoginButtonText->SetText(FText::FromString("Login"));
    RefreshLoginTab();
}

void SLoginTab::WaitForServerResponse(OnlineReturnCode Code, const FString & Msg)
{
    if (Code == OnlineReturnCode::Successful)
    {
        IsLoggingInNow = false;
        LoginData.bisLoggedSuccessful = true;
        LoginButtonText->SetText(FText::FromString("Logout"));
        LoginData.bShowError = false;
        RefreshLoginTab();
    }
    else ///ERROR
    {
        //LoginData.ErrorMsg = Msg;
        LoginData.bShowError = true;

        if (Code == OnlineReturnCode::ServerError)
        {
            LoginData.ErrorMsg = "Login Failed. Try Again Leter";
            LoginData.bisLoggedSuccessful = false;
            LoginButtonText->SetText(FText::FromString("Login"));
        }
        else if (Code == OnlineReturnCode::Wrong)
        {
            LoginData.ErrorMsg = "Wrong login or password";
            LoginData.bisLoggedSuccessful = false;
            LoginButtonText->SetText(FText::FromString("Login"));
        }
        else if (Code == OnlineReturnCode::Unknown)
        {
            LoginData.ErrorMsg = "Unknown Error";
            LoginData.bisLoggedSuccessful = false;
            LoginButtonText->SetText(FText::FromString("Login"));
        }


        IsLoggingInNow = false;
        RefreshLoginTab();
    }

}

void SLoginTab::Construct(const FArguments& Args)
{
    auto NarraOnline = UNarraOnline::GetInstance();
    if (NarraOnline)
    {
        LoginData.bisLoggedSuccessful = NarraOnline->IsLogged();
        //LoginTextBox->SetText(NarraOnline->GetLogin); // TODO get login from narra online
    }
   
    if (!LoginButtonText)
    {
        LoginButtonText = SNew(STextBlock);
    }
    
    LoginData.bShowError = false;
    LoginData.ErrorMsg = "Error: This is error :o";
    
    if (LoginData.bisLoggedSuccessful)
    {
        LoginButtonText->SetText(FText::FromString("Logout"));
    }
    else
    {
        LoginButtonText->SetText(FText::FromString("Login"));
    }

    RefreshLoginTab();

     ChildSlot
        [
            MainBox.ToSharedRef()
        ];
     RefreshLoginTab();
}

SLoginTab::~SLoginTab()
{
	auto NarraOnline = UNarraOnline::GetInstance();
	NarraOnline->OnNarraOnlineReceived_Login.Remove(LoginHandle);
}

