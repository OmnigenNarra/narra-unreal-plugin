#include "NarraStyle.h"
#include "NarraEditorPCH.h"
#include "Styling/SlateStyle.h"
#include "Interfaces/IPluginManager.h"
#include "Styling/SlateStyleRegistry.h"
#include "Engine/Font.h"
#include "Styling/SlateTypes.h"
#include "Styling/CoreStyle.h"
#include "EditorStyle/Private/SlateEditorStyle.h"
#include "Editor/Story/StoryEditor.h"

#define IMAGE_BRUSH( RelativePath, ... ) FSlateImageBrush( RootToContentDir( RelativePath, TEXT(".png") ), __VA_ARGS__ )
#define BOX_BRUSH( RelativePath, ... ) FSlateBoxBrush( RootToContentDir( RelativePath, TEXT(".png") ), __VA_ARGS__ )
#define BORDER_BRUSH( RelativePath, ... ) FSlateBorderBrush( RootToContentDir( RelativePath, TEXT(".png") ), __VA_ARGS__ )
#define DEFAULT_FONT(...) FCoreStyle::GetDefaultFontStyle(__VA_ARGS__)

#define TTF_FONT( RelativePath, ... ) FSlateFontInfo( RootToContentDir( RelativePath, TEXT( ".ttf" ) ), __VA_ARGS__ )

TSharedPtr< FNarraStyle::FStyle > FNarraStyle::StyleInstance;

const FSlateBrush* FNarraStyle::FStyle::CreateBackgroundBrush(const FLinearColor& Color)
{
    return new BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), Color);
}

const FSlateBrush* FNarraStyle::FStyle::CreateColoredImageBrush(const FString& Path, const FVector2D& Size, const FLinearColor& Color)
{
    return new IMAGE_BRUSH(*Path, Size, Color);
}

FNarraStyle::FStyle::FStyle()
	: FSlateStyleSet("NarraStyle")
{
}

const FVector2D Icon20x20(20.0f, 20.0f);
const FVector2D Icon32x32(32.0f, 32.0f);
const FVector2D Icon40x40(40.0f, 40.0f);
const FVector2D Icon128x128(128.0f, 128.0f);

