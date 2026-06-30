#include "SNGraphHierarchy.h"
#include "UnrealNarraEditor/NarraEditorPCH.h"
#include "Widgets/Views/STableViewBase.h"
#include "Widgets/Layout/SScrollBorder.h"
#include "Toolkits/AssetEditorManager.h"
#include "Editor/Story/StoryEditor.h"
#include "Editor/Common/NarraStyle.h"

void SNGraphHierarchy::AddReferencedObjects(FReferenceCollector& Collector)
{
}

void SNGraphHierarchy::Construct(const FArguments& InArgs, FNStoryEditor* InStoryEditor, bool bIsReadOnly /*= true*/)
{
	AssetClass = InArgs._AssetClass;
    StoryEditor = InStoryEditor;

	TreeRoot = MakeShareable(new FGraphHierarchyNode(nullptr));

	TreeView = SNew(STreeView< TSharedPtr<FGraphHierarchyNode> >)
		.ItemHeight(16)
		.TreeItemsSource(&(this->TreeRoot->Children))
		.OnGenerateRow(this, &SNGraphHierarchy::MakeWidget, bIsReadOnly)
		.OnSelectionChanged(this, &SNGraphHierarchy::OnItemSelected)
		.OnGetChildren(this, &SNGraphHierarchy::OnGetChildren)
		.SelectionMode(ESelectionMode::Single)
		.OnSetExpansionRecursive(this, &SNGraphHierarchy::OnSetExpansionRecursive);

    static const FSlateBrush* Image = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor(0.0481718, 0.0481718, 0.0481718));

	this->ChildSlot
	[
        SNew(SBorder)
        .BorderImage(Image)
        .Padding(FMargin(5, 0, 5, 0))
        [
            SNew(SScrollBorder, TreeView.ToSharedRef())
            [
                TreeView.ToSharedRef()
            ]
        ]
	];

	ExpandAll(TreeRoot);
}

void SNGraphHierarchy::SetContent(const TArray<TSharedPtr<FGraphHierarchyNode>>& RootNodes)
{
    TreeRoot->Children.Empty();

    for (auto&& Node : RootNodes)
        TreeRoot->Children.Push(Node);

    TreeView->RebuildList();
}

void SNGraphHierarchy::SetSelectedAsset(UObject* Asset)
{
	SelectMatchingNodes(Asset, TreeRoot);
}

TSharedRef<ITableRow> SNGraphHierarchy::MakeWidget(TSharedPtr<FGraphHierarchyNode> InItem, const TSharedRef<STableViewBase>& OwnerTable, bool bIsReadOnly)
{
	TSharedPtr<IToolTip> SectionToolTip;

	// In the case of FGraphHierarchyNodes that have multiple actions, all of the actions will
	// have the same text as they will have been created at the same point - only the actual
	// action itself will differ, which is why parts of this function only refer to InItem->Actions[0]
	// rather than iterating over the array

	// Create the widget but do not add any content, the widget is needed to pass the IsSelectedExclusively function down to the potential SInlineEditableTextBlock widget
	TSharedPtr< STableRow< TSharedPtr<FGraphHierarchyNode> > > TableRow;

	const FTableRowStyle* Style = &FCoreStyle::Get().GetWidgetStyle<FTableRowStyle>("TableView.Row");

	TableRow = SNew(STableRow< TSharedPtr<FGraphHierarchyNode> >, OwnerTable)
		.Style(Style);

	TSharedPtr<SHorizontalBox> RowContainer;
	TableRow->SetRowContent
	(
		SAssignNew(RowContainer, SHorizontalBox)
	);

	TSharedPtr<SWidget> RowContent;
	FMargin RowPadding = FMargin(0, 2);

	RowContent = SNew(SHorizontalBox) // Story Image
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(0, 2, 0, 2)
        .HAlign(HAlign_Right)
        [
            SNew(SImage)
            .Image(FNarraStyle::Get()->GetBrush("NodeIcon.Story"))
        ]
        + SHorizontalBox::Slot()
        .AutoWidth()
        .Padding(5, 0, 0, 0)
        .VAlign(VAlign_Center)
        [
            SNew(STextBlock)
            .Text(FText::FromString(InItem->Object.GetAssetName()))
            .ColorAndOpacity(FColorList::White)
            //.Font(FCoreStyle::GetDefaultFontStyle("Normal", 10));
        ];

	TSharedPtr<SExpanderArrow> ExpanderWidget = SNew(SExpanderArrow, TableRow)
		.BaseIndentLevel(0)
		.ShouldDrawWires(true)
		.IndentAmount(20);

	RowContainer->AddSlot()
		.AutoWidth()
		.VAlign(VAlign_Fill)
		.HAlign(HAlign_Right)
		[
			ExpanderWidget.ToSharedRef()
		];

	RowContainer->AddSlot()
		.FillWidth(1.0)
		.Padding(RowPadding)
		[
			RowContent.ToSharedRef()
		];

	return TableRow.ToSharedRef();
}



