#include "NarraSettingsDetails.h"

#include "NarraPCH.h"
#include "DetailCategoryBuilder.h"
#include "DetailLayoutBuilder.h"
#include "NarraSettings.h"

#include "PropertyHandle.h"
#include "DetailWidgetRow.h"
#include "PropertyCustomizationHelpers.h"


#define LOCTEXT_NAMESPACE "NarraSettingsDetails"

TSharedRef<IDetailCustomization> FNarraSettingsDetails::MakeInstance()
{
	return MakeShareable(new FNarraSettingsDetails);
}

void FNarraSettingsDetails::CustomizeDetails(IDetailLayoutBuilder& DetailBuilder)
{
	IDetailCategoryBuilder& InteractionMappingsCategory = DetailBuilder.EditCategory("Bindings", FText::FromString(TEXT("Bindings")), ECategoryPriority::Important);

	InteractionMappingsCategory.AddCustomRow(LOCTEXT("Mappings_Title", "Action Axis Mappings"))
	[
		SNew(SHorizontalBox)
		+ SHorizontalBox::Slot()
		.FillWidth(1)
		[
			SNew(STextBlock)
			.Font(IDetailLayoutBuilder::GetDetailFont())
			.AutoWrapText(true)
			.Text(LOCTEXT("Mappings_Description", "Interaction Mappings provide a mechanism to map keys to Narra Interactions."))
		]
		//TODO: link to doumentation
		//+ SHorizontalBox::Slot()
		//.AutoWidth()
		//[
			//IDocumentation::Get()->CreateAnchor(FString("Gameplay/Input"))
		//]
	];

}

#undef LOCTEXT_NAMESPACE