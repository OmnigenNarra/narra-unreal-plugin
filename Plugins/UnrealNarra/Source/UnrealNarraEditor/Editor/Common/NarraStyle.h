#pragma once
#include "Styling/SlateStyle.h"

/**
 * Declares the Editor's visual style.
 */
class UNREALNARRAEDITOR_API FNarraStyle
{
public:

	class UNREALNARRAEDITOR_API FStyle : public FSlateStyleSet
	{
	public:
		FStyle();

		void Initialize();

		static float PV_HeaderTopToTypeName;
		static float PV_TypeNameToNodeName;
		static float PV_Node_NameToHeaderBottom;
		static float PV_AdvancedContent;
		static float PH_NodeLeft;
		static float PH_HeaderLeft;
		static float PH_NodeRight;
		static float PH_HeaderRight;
		static float PH_LabelValueSpacing;
		static float P_AdvancedRecordValueBorder;

		static float S_DialoguePinTranslationTop;
		static float S_DialoguePinTranslationBottom;

		static float SV_AdvancedRecord;
		static float SV_ComboItem;
		static float SH_AdvancedRecordLabel;
		static float SH_AdvancedRecordValue;
		static float SH_Pin;
		static float SV_Pin;
		static float SV_MinBaseNode;
		static float SH_MinBaseNode;

		static float S_PinTranslationLeft;
		static float S_PinTranslationRight;

		static FName F_NodeType;
		static FName F_NodeName;
		static FName F_NodeDesc;
		static FName F_NodeContent;
        static FName F_NodeComponent;
		static FName F_BaseControlNode;

		static FSlateColor C_Header;
		static FSlateColor C_HeaderInverted;
		static FSlateColor C_Description;
		static FSlateColor C_RecordLabel;
		static FSlateColor C_RecordValue;

		static FSlateColor C_DialogueHeader;
		static FSlateColor C_DialogueDescription;
		static FSlateColor C_DialogueRecordLabel;
		static FSlateColor C_DialogueRecordValue;

		static FLinearColor C_StoryStart;
		static FLinearColor C_StorySuccess;
		static FLinearColor C_StoryFailure;

		static FColor C_AssetStory;
		static FColor C_AssetDialogue;
		static FColor C_AssetFact;
		static FColor C_AssetObjective;
		static FColor C_AssetObject;
		static FColor C_AssetCharacter;
		static FColor C_AssetLocation;
        static FColor C_AssetEntity;
        static FColor C_AssetEntityType;

        const FSlateBrush* CreateBackgroundBrush(const FLinearColor& Color);
        const FSlateBrush* CreateColoredImageBrush(const FString& Path, const FVector2D& Size, const FLinearColor& Color);
	};

	static void Initialize();

	static void Shutdown();

	static TSharedPtr<FNarraStyle::FStyle> Get();

	static TSharedPtr<FNarraStyle::FStyle> StyleInstance;
};