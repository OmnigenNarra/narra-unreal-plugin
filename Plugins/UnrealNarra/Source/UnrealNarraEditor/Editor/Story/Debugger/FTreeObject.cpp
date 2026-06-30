#include "FTreeObject.h"
#include "SDebuggerView.h"

#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Narra.h"

FNTreeObject::FNTreeObject(UObject* baseObject, UObject* object, SNDebuggerView* properties, UClass* objectClass)
	: //Children(),
	RootObject(baseObject),
	Object(object),
	RootProperties(properties),
	ObjectClass(objectClass)
{
}

const FString& FNTreeObject::GetDisplayFullText()
{
	DisplayFullText = Object->GetFullName();
	return DisplayFullText;
}

const FString& FNTreeObject::GetDisplayText()
{
	DisplayText = Object->GetName();
	return DisplayText;
}

FText FNTreeObject::GetParsedValue()
{
	ParsedValue = FText::FromString(FNarra::GetInstance()->GetFactValue(dynamic_cast<UNFact*>(Object)));
	return ParsedValue;
}

TSharedRef<SWidget> FNTreeObject::GenerateWidgetForColumn(const FName& ColumnName)
{
	FLinearColor txtColor = FLinearColor::White;
	FString propType = Object->GetClass()->GetName();
	if (propType == "BoolProperty")
		txtColor = FLinearColor::Red;
	else if (propType == "NFact")
		txtColor = FLinearColor::Green;

	if (ColumnName == "Type")
		return SNew(STextBlock).Text(FText::FromString(propType))
		.ColorAndOpacity(txtColor);
	else if (ColumnName == "Name")
		return SNew(STextBlock).Text(FText::FromString(GetDisplayText()));
		//.ColorAndOpacity(FLinearColor::FromSRGBColor(FColor(180, 180, 180)));
	else if (ColumnName == "Value")
		return SNew(STextBlock).Text(TAttribute<FText>::Create(TAttribute<FText>::FGetter::CreateRaw(this, &FNTreeObject::GetParsedValue)));
	else if (ColumnName == "Path")
		return SNew(STextBlock).Text(FText::FromString(Object->GetPathName()));
		//.ColorAndOpacity(FLinearColor::FromSRGBColor(FColor(120, 120, 120)));
	else if (ColumnName == "Delete")
		return SNew(SButton).Text(FText::FromString("X"))
		.ButtonStyle(FCoreStyle::Get(), "NoBorder")
		.HAlign(HAlign_Center)
		.VAlign(VAlign_Center)
		.ForegroundColor(FSlateColor::UseForeground())
		.OnClicked_Lambda([&]()->FReply { return RootProperties->RemoveItemFormMyProperties(AsShared()); })
		[
			TSharedRef<SWidget>(SNew(SImage).Image(FCoreStyle::Get().GetBrush("TrashCan_Small")))
		];

	return SNullWidget::NullWidget;
}