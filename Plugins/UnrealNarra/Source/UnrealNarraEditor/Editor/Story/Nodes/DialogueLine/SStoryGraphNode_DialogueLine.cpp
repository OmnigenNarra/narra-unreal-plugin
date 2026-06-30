#include "SStoryGraphNode_DialogueLine.h"
#include "NarraEditorPCH.h"
#include "Editor/Story/Nodes/DialogueLine/StoryGraphNode_DialogueLine.h"
#include "Runtime/Story/Blocks/DialogueLine/StoryBlock_DialogueLine.h"


#include "GraphEditorSettings.h"
#include "SCommentBubble.h"
#include "IDocumentation.h"
#include "TutorialMetaData.h"
#include "Editor/KismetWidgets/Public/SLevelOfDetailBranchNode.h"
#include "Editor/KismetWidgets/Public/SPinTypeSelector.h"
#include "Editor/Story/Nodes/StoryGraphPins.h"

#include "Runtime/Engine/Classes/Sound/SoundCue.h"
#include "Runtime/Entity/NarraEntity.h"
#include "Editor/Common/NarraStyle.h"

#include "UnrealNarraEditor/Editor/Story/StoryEditor.h"

#define LOCTEXT_NAMESPACE "SNStoryGraphNode_DialogueLine"

TSharedRef<SWidget> SNStoryGraphNode_DialogueLine::CreateNodeContentArea()
{
    NFIELD_Asset("Character", UNEntity::StaticClass(), 0, 
        CreateEntityAssetFilter({ UNEntityTypeCharacter::StaticClass() }),
        CreateEntityOnSetAsset(UNEntityTypeCharacter::StaticClass()));

    NFIELD_GS(NSID::Node::DialogueLine::TIME,
        TNFieldGS<float>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_DialogueLine>(GetBlock())->GetTime(); }),
        TNFieldGS<float>::Setter::CreateLambda([this](auto NewValue) { Cast<UNStoryBlock_DialogueLine>(GetBlock())->SetTime(FMath::Clamp(NewValue, 0.0f, FLT_MAX)); })
    );

    NFIELD_GS(NSID::Node::DialogueLine::ID,
        TNFieldGS<FString>::Getter::CreateLambda([this]() { return Cast<UNStoryBlock_DialogueLine>(GetBlock())->GetTextID(); }),
        TNFieldGS<FString>::Setter::CreateLambda([this](auto NewValue)
        {
            auto* Block = Cast<UNStoryBlock_DialogueLine>(GetBlock()); 
            Block->SetTextID(NewValue.Left(100));
        })
    );

    static auto* ExpandButtonOut = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor::White);
    static auto* ExpandButtonIn = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor::Black);

    return SNew(SVerticalBox)
        + SVerticalBox::Slot()
        [
            SNew(SHorizontalBox)
            + SHorizontalBox::Slot()
            .AutoWidth()
            .Padding(10,0,30,0)
            [
                SNew(SVerticalBox)
                +SVerticalBox::Slot()
                .AutoHeight()
                [
                    SNew(SBox)
                    .WidthOverride(60)
                    .HeightOverride(60)
                    [
                        SNew(SBorder)
                        .BorderImage(GetStoryNode()->GetIconBrush(64, GetStoryNode()->GetNodeTitleColor()))
                    ]
                ]
                + SVerticalBox::Slot()
                .AutoHeight()
                [
                    SNew(SSpacer)
                ]
            ]
            + SHorizontalBox::Slot()
            .AutoWidth()
            .Padding(0, 0, 10, 0)
            [
                SNew(SBox)
                .WidthOverride(300)
                .HeightOverride(100)
                [
                    SNew(SBorder)
                    .BorderImage(FNarraStyle::Get()->GetBrush("Story.NodeAdvancedRecordValueBg"))
                    [
                        SAssignNew(NodeTextBox, SBorder)
                        .BorderBackgroundColor_Lambda([this]() { return NodeTextBox->IsHovered() || NodeText->HasKeyboardFocus() ? FLinearColor::White : FLinearColor::Gray; })
                        [
                            SAssignNew(NodeText, SMultiLineEditableTextBox)
                            .BackgroundColor(FSlateColor(FLinearColor::Transparent))
                            .Font(FNarraStyle::Get()->GetFontStyle("LR14"))
                            .ForegroundColor(FNarraStyle::Get()->C_DialogueRecordValue)
                            .SelectAllTextWhenFocused(true)
                            .WrapTextAt(290.0f)
                            .AllowMultiLine(true)
                            .ModiferKeyForNewLine(EModifierKey::Shift)
                            .Text_Lambda([this]()
                            {
                                return Cast<UNStoryBlock_DialogueLine>(GetBlock())->GetText();
                            })
                            .OnTextCommitted_Lambda([this](const FText& NewTextValue, ETextCommit::Type CommitInfo)
                            {
                                if (Cast<UNStoryBlock_DialogueLine>(GetBlock())->GetText() == NewTextValue)
                                    return;
                            
                                FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("Diaogue Text changed"))));
                                GetStoryNode()->Modify();
            
                                Cast<UNStoryBlock_DialogueLine>(GetBlock())->SetText(NewTextValue);
                                OnTextChanged();
                            })
                        ]
                    ]
                ]
            ]
        ]
        + SVerticalBox::Slot()
        .AutoHeight()
        .Padding(0,10,0,0)
        [
            SNew(SBox)
            .HeightOverride(20)
            [
                SNew(SButton)
                .ButtonColorAndOpacity(FColor(34,37,50))
                .ContentPadding(1)
                .OnClicked_Lambda([this]() 
                {
                    auto* Block = Cast<UNStoryBlock_DialogueLine>(GetBlock());
                    Block->SetExpanded(!Block->IsExpanded());
                    return FReply::Handled();
                })
                [
                    SNew(SBox)
                    .HAlign(HAlign_Center)
                    [
                        SNew(SImage)
                        .Image(FNarraStyle::Get()->GetBrush("Story.NodeExpand"))
                        .RenderTransform_Lambda([this]() { return FTransform2D(FQuat2D(Cast<UNStoryBlock_DialogueLine>(GetBlock())->IsExpanded() ? PI : 0.0f)); })
                        .RenderTransformPivot(FVector2D(0.5f, 0.5f))
                    ]
                ]
            ]
        ]
        + SVerticalBox::Slot()
        .AutoHeight()
        .Padding(0,20,0,0)
        [
            SNew(SBox)
            .Visibility_Lambda([this]() { return Cast<UNStoryBlock_DialogueLine>(GetBlock())->IsExpanded() ? EVisibility::Visible : EVisibility::Collapsed; })
            [
                MakeContentArea()
            ]
        ];
}

void SNStoryGraphNode_DialogueLine::OnTextChanged()
{
    auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(GetBlock()->GetStory());
    Editor->RefreshOutliner();
}

#undef LOCTEXT_NAMESPACE