void FNarraStyle::FStyle::Initialize()
{
#if WITH_EDITORONLY_DATA
	TSharedPtr<IPlugin> CurrentPlugin = IPluginManager::Get().FindPlugin(*NARRA_PLUGIN_NAME);
	check(CurrentPlugin.IsValid());

	StyleInstance->SetContentRoot(CurrentPlugin->GetContentDir());
	StyleInstance->SetCoreContentRoot(FPaths::ProjectPluginsDir() / *NARRA_PLUGIN_NAME);

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Asset thumbnails
	StyleInstance->Set("ClassThumbnail.NStory", new IMAGE_BRUSH("Editor/Thumbnails/StoryThumbnail", { 96.0f, 96.0f }));
	StyleInstance->Set("ClassThumbnail.NFact", new IMAGE_BRUSH("Editor/Thumbnails/FactThumbnail", { 96.0f, 96.0f }));
	StyleInstance->Set("ClassThumbnail.NLocation", new IMAGE_BRUSH("Editor/Thumbnails/LocationThumbnail", { 96.0f, 96.0f }));
	StyleInstance->Set("ClassThumbnail.NObject", new IMAGE_BRUSH("Editor/Thumbnails/ObjectThumbnail", { 96.0f, 96.0f }));
	StyleInstance->Set("ClassThumbnail.NCharacter", new IMAGE_BRUSH("Editor/Thumbnails/CharacterThumbnail", { 96.0f, 96.0f }));
	StyleInstance->Set("ClassThumbnail.NObjective", new IMAGE_BRUSH("Editor/Thumbnails/ObjectiveThumbnail", { 96.0f, 96.0f }));

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Exec Pins
	StyleInstance->Set("Pin.Exec", new IMAGE_BRUSH("Editor/Icons/Pin_BgMain", { SH_Pin, SV_Pin }));
    StyleInstance->Set("Pin.ExecActive", new IMAGE_BRUSH("Editor/Icons/Pin_Active_BgMain", { SH_Pin, SV_Pin }));
	StyleInstance->Set("Pin.Exec.H", new IMAGE_BRUSH("Editor/Icons/Pin_BgMain_H", { SH_Pin, SV_Pin }, FLinearColor::Gray));

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Add pins
	StyleInstance->Set("Pin.Add", new IMAGE_BRUSH("Editor/Icons/AddPin_BgMain", { SH_Pin, SV_Pin }));
	StyleInstance->Set("Pin.AddAlt", new IMAGE_BRUSH("Editor/Icons/AddPin_BgAlt", { SH_Pin, SV_Pin }));
	// Hover
	StyleInstance->Set("Pin.Add.H", new IMAGE_BRUSH("Editor/Icons/AddPin_BgMain_H", { SH_Pin, SV_Pin }));
	StyleInstance->Set("Pin.AddAlt.H", new IMAGE_BRUSH("Editor/Icons/AddPin_BgAlt_H", { SH_Pin, SV_Pin }));
    // Reroute
    StyleInstance->Set("Pin.Reroute", new IMAGE_BRUSH("Editor/Icons/Reroute_Pin", { 50.0f, 50.0f }));

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Common
	StyleInstance->Set("Story.BgMain", new IMAGE_BRUSH("Editor/Story/BgMain", { 16.0f, 16.0f }));
	StyleInstance->Set("Story.BgAlt", new IMAGE_BRUSH("Editor/Story/BgAlt", { 16.0f, 16.0f }));
	StyleInstance->Set("Story.NodeBg", new FSlateColorBrush(FLinearColor(FColor::FromHex("20222e"))));
	StyleInstance->Set("Story.NodeBgAdvanced", new FSlateColorBrush(FLinearColor(FColor::FromHex("242836"))));
	StyleInstance->Set("Story.NodeAdvancedRecordBg", new FSlateColorBrush(FLinearColor(FColor::FromHex("282d3d"))));
	StyleInstance->Set("Story.NodeAdvancedRecordBg.H", new FSlateColorBrush(FLinearColor(FColor::FromHex("2e3347"))));
	StyleInstance->Set("Story.NodeAdvancedRecordValueBg", new FSlateColorBrush(FLinearColor(FColor::FromHex("222532"))));
	StyleInstance->Set("Story.NodeTriggerTagBg", new FSlateColorBrush(FLinearColor(FColor::FromHex("626a8f"))));
	StyleInstance->Set("Story.NodeShadow", new IMAGE_BRUSH("Editor/Story/NodeShadow", { 30.0f, 30.0f }));
	StyleInstance->Set("Story.NodeExpand", new IMAGE_BRUSH("Editor/Icons/ArrowDown256", { 16.0f, 16.0f }));

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Story Node-specific
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	StyleInstance->Set("Story.StartNode", new BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), C_StoryStart));
	StyleInstance->Set("Story.SuccessNode", new BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), C_StorySuccess));
	StyleInstance->Set("Story.FailureNode", new BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), C_StoryFailure));

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Story Node-Icons
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    StyleInstance->Set("NodeIcon.Action", new IMAGE_BRUSH("Editor/Icons/Node/Action", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Condition", new IMAGE_BRUSH("Editor/Icons/Node/Condition", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Custom", new IMAGE_BRUSH("Editor/Icons/Node/Custom", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Delay", new IMAGE_BRUSH("Editor/Icons/Node/Delay", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.DialogueLine", new IMAGE_BRUSH("Editor/Icons/Node/DialogueLine", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.End", new IMAGE_BRUSH("Editor/Icons/Node/End", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Event", new IMAGE_BRUSH("Editor/Icons/Node/Event", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Fact", new IMAGE_BRUSH("Editor/Icons/Node/Fact", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Objective", new IMAGE_BRUSH("Editor/Icons/Node/Objective", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Choice", new IMAGE_BRUSH("Editor/Icons/Node/Choice", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Sound", new IMAGE_BRUSH("Editor/Icons/Node/Sound", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Start", new IMAGE_BRUSH("Editor/Icons/Node/Start", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Story", new IMAGE_BRUSH("Editor/Icons/Node/Story", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.ChoiceTimeout", new IMAGE_BRUSH("Editor/Icons/Node/ChoiceTimeout", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Trigger", new IMAGE_BRUSH("Editor/Icons/Node/Trigger", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Asset", new IMAGE_BRUSH("Editor/Icons/Node/Asset", { 16.0f, 16.0f }));
    StyleInstance->Set("NodeIcon.Entity", new IMAGE_BRUSH("Editor/Icons/Node/Entity", { 16.0f, 16.0f }));
    
    StyleInstance->Set("Icon.Filter", new IMAGE_BRUSH("Editor/Icons/Node/Filter", { 10.0f, 10.0f }));

	StyleInstance->Set("NodeIcon.Story24x", new IMAGE_BRUSH("Editor/Icons/Node/Story", { 24.0f, 24.0f }));

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Debugger borders
	StyleInstance->Set("Story.ActiveNode", new BOX_BRUSH("Editor/BoxBrushBaseRed", FVector2D(1.0f, 1.0f), FMargin(1), FLinearColor::Red));
	StyleInstance->Set("Story.CompletedNode", new BOX_BRUSH("Editor/BoxBrushBaseGreen", FVector2D(1.0f, 1.0f), FMargin(1), FLinearColor::Green));
	//StyleInstance->Set("Story.CompleteNode", new IMAGE_BRUSH("/Graph/GraphPanel_SolidBackground", FVector2D(16, 16), FLinearColor::Green, ESlateBrushTileType::Both));

	// Fonts
	for (int32 i = 8; i <= 24; i += 2)
	{
		StyleInstance->Set(*("LLI" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Lato-LightItalic", i));
		StyleInstance->Set(*("LL" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Lato-Light", i));
		StyleInstance->Set(*("LR" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Lato-Regular", i));
		StyleInstance->Set(*("LI" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Lato-Italic", i));
		StyleInstance->Set(*("LB" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Lato-Bold", i));
		StyleInstance->Set(*("LBB" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Lato-Black", i));

		StyleInstance->Set(*("MSL" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Montserrat-Light", i));
		StyleInstance->Set(*("MSR" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Montserrat-Regular", i));
		StyleInstance->Set(*("MSSB" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Montserrat-SemiBold", i));
		StyleInstance->Set(*("MSB" + FString::FromInt(i)), TTF_FONT("Editor/Fonts/Montserrat-Bold", i));
	}

    StyleInstance->Set("NodeIcon.Asset", new IMAGE_BRUSH("Editor/Icons/Node/Asset", { 16.0f, 16.0f }));
    //StyleInstance->Set("NodeIcon.Entity", new IMAGE_BRUSH("Content/Editor/Icons/Node/Entity", { 16.0f, 16.0f }));

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    // Story Node-Icons
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    FNStoryEditor::InitClasses();
    for (int32 i = 16; i <= 256; i*=2)
    {
        for (auto&& BlockClass : FNStoryEditor::BlockClasses)
        {
            FString Name = BlockClass->GetDefaultObject<UNStoryBlock>()->GetCleanClassName() + FString::FromInt(i);
            StyleInstance->Set(*("NodeIcon."+Name), new IMAGE_BRUSH("Editor/Icons/Node/"+Name, { (float)i, (float)i }));
        }

        StyleInstance->Set(*("NodeIcon.Custom" + FString::FromInt(i)), new IMAGE_BRUSH("Editor/Icons/Node/Custom" + FString::FromInt(i), { 16.0f, 16.0f }));
    }

	// ComboBox
	FButtonStyle ButtonStyle = FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("Button");
	ButtonStyle.Normal = BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), FLinearColor::Transparent);
	ButtonStyle.Hovered = BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), FLinearColor(1, 1, 1, 0.1f));
	ButtonStyle.NormalPadding = FMargin(2, 2, 2, 2);
	ButtonStyle.PressedPadding = FMargin(2, 3, 2, 1);

    // StickyNote scrollbar
    FScrollBarStyle ScrollBarStyle = FCoreStyle::Get().GetWidgetStyle<FScrollBarStyle>("ScrollBar");
    ScrollBarStyle.NormalThumbImage = BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), FLinearColor(FColor(117, 34, 1)));
    ScrollBarStyle.HoveredThumbImage = BOX_BRUSH("Editor/BoxBrushBase", FVector2D(1.0f, 1.0f), FMargin(1), FLinearColor(FColor(202, 59, 2)));
    ScrollBarStyle.DraggedThumbImage = ScrollBarStyle.HoveredThumbImage;

    FEditableTextBoxStyle StickyNoteStyle = FCoreStyle::Get().GetWidgetStyle<FEditableTextBoxStyle>("NormalEditableTextBox");
    StickyNoteStyle.ScrollBarStyle = ScrollBarStyle;
    Set("StickyNote", StickyNoteStyle);

	FComboButtonStyle ComboButtonStyle = FSlateEditorStyle::Get().GetWidgetStyle<FComboButtonStyle>("ComboButton");
	ComboButtonStyle.ButtonStyle = ButtonStyle;
	ComboButtonStyle.DownArrowImage = IMAGE_BRUSH("Editor/Icons/ArrowComboBox", { 10.0f, 10.0f });

	FComboBoxStyle NarraComboBoxStyle = FCoreStyle::Get().GetWidgetStyle< FComboBoxStyle >("ComboBox");
	NarraComboBoxStyle.ComboButtonStyle = ComboButtonStyle;

	Set("ComboBox", NarraComboBoxStyle);
	
	// Colors
	Set("Color.ComboBoxArrow", FSlateColor(FLinearColor::White));

	//Toolbar
	StyleInstance->Set("NarraEditor.StoryValidate", new IMAGE_BRUSH("Editor/Icons/ButtonValidate40x", Icon40x40));
    StyleInstance->Set("NarraEditor.StoryExport", new IMAGE_BRUSH("Editor/Icons/ButtonExport40x", Icon40x40));
	StyleInstance->Set("NarraEditor.NarraLogIn", new IMAGE_BRUSH("Editor/Icons/narraicon128x", Icon40x40));
	
	//Editor Strings
	FTextBlockStyle NormalText = FTextBlockStyle()
		.SetFont(DEFAULT_FONT("Regular", FCoreStyle::RegularTextSize))
		.SetColorAndOpacity(FSlateColor::UseForeground())
		.SetShadowOffset(FVector2D::ZeroVector)
		.SetShadowColorAndOpacity(FLinearColor::Black)
		.SetHighlightColor(FLinearColor(0.02f, 0.3f, 0.0f))
		.SetHighlightShape(BOX_BRUSH("Common/TextBlockHighlightShape", FMargin(3.f / 8.f)));

	Set("NarraEditor.LockedText", FTextBlockStyle(NormalText)
		.SetFont(DEFAULT_FONT("BoldCondensed", 48))
		.SetColorAndOpacity(FLinearColor(1.0, 0.0f, 0.0f, 0.8f))
		.SetShadowOffset(FVector2D::ZeroVector)
	);

	StyleInstance->Set("NarraEditor.Locked", new BOX_BRUSH("Editor/Story/Graph_Locked", FMargin(18.0f / 64.0f)));
	StyleInstance->Set("NarraEditor.Locked24x", new IMAGE_BRUSH("Editor/Icons/Locked", { 24.0f, 24.0f }));
	StyleInstance->Set("NarraEditor.Unlocked24x", new IMAGE_BRUSH("Editor/Icons/Unlocked", { 24.0f, 24.0f }));
	StyleInstance->Set("NarraEditor.LockedOpen24x", new IMAGE_BRUSH("Editor/Icons/lockedOpen", { 24.0f, 24.0f }));
	
	// tabs icons
	StyleInstance->Set("NarraEditor.NodeOutliner", new IMAGE_BRUSH("Editor/Icons/nodeOutliner", { 16.0f, 16.0f }));
	StyleInstance->Set("NarraEditor.Component", new IMAGE_BRUSH("Editor/Icons/component", { 16.0f, 16.0f }));
	StyleInstance->Set("NarraEditor.NarraSettings", new IMAGE_BRUSH("Editor/Icons/settings", { 16.0f, 16.0f }));
	StyleInstance->Set("NarraEditor.NarraInputSettings", new IMAGE_BRUSH("Editor/Icons/settings", { 16.0f, 16.0f }));
	StyleInstance->Set("NarraEditor.NarraDocumentation", new IMAGE_BRUSH("Editor/Icons/documentation", { 16.0f, 16.0f }));

	// REGISTER DO NOT REMOVE N00B!
	FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance.Get());
#endif
}

float FNarraStyle::FStyle::SH_Pin = 28.0f;
float FNarraStyle::FStyle::SV_Pin = 28.0f;

float FNarraStyle::FStyle::SH_MinBaseNode = 30.0f;
float FNarraStyle::FStyle::SV_MinBaseNode = 150.0f;

float FNarraStyle::FStyle::S_PinTranslationLeft = -10.0f;
float FNarraStyle::FStyle::S_PinTranslationRight = 4.0f;

float FNarraStyle::FStyle::PV_HeaderTopToTypeName = 15.0f;
float FNarraStyle::FStyle::PV_TypeNameToNodeName = 15.0f;
float FNarraStyle::FStyle::PV_Node_NameToHeaderBottom = 20.0f;
float FNarraStyle::FStyle::PV_AdvancedContent = 20.0f;

float FNarraStyle::FStyle::PH_HeaderRight = 30.0f;
float FNarraStyle::FStyle::PH_HeaderLeft = 30.0f;

float FNarraStyle::FStyle::PH_NodeLeft = PH_HeaderRight - SH_Pin;
float FNarraStyle::FStyle::PH_NodeRight = PH_HeaderLeft - SH_Pin;

float FNarraStyle::FStyle::PH_LabelValueSpacing = 10.0f;

float FNarraStyle::FStyle::P_AdvancedRecordValueBorder = 1.0f;

float FNarraStyle::FStyle::S_DialoguePinTranslationTop = -16.0f;
float FNarraStyle::FStyle::S_DialoguePinTranslationBottom = 20.0f;

float FNarraStyle::FStyle::SV_AdvancedRecord = 50.0f;
float FNarraStyle::FStyle::SV_ComboItem = 30.0f;

float FNarraStyle::FStyle::SH_AdvancedRecordLabel = 160.0f;
float FNarraStyle::FStyle::SH_AdvancedRecordValue = 230.0f;

FName FNarraStyle::FStyle::F_NodeType = "MSR10";
FName FNarraStyle::FStyle::F_NodeName = "MSB24";
FName FNarraStyle::FStyle::F_NodeDesc = "LR12";
FName FNarraStyle::FStyle::F_NodeContent = "LR12";
FName FNarraStyle::FStyle::F_NodeComponent = "LB14";
FName FNarraStyle::FStyle::F_BaseControlNode = "MSB24";

FSlateColor FNarraStyle::FStyle::C_Header		= FSlateColor(FColor::FromHex(TEXT("ffffff")));
FSlateColor FNarraStyle::FStyle::C_HeaderInverted = FSlateColor(FColor::FromHex(TEXT("000000")));
FSlateColor FNarraStyle::FStyle::C_Description	= FSlateColor(FColor::FromHex(TEXT("a8b0d4")));
FSlateColor FNarraStyle::FStyle::C_RecordLabel	= FSlateColor(FColor::FromHex(TEXT("a8b0d4")));
FSlateColor FNarraStyle::FStyle::C_RecordValue		= FSlateColor(FColor::FromHex(TEXT("ffffff")));

FSlateColor FNarraStyle::FStyle::C_DialogueHeader = FSlateColor(FColor::FromHex(TEXT("000000")));
FSlateColor FNarraStyle::FStyle::C_DialogueDescription = FSlateColor(FColor::FromHex(TEXT("a8b0d4")));
FSlateColor FNarraStyle::FStyle::C_DialogueRecordLabel = FSlateColor(FColor::FromHex(TEXT("a8b0d4")));
FSlateColor FNarraStyle::FStyle::C_DialogueRecordValue = FSlateColor(FColor::FromHex(TEXT("ffffff")));

FLinearColor FNarraStyle::FStyle::C_StoryStart = FLinearColor(FColor::FromHex(TEXT("6f78a1")));
FLinearColor FNarraStyle::FStyle::C_StorySuccess = FLinearColor(FColor::FromHex(TEXT("50c878")));
FLinearColor FNarraStyle::FStyle::C_StoryFailure = FLinearColor(FColor::FromHex(TEXT("ed2939")));

FColor FNarraStyle::FStyle::C_AssetStory = FColor::FromHex(TEXT("642CDE"));
FColor FNarraStyle::FStyle::C_AssetDialogue = FColor::FromHex(TEXT("61CAE3"));
FColor FNarraStyle::FStyle::C_AssetFact = FColor::FromHex(TEXT("00B490"));
FColor FNarraStyle::FStyle::C_AssetObjective = FColor::FromHex(TEXT("008700"));
FColor FNarraStyle::FStyle::C_AssetObject = FColor::FromHex(TEXT("265AFF"));
FColor FNarraStyle::FStyle::C_AssetCharacter = FColor::FromHex(TEXT("265AFF"));
FColor FNarraStyle::FStyle::C_AssetLocation = FColor::FromHex(TEXT("265AFF"));
FColor FNarraStyle::FStyle::C_AssetEntity = FColor::FromHex(TEXT("0AFF0A"));
FColor FNarraStyle::FStyle::C_AssetEntityType = FColor::FromHex(TEXT("0AFFFF"));

void FNarraStyle::Initialize()
{
	StyleInstance = MakeShareable(new FNarraStyle::FStyle);
	StyleInstance->Initialize();
}

void FNarraStyle::Shutdown()
{
	if (StyleInstance.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance.Get());
		ensure(StyleInstance.IsUnique());
		StyleInstance.Reset();
	}
}

TSharedPtr<FNarraStyle::FStyle> FNarraStyle::Get()
{
	return StyleInstance;
}

#undef IMAGE_BRUSH
#undef BOX_BRUSH
#undef BORDER_BRUSH
#undef DEFAULT_FONT
#undef TTF_FONT