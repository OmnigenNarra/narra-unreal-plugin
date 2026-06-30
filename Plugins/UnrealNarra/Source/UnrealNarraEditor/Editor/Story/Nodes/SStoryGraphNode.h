#pragma once
#include "SGraphNode.h"
#include "../Nodes/StoryGraphNode.h"
#include "Runtime/Entity/NarraEntityType.h"
#include "Editor/NarraSlate.inl"

//////////////////////////////////////////////////////////////////////////
// Component Button
class SNComponentButton : public SBox
{
public:
    SLATE_BEGIN_ARGS(SNComponentButton) 
        : _Content()
    {}
    SLATE_DEFAULT_SLOT(FArguments, Content)
    SLATE_END_ARGS()

    void Construct(FArguments InArgs, UNStoryBlock* InComponentBlock);
    virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
    virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;

protected:
    bool bPressed;
    UNStoryBlock* ComponentBlock;
};

class FDragDropStoryNodeComponentBoxOperation : public FDragAndDropVerticalBoxOp
{
public:
	DRAG_DROP_OPERATOR_TYPE(FDragDropStoryNodeComponentBoxOperation, FDragAndDropVerticalBoxOp);

	FVector2D GrabOffset;
	TSharedPtr<class SNStoryGraphNode> SourceNodeWidget;
	FScopedTransaction Transaction;

	// FDragDropOperation interface
	virtual TSharedPtr<SWidget> GetDefaultDecorator() const override;
	virtual void OnDrop(bool bDropWasHandled, const FPointerEvent& MouseEvent) override;
	// End of FDragDropOperation interface

	static TSharedRef<FDragDropStoryNodeComponentBoxOperation> New(int32 InSlotIndexBeingDragged, SVerticalBox::FSlot* InSlotBeingDragged, TSharedPtr<SWidget> InNodeWidget, const FVector2D& InGrabOffset);

protected:
	FDragDropStoryNodeComponentBoxOperation();
};

enum class ENPinWidgetState : uint8
{
    Default,
    Active,
    Hovered,
    ActiveHovered
};

class UNREALNARRAEDITOR_API SNStoryGraphNode : public SGraphNode
{
public:
	SLATE_BEGIN_ARGS(SNStoryGraphNode) {}
    SLATE_END_ARGS()

    static const float ICON_VIEW_THRESHOLD;

    void AddAdvancedContentRow(TSharedPtr<class SGridPanel> Panel, int32 Row, const FString& Label, TSharedPtr<SWidget> Value);
    void AddAdvancedContentLabel(TSharedPtr<class SGridPanel> Panel, int32 Row, const FString& Label, bool UseDefaultPadding = true);
    void AddAdvancedContentLabel(TSharedPtr<class SGridPanel> Panel, int32 Row, TSharedPtr<SWidget> Label, bool UseDefaultPadding = true);
    void AddAdvancedContentValue(TSharedPtr<class SGridPanel> Panel, int32 Row, int32 Column, TSharedPtr<SWidget> Value, bool UseDefaultPadding = true);

    static TSharedRef<SButton> CreateAddOrRemoveButton(bool IsAdd, const FText& Text = FText::GetEmpty());
    static const FSlateBrush* GetPinImage(const FLinearColor& MainColor, ENPinWidgetState State);
    static const FSlateBrush* GetAddPinImage(const FLinearColor& MainColor, ENPinWidgetState State);

    static FNFieldAsset::Filter CreateEntityAssetFilter(const TSet<TSubclassOf<UNEntityType>>& AllowedClasses);

    void Construct(const FArguments& InArgs, UNStoryGraphNode* InNode);

	// Called on Construct
	virtual void Initialize(UNStoryGraphNode* Node);

	// SWidget interface
	virtual FReply OnDragDetected(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual void OnDragEnter(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent) override;
	virtual void OnDragLeave(const FDragDropEvent& DragDropEvent) override;
	virtual FReply OnDrop(const FGeometry& MyGeometry, const FDragDropEvent& DragDropEvent) override;

	virtual FReply OnMouseButtonDown(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	virtual FReply OnMouseButtonUp(const FGeometry& MyGeometry, const FPointerEvent& MouseEvent) override;
	// End of SWidget interface

	// SGraphNode interface
	virtual TSharedRef<SWidget> CreateNodeContentArea() override;
	virtual void UpdateGraphNode() override;
	virtual void CreatePinWidgets() override;
	virtual void AddPin(const TSharedRef<SGraphPin>& PinToAdd) override;
	virtual void MoveTo(const FVector2D& NewPosition, FNodeSet& NodeFilter) override;

	// SNodePanel::SNode Interface
	virtual void GetOverlayBrushes(bool bSelected, const FVector2D WidgetSize, TArray<FOverlayBrushInfo>& Brushes) const override;

	// StoryGraphNode interface
    virtual FMargin GetContentPadding() const;
	virtual FSlateColor GetNodeTitleInactiveColor() const;

	UNStoryGraphNode* GetStoryNode() const;
    UNStoryBlock* GetBlock() const;
	class SStoryGraphPanel* GetStoryPanel() const;

	void CreateInputPinWidget(UEdGraphPin* Pin);
	void CreateOutputPinWidget(UEdGraphPin* Pin);

protected:
    TSharedRef<SWidget> MakeContentArea();
    TSharedRef<SGraphPin> MakePinWidget(UEdGraphPin* Pin);
	bool UseLowDetailNodeTitles() const;
    FSlateColor GetBorderBackgroundColor() const;
	const FSlateBrush* GetNameIcon() const;
    const FSlateBrush* GetHeaderImage();
    FNFieldAsset::OnSetAsset CreateEntityOnSetAsset(TSubclassOf<UNEntityType> DefaultType);
    TSharedRef<SWidget> CreateIconView();

	TSharedPtr<SBorder> NodeTitleBox;
	TSharedPtr <SHorizontalBox> TagBox;
    TSharedPtr <SHorizontalBox> TriggerTagBox;
    TSharedPtr<SVerticalBox> ContentPinBox;

	TSharedPtr<SBorder> NodeDescriptionBox;
	TSharedPtr<SMultiLineEditableTextBox> NodeDescriptionTextBox;
	TSharedPtr<SDragAndDropVerticalBox> DragDropBox;

    TSharedPtr<SGridPanel> GridContent;

    TArray<TSharedPtr<struct FNFieldBase>> Fields;
    TArray<TSharedPtr<struct FNFieldBase>> BodyFields;

	static const float MIN_NODE_WIDTH;
	static const float PIN_BOX_WIDTH;
};