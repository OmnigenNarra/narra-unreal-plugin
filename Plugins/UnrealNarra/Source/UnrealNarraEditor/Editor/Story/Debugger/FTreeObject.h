#pragma once
#include "Editor/UnrealEd/Public/Editor.h"
#include "Runtime/Engine/Public/EngineUtils.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Views/STreeView.h"

typedef TSharedPtr<class FNTreeObject> FTreeObjectPtr;
typedef STreeView<FTreeObjectPtr> STreeViewType;

class SNDebuggerView;

class FNTreeObject : public TSharedFromThis<FNTreeObject>
{
public:
	explicit FNTreeObject(UObject* baseObject, UObject* object, SNDebuggerView* properties, UClass* objectClass);

	virtual ~FNTreeObject() {}

	UObject* GetRootObject() { return RootObject; }
	UObject* GetObject() { return Object; }
	UClass* GetObjectClass() { return ObjectClass; }
	const FString& GetDisplayFullText();
	const FString& GetDisplayText();
	FText GetParsedValue();

	TSharedRef<SWidget> GenerateWidgetForColumn(const FName& ColumnName);
private:
	/** result tree child */
	//TArray<FTreeObjectPtr> Children;

	UObject* RootObject;
	UObject* Object;
	SNDebuggerView* RootProperties;
	UClass* ObjectClass;

	FString DisplayFullText;
	FString DisplayText;
	FText ParsedValue;
};