void SNGraphHierarchy::OnItemSelected(TSharedPtr< FGraphHierarchyNode > InClickedItem, ESelectInfo::Type Info)
{
	if (Info == ESelectInfo::Direct || Info == ESelectInfo::OnKeyPress)
		return;

	if (!InClickedItem.IsValid())
		return;

    if (AssetClass == UNStory::StaticClass())
    {
        auto RootNode = FindRootNode(InClickedItem);

        auto* RootStory = GetObjectFromPath<UNStory>(RootNode->Object);
        auto* ClickedStory = GetObjectFromPath<UNStory>(InClickedItem->Object);
        FNStoryEditor::OpenStory(RootStory)->EditStory(ClickedStory);
    }
}



void SNGraphHierarchy::OnGetChildren(TSharedPtr<FGraphHierarchyNode> InItem, TArray< TSharedPtr<FGraphHierarchyNode> >& OutChildren)
{
	if (InItem->Children.Num())
	{
		OutChildren = InItem->Children;
	}
}

void SNGraphHierarchy::OnSetExpansionRecursive(TSharedPtr<FGraphHierarchyNode> InTreeNode, bool bInIsItemExpanded)
{
	if (InTreeNode.IsValid() && InTreeNode->Children.Num())
	{
		TreeView->SetItemExpansion(InTreeNode, bInIsItemExpanded);

		for (TSharedPtr<FGraphHierarchyNode> Child : InTreeNode->Children)
		{
			OnSetExpansionRecursive(Child, bInIsItemExpanded);
		}
	}
}

void SNGraphHierarchy::ExpandAll(TSharedPtr<FGraphHierarchyNode> Node)
{
	TreeView->SetItemExpansion(Node, true);
	for (auto&& Child : Node->Children)
		ExpandAll(Child);
}

void SNGraphHierarchy::SelectMatchingNodes(UObject* Asset, TSharedPtr<FGraphHierarchyNode> Node)
{
    if (Asset == Node->Object.ResolveObject())
    {
        // Expand parents
        auto ParentNode = Node;
        while (ParentNode->Parent != TreeRoot)
        {
            TreeView->SetItemExpansion(ParentNode, true);
            ParentNode = ParentNode->Parent;
        }

        // Select
        TreeView->ClearSelection();
        TreeView->SetItemSelection(Node, true, ESelectInfo::Direct);

        // Expand children
        ExpandAll(Node);
    }
		
    for (auto&& ChildNode : Node->Children)
		SelectMatchingNodes(Asset, ChildNode);
}

TSharedPtr<FGraphHierarchyNode> SNGraphHierarchy::FindRootNode(TSharedPtr<FGraphHierarchyNode> ChildNode)
{
    auto RootNode = ChildNode;
    while (RootNode->Parent != TreeRoot)
        RootNode = RootNode->Parent;

    return RootNode;
}
