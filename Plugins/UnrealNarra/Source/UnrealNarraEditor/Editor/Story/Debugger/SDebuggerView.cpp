#include "SDebuggerView.h"

#include "Editor/Story/Nodes/SStoryGraphNode.h"
#include "Editor/Story/Nodes/Fact/StoryGraphNode_Fact.h"
#include "Editor/EditorWidgets/Public/SAssetDropTarget.h"

#include "Widgets/Layout/SExpandableArea.h"
#include "Engine/World.h"
#include "Runtime/Engine/Public/EngineUtils.h"
#include "Editor/UnrealEd/Public/Editor.h"

SNDebuggerView::~SNDebuggerView()
{
}

//TODO:move to the new slate class based on SAssetDropTarget
//TODO:change FDragDropStoryNodeOperation parent to be FDecoratedDragDropOp
FReply SNDebuggerView::OnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent)
{
	return FReply::Unhandled();
}


FReply SNDebuggerView::OnDrop(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent)
{
	/*auto Op = DragDropEvent.GetOperationAs<FDragDropStoryNodeOperation>();
	if (Op.IsValid())
	{
		if (OnAssetDraggedOver(Op->SourceNodeWidget->GetStoryNode()))
			OnDropped(Op->SourceNodeWidget->GetStoryNode());

	}*/
	return FReply::Unhandled();
}

void SNDebuggerView::OnDragEnter(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent)
{
}

void SNDebuggerView::OnDragLeave(const FDragDropEvent& DragDropEvent)
{
}

void SNDebuggerView::Construct(const FArguments& Args)
{
	ChildSlot
	[
		SNew(SSplitter)
		.ResizeMode(ESplitterResizeMode::Fill)
		.MinimumSlotHeight(100)
		+ SSplitter::Slot()
		[
			SNew(SBorder)
			[
				SNew(SAssetDropTarget)
				.OnIsAssetAcceptableForDrop(this, &SNDebuggerView::OnAssetDraggedOver)
				.OnAssetDropped(this, &SNDebuggerView::OnDropped)
				[
					SAssignNew(TreeWidget_MyProperties, STreeViewType)
					.ItemHeight(24)
					.TreeItemsSource(&MyProperties)
					.OnGenerateRow(this, &SNDebuggerView::OnGenerateRowForTreeWidget_MyProperties)
					.OnGetChildren(this, &SNDebuggerView::OnGetChildrenForTreeWidget_MyProperties)
					.SelectionMode(ESelectionMode::Multi)
					.HeaderRow
					(
						SNew(SHeaderRow)
						+ SHeaderRow::Column("Type").DefaultLabel(FText::FromString("Type"))
						[
							SNew(SBorder)
							.Padding(5)
							.Content()
							[
								SNew(STextBlock)
								.Text(FText::FromString("Type"))
								//.ColorAndOpacity(FLinearColor::Yellow)
							]
						]
						+ SHeaderRow::Column("Name").DefaultLabel(FText::FromString("Name"))
						[
							SNew(SBorder)
							.Padding(5)
							.Content()
							[
								SNew(STextBlock)
								.Text(FText::FromString("Name"))
								//.ColorAndOpacity(FLinearColor::Yellow)
							]
						]
						+ SHeaderRow::Column("Value").DefaultLabel(FText::FromString("Value"))
						[
							SNew(SBorder)
							.Padding(5)
							.Content()
							[
								SNew(STextBlock)
								.Text(FText::FromString("Value"))
								//.ColorAndOpacity(FLinearColor::Yellow)
							]
						]
						+ SHeaderRow::Column("Delete").DefaultLabel(FText::FromString("Delete"))
						.FixedWidth(30)
						[
							SNew(SButton)
							.HAlign(HAlign_Center)
							.VAlign(VAlign_Center)
							.Text(FText::FromString("X"))
							.OnClicked_Lambda([&]()->FReply { MyProperties.Empty(); TreeWidget_MyProperties->RequestTreeRefresh(); return FReply::Handled(); })
							.ButtonStyle(FCoreStyle::Get(), "NoBorder")
							.ForegroundColor(FSlateColor::UseForeground())
							[
								TSharedRef<SWidget>(SNew(SImage).Image(FCoreStyle::Get().GetBrush("TrashCan_Small")))
							]
						]
					)
				]
			]
		]
	];
}

void SNDebuggerView::OnDropped(UObject *Object)
{
	UNFact* factAsset = Cast<UNFact>(Object);
	UNStoryGraphNode_Fact* factNode = Cast<UNStoryGraphNode_Fact>(Object);

	if (factNode)
	{
		UNStoryBlock_Fact* factBlock = Cast<UNStoryBlock_Fact>(factNode->GetBlock());
		factAsset = GetAssetFromBlock<UNFact>(factBlock);
	}
	
	for (auto& item : MyProperties)
	{
		if (item->GetRootObject() == factAsset)
			return;
	}
	
	FTreeObjectPtr Root1(new FNTreeObject(factAsset, factAsset, this, factAsset->GetClass()));
	MyProperties.Add(Root1);
	//Root1->ForkChildrenFromObject();

	TreeWidget_MyProperties->RequestTreeRefresh();
	return;
}

void SNDebuggerView::OnGetChildrenForTreeWidget_MyProperties(FTreeObjectPtr ObjectToExpand, TArray<FTreeObjectPtr>& ObjetsProperties)
{
	//resigned from tree hierarchy in MyProperties view
	//ObjetsProperties += ObjectToExpand->GetChildren();
}

TSharedRef<ITableRow> SNDebuggerView::OnGenerateRowForTreeWidget_MyProperties(FTreeObjectPtr Object, const TSharedRef<STableViewBase>& OwnerTable)
{
	return SNew(SCustomListRow, OwnerTable)
		.Item(Object);
}

FReply SNDebuggerView::RemoveItemFormMyProperties(FTreeObjectPtr property)
{
	MyProperties.Remove(property);
	TreeWidget_MyProperties->RequestTreeRefresh();
	return FReply::Handled();
}

bool SNDebuggerView::OnAssetDraggedOver(const UObject* InObject) const
{
	//make it work only for facts
	return  (Cast<UNFact>(InObject) != nullptr || Cast<UNStoryGraphNode_Fact>(InObject) != nullptr);
}

/*****CLASS SCustomListRow *****************************************************************************************************************************************************/

void SCustomListRow::Construct(const FArguments& InArgs, const TSharedRef<STableViewBase>& InOwnerTableView)
{
	Item = InArgs._Item;
	SMultiColumnTableRow<TSharedPtr<FString>>::Construct(FSuperRowType::FArguments(), InOwnerTableView);
}

TSharedRef<SWidget> SCustomListRow::GenerateWidgetForColumn(const FName& ColumnName)
{
	return Item->GenerateWidgetForColumn(ColumnName);
}

