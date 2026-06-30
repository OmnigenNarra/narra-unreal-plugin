#include "SStoryNodeComponent.h"
#include "NarraEditorPCH.h"
#include "StoryGraphNode.h"
#include "Widgets/Layout/SGridPanel.h"
#include "Editor/NarraSlate.inl"
#include "SStoryGraphNode.h"
#include "StoryGraphNode.h"
#include "Editor/Story/StoryEditor.h"

const FSlateBrush* SNStoryNodeComponent::GetComponentBackground()
{
    FLinearColor Color = NodeDefaultObject->GetNodeTitleColor();
    const FSlateBrush* Image = FNarraStyle::Get()->CreateBackgroundBrush(Color);

    return Image;
}

void SNStoryNodeComponent::UpdatePreview()
{
    // Fields.Empty();
    // BodyFields.Empty();

    const FSlateColor& FontColor = NodeDefaultObject->InvertHeaderTextColor()
        ? FNarraStyle::Get()->C_HeaderInverted
        : FNarraStyle::Get()->C_Header;

    ChildSlot
    [
        SNew(SBox)
		.HeightOverride(50)
		.WidthOverride(400)
        .Padding(10)
	    [
			SNew(SBorder)
            .BorderImage(GetComponentBackground())
		    [
                SNew(SHorizontalBox)
                + SHorizontalBox::Slot()
                .VAlign(VAlign_Center)
                .HAlign(HAlign_Left)
                .Padding(5,0,0,0)
                [
                    SNew(SHorizontalBox)
                    + SHorizontalBox::Slot()
                    .VAlign(VAlign_Center)
                    .AutoWidth()
                    [
                        SNew(SBox)
                        .WidthOverride(16)
                        .HeightOverride(16)
                        .VAlign(VAlign_Center)
                        .HAlign(HAlign_Center)
                        [
                            // Icon
                            SNew(SImage)
                            .Image(NodeDefaultObject->GetIconBrush(16, NodeDefaultObject->InvertHeaderTextColor() ? FLinearColor::Black : FLinearColor::White))
                        ]
                    ]
                    + SHorizontalBox::Slot()
                    .VAlign(VAlign_Center)
                    .Padding(5, 0)
                    .AutoWidth()
                    [
                        // Class
                        SNew(STextBlock)
                        .Text(FText::FromString(Block->GetCleanClassName()))
                        .Font(FNarraStyle::Get()->GetFontStyle("LB8"))
                        .ColorAndOpacity(FontColor)
                    ]
                    + SHorizontalBox::Slot()
                    .VAlign(VAlign_Center)
                    .AutoWidth()
                    [
                        // Transcript
                        SNew(STextBlock)
                        .Text(FText::FromString(Block->GetComponentTranscript()))
                        .Font(FNarraStyle::Get()->GetFontStyle("LR8"))
                        .ColorAndOpacity(FontColor)
                    ]
                ]
                + SHorizontalBox::Slot()
                .VAlign(VAlign_Center)
                .HAlign(HAlign_Right)
                .Padding(5, 0)
                [
                    // Sub Components Count
                    SNew(STextBlock)
                    .Text(FText::FromString(FString::FromInt(Block->GetComponents().Num())))
                    .Font(FNarraStyle::Get()->GetFontStyle("LB12"))
                    .ColorAndOpacity(FontColor)
                ]
			]
        ]
    ];
}

void SNStoryNodeComponent::Construct(const FArguments& InArgs, UNStoryGraphNode* InNode, UNStoryBlock* InBlock)
{
    Block = InBlock;
    OwnerNode = InNode;
    NodeDefaultObject = FNStoryEditor::GetMatchingNodeClass(Block->GetClass())->GetDefaultObject<UNStoryGraphNode>();
    UpdatePreview();
}

UNStoryGraphNode* SNStoryNodeComponent::GetStoryNode() const
{
    return OwnerNode;
}

UNStoryBlock* SNStoryNodeComponent::GetBlock() const
{
    return Block;
}
