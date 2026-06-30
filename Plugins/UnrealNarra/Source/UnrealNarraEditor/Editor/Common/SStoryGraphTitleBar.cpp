#include "SStoryGraphTitleBar.h"

#include "Widgets/SBoxPanel.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SSeparator.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Text/STextBlock.h"
#include "Editor/Common/NarraStyle.h"

#define LOCTEXT_NAMESPACE "SStoryGraphTitleBar"


SNStoryGraphTitleBar::~SNStoryGraphTitleBar()
{

}

TSharedRef<SToolTip> SNStoryGraphTitleBar::MakeComingSoonToolTip()
{
	TSharedRef<SToolTip> Tooltip = SNew(SToolTip)
	.TextMargin(1)
	.BorderImage(FEditorStyle::GetBrush("ProjectBrowser.TileViewTooltip.ToolTipBorder"))
	[
		SNew(SBorder)
		.Padding(6)
		.BorderImage(FEditorStyle::GetBrush("ProjectBrowser.TileViewTooltip.NonContentBorder"))
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot()
			.AutoHeight()
			.Padding(0, 0, 0, 4)
			[
				SNew(SBorder)
				.Padding(6)
				.BorderImage(FEditorStyle::GetBrush("ProjectBrowser.TileViewTooltip.ContentBorder"))
				[
					SNew(SVerticalBox)
					+ SVerticalBox::Slot()
					.AutoHeight()
					.VAlign(VAlign_Center)
					[
						SNew(STextBlock)
						.Text(FText(LOCTEXT("ToolTipComingSoon", "Team Features Available Soon!")))
						.Font(FEditorStyle::GetFontStyle("ProjectBrowser.TileViewTooltip.NameFont"))
					]
				]
			]
		]
	];
	return Tooltip;
}

const FSlateBrush* SNStoryGraphTitleBar::GetTypeGlyph() const
{
	//TODO: maybe getter in StoryEditor
	return FNarraStyle::Get()->GetBrush("NodeIcon.Story24x");
}

const FSlateBrush* SNStoryGraphTitleBar::GetLockGlyph() const
{
	const FSlateBrush* ReturnValue;
	//TODO: maybe getter in StoryEditor
	if (StoryEditor.Pin()->IsActiveStoryEditorEditable())
		ReturnValue = FNarraStyle::Get()->GetBrush("NarraEditor.Unlocked24x");
	else
	{
		if (LockButton.Get()->IsHovered())
			ReturnValue = FNarraStyle::Get()->GetBrush("NarraEditor.LockedOpen24x"); 
		else
			ReturnValue = FNarraStyle::Get()->GetBrush("NarraEditor.Locked24x");
	}

	return ReturnValue;
}

FText SNStoryGraphTitleBar::GetTitle() const
{
	return FText::FromName(StoryEditor.Pin()->GetActiveStory()->GetFName());
}

void SNStoryGraphTitleBar::Construct(const FArguments& InArgs)
{
	EdGraphObj = InArgs._EdGraphObj;

	check(EdGraphObj);
	StoryEditor = InArgs._StoryEditor;
	check(StoryEditor.IsValid());

	// Set-up shared defaults
	FMargin Padding = FMargin(4.f, 2.f);

	this->ChildSlot
		[
			SNew(SBorder)
			.BorderImage(FEditorStyle::GetBrush(TEXT("Graph.TitleBackground")))
			.HAlign(HAlign_Fill)
			.AddMetaData<FTagMetaData>(FTagMetaData(TEXT("EventGraphTitleBar")))
			[
				SNew(SHorizontalBox)
				+ SHorizontalBox::Slot()
				.AutoWidth()
				[
					SNew(SSeparator)
					.Orientation(Orient_Vertical)
				]
				// Title text/icon
				+ SHorizontalBox::Slot()
				[
					SNew(SHorizontalBox)
					+ SHorizontalBox::Slot()
					.FillWidth(1.f)
					[
						SNew(SHorizontalBox)
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.Padding(10, 5)
						.VAlign(VAlign_Center)
						[
							SNew(SImage)
							.Image(this, &SNStoryGraphTitleBar::GetTypeGlyph)
						]

						// Graph name					
						/*+ SHorizontalBox::Slot()
						.AutoWidth()
						.VAlign(VAlign_Center)
						[
							SNew(SButton)
							.ButtonStyle(FEditorStyle::Get(), "GraphBreadcrumbButton")
							.TextStyle(FEditorStyle::Get(), "GraphBreadcrumbButtonText")
							.OnClicked(this, &SNStoryGraphTitleBar::LockButtonClicked)
							.Text(this, &SNStoryGraphTitleBar::GetTitle)
							.IsEnabled(false)
							.ContentPadding(Padding)
						]*/
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.VAlign(VAlign_Center)
						[
							SNew(STextBlock)
							.Font(FCoreStyle::GetDefaultFontStyle("Regular", 14))
							.ColorAndOpacity(FLinearColor(1, 1, 1, 0.5))
							.Margin(Padding)
							.Text(this, &SNStoryGraphTitleBar::GetTitle)
						]

						// Editor Lock
						+ SHorizontalBox::Slot()
						.AutoWidth()
						[
							SNew(SSeparator)
							.Orientation(Orient_Vertical)
						]
						+ SHorizontalBox::Slot()
						.AutoWidth()
						.VAlign(VAlign_Center)
						[
							SAssignNew(LockButton, SButton)
							.ButtonStyle(FEditorStyle::Get(), "GraphBreadcrumbButton")
							.OnClicked(this, &SNStoryGraphTitleBar::LockButtonClicked)
							.IsEnabled(this, &SNStoryGraphTitleBar::IsStoryLocked)
							.ContentPadding(Padding)
							[
								TSharedRef<SWidget>(SNew(SImage).Image(this, &SNStoryGraphTitleBar::GetLockGlyph))
							]
						]
					]
				]
			]
		];

	

	LockButton.Get()->SetToolTip(MakeComingSoonToolTip());
}

FReply SNStoryGraphTitleBar::LockButtonClicked()
{
	return StoryEditor.Pin()->OnLockButtonClicked();
}

bool SNStoryGraphTitleBar::IsStoryLocked() const
{
	return !StoryEditor.Pin()->IsActiveStoryEditorEditable();
}
#undef LOCTEXT_NAMESPACE
