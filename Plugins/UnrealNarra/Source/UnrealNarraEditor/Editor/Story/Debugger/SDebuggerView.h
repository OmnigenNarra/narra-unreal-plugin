#pragma once

#include "FTreeObject.h"
#include "Runtime/Engine/Classes/Engine/World.h"
#include "Widgets/SCompoundWidget.h"
#include "Widgets/Views/STableRow.h"

class SNDebuggerView : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SNDebuggerView) {}
	SLATE_END_ARGS()

	~SNDebuggerView();

	// SWidget interface
	virtual FReply OnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual void OnDragEnter(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent) override;
	virtual void OnDragLeave(const FDragDropEvent& DragDropEvent) override;
	virtual FReply OnDrop(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent) override;


	void Construct(const FArguments& Args);

	void OnDropped(UObject *Object);

	TSharedPtr<STreeViewType> TreeWidget_MyProperties;
	TArray<FTreeObjectPtr> MyProperties;

	void OnGetChildrenForTreeWidget_MyProperties(FTreeObjectPtr ObjectToExpand, TArray<FTreeObjectPtr>& ObjetsProperties);
	TSharedRef<ITableRow> OnGenerateRowForTreeWidget_MyProperties(FTreeObjectPtr Object, const TSharedRef<STableViewBase>& OwnerTable);
	FReply RemoveItemFormMyProperties(FTreeObjectPtr property);
protected:
	bool OnAssetDraggedOver(const UObject* InObject) const;

};

class SCustomListRow : public SMultiColumnTableRow<TSharedPtr<FString>>
{
public:

	SLATE_BEGIN_ARGS(SCustomListRow) {}
	SLATE_ARGUMENT(FTreeObjectPtr, Item)
	SLATE_END_ARGS()

public:

	void Construct(const FArguments& InArgs, const TSharedRef<STableViewBase>& InOwnerTableView);
	TSharedRef<SWidget> GenerateWidgetForColumn(const FName& ColumnName) override;

protected:
	FTreeObjectPtr Item;
};