#pragma once
#include "Widgets/SCompoundWidget.h"
#include "Framework/Commands/Commands.h"
#include "Editor/Common/NarraStyle.h"
#include "EditorStyleSet.h"
#include "Runtime/Online/NarraOnline.h"

class SScaleBox;
class SButton;
class SEditableTextBox;

struct FLoginData
{
    FString Login;
    FString Password;

    FString LoginToken;
    bool bisLoggedSuccessful;

    FString ErrorMsg;
    bool bShowError = false;

    FLoginData() {}
};

class FNLoginCommands : public TCommands<FNLoginCommands>
{
public:
    FNLoginCommands()
        : TCommands<FNLoginCommands>(
            TEXT("BTEditor.NarraLogin"),
            NSLOCTEXT("NarraLogin", "NarraLogin", "NarraLogin"),
            NAME_None,
            FEditorStyle::GetStyleSetName()
            )
    {
    }

    TSharedPtr<FUICommandInfo> OpenLoginTab;
 

    /** Initialize commands */
    virtual void RegisterCommands() override;
};

class SLoginTab : public SCompoundWidget
{
public:

    SLATE_BEGIN_ARGS(SLoginTab) {}
	SLATE_END_ARGS()

    void RefreshLoginTab();
    void Login();
    void Login(FString Login, FString Password);
    void Logout();
    void WaitForServerResponse(OnlineReturnCode Code, const FString & Msg);



    void Construct(const FArguments& Args);
	virtual ~SLoginTab();

	

private:

    TSharedPtr<SButton> LoginButton;
    TSharedPtr<SHorizontalBox> MainBox;
    TSharedPtr<SEditableTextBox> LoginTextBox ;
    TSharedPtr<STextBlock> LoginButtonText = nullptr;

    FLoginData LoginData;

   // FString LoginText = "Login";
    bool IsLoggingInNow = false;
	FDelegateHandle LoginHandle;

};