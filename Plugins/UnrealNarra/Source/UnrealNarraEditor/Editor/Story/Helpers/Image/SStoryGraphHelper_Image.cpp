#include "SStoryGraphHelper_Image.h"
#include "StoryGraphHelper_Image.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Helpers/Image/StoryHelper_Image.h"
#include "WebBrowser/Public/SWebBrowserView.h"
#include "WebBrowser/Public/IWebBrowserSingleton.h"
#include "Editor/Common/NarraStyle.h"
#include "SGraphPanel.h"
#include "SCommentBubble.h"

#include "ScopedTransaction.h"

void SNStoryGraphHelper_Image::Construct(const FArguments& InArgs, UNStoryGraphHelper* InHelper)
{
    SNStoryGraphHelper::Construct(InArgs, InHelper);
    UpdateGraphNode();
}

void SNStoryGraphHelper_Image::UpdateGraphNode()
{
    SNStoryGraphHelper::UpdateGraphNode();

    static auto* Background = FNarraStyle::Get()->CreateBackgroundBrush(FLinearColor::White);

    SAssignNew(NodeDescriptionBox, SBorder)
    .BorderBackgroundColor_Lambda([this]() { return NodeDescriptionBox->IsHovered() || NodeDescriptionTextBox->HasKeyboardFocus() ? FLinearColor::Gray : FLinearColor::Transparent; })
    .HAlign(HAlign_Center)
    [
        SAssignNew(NodeDescriptionTextBox, SMultiLineEditableTextBox)
        .SelectAllTextWhenFocused(true)
        .ForegroundColor(FLinearColor(0.3f, 0.3f, 0.3f))
        .BackgroundColor(FSlateColor(FLinearColor::Transparent))
        .ModiferKeyForNewLine(EModifierKey::Shift)
        .Text_Lambda([this]()
        {
            auto& Desc = Cast<UNStoryHelper_Image>(GetStoryGraphHelper()->GetHelper())->GetDescription();
            return FText::FromString(Desc.IsEmpty() ? TEXT("[Description]") : Desc);
        })
        .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeDesc))
        .OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type)
        {
            // [Warning] Enter doesn't commit the text here.
            FScopedTransaction const Transaction(FText::FromString("Change image description"));
            GetStoryGraphHelper()->Modify();

            Cast<UNStoryHelper_Image>(GetStoryGraphHelper()->GetHelper())->SetDescription(NewText.ToString().Left(200));
            UpdateGraphNode();
        })
     ];

    float OffsetBase = 19.0f;
    float Offset = OffsetBase;
    FString CurrentText = NodeDescriptionTextBox->GetPlainText().ToString();
    for (int32 i = 0; i < CurrentText.Len(); ++i)
        if (CurrentText[i] == L'\n')
            Offset += OffsetBase;

    SAssignNew(WebWidget, SWebBrowserView)
        .InitialURL(Cast<UNStoryHelper_Image>(GetStoryGraphHelper()->GetHelper())->GetURL())
        .ViewportSize(UserSize - FVector2D(0, NodeDescriptionBox->GetDesiredSize().Y));

    WebWidget->SetVisibility(EVisibility::HitTestInvisible);

    GetOrAddSlot(ENodeZone::Center)
    [
        SNew(SBorder)
        .ToolTipText(this, &SGraphNode::GetNodeTooltip)
        .BorderImage(Background)
        [
            SNew(SBox)
            .WidthOverride(UserSize.X)
            .HeightOverride(UserSize.Y)
            .Padding(FMargin(10, 10, 10, 40 + Offset))
            [
                SNew(SOverlay)
                + SOverlay::Slot()
                [
                     WebWidget.ToSharedRef()
                ]
                + SOverlay::Slot()
                [
                    SNew(SVerticalBox)
                    +SVerticalBox::Slot()
                    .AutoHeight()
                    [
                        SNew(SBox)
                        .WidthOverride(UserSize.X)
                        .HeightOverride(UserSize.Y - (27.0f + Offset))
                    ]
                    + SVerticalBox::Slot()
                    .AutoHeight()
                    .HAlign(HAlign_Fill)
                    [
                        NodeDescriptionBox.ToSharedRef()  
                    ]
                ]
            ]
        ]
    ];

    // Create comment bubble
    SAssignNew(CommentBubble, SCommentBubble)
            .GraphNode(GetStoryGraphHelper())
            .Text_Lambda([this]() { return Cast<UNStoryHelper_Image>(GetStoryGraphHelper()->GetHelper())->GetURL(); })
            .OnTextCommitted_Lambda([this](const FText& NewText, ETextCommit::Type)
            {
                static TArray<FString> SupportedFormats = 
                {
                    ".jpg",
                    ".jpeg",
                    ".png",
                    ".gif",
                    ".webp",
                    ".tiff",
                    ".tif",
                    ".jp2"
                };

                FString NewURL = NewText.ToString();
                if (NewURL == Cast<UNStoryHelper_Image>(GetStoryGraphHelper()->GetHelper())->GetURL())
                    return UpdateGraphNode();

                int32 Idx;
                NewURL.FindLastChar(L'.', Idx);
                FString Ext = NewURL.Mid(Idx);
                if (!SupportedFormats.Contains(Ext))
                {
                    UE_LOG(LogNarra, Warning, TEXT("Image node: Unsupported image extenstion!"));
                    return UpdateGraphNode();
                }

                if (!NewURL.StartsWith("https://"))
                {
                    UE_LOG(LogNarra, Warning, TEXT("Image node: https is required"));
                    return UpdateGraphNode();
                }

                FScopedTransaction const Transaction(FText::FromString(TEXT("Image changed")));
                GetStoryGraphHelper()->Modify();

                Cast<UNStoryHelper_Image>(GetStoryGraphHelper()->GetHelper())->SetURL(NewText.ToString());
                WebWidget->LoadURL(NewText.ToString());

                UpdateGraphNode();
            })
            .ColorAndOpacity(FLinearColor::White)
            .AllowPinning(true)
            .EnableTitleBarBubble(false)
            .EnableBubbleCtrls(false)
            .GraphLOD(this, &SGraphNode::GetCurrentLOD)
            .IsGraphNodeHovered(this, &SGraphNode::IsHovered);

    GetOrAddSlot(ENodeZone::TopCenter)
        .SlotOffset(TAttribute<FVector2D>(CommentBubble.Get(), &SCommentBubble::GetOffset))
        .SlotSize(TAttribute<FVector2D>(CommentBubble.Get(), &SCommentBubble::GetSize))
        .AllowScaling(TAttribute<bool>(CommentBubble.Get(), &SCommentBubble::IsScalingAllowed))
        .VAlign(VAlign_Top)
        [
            CommentBubble.ToSharedRef()
        ];

    CommentBubble->SetVisibility(TAttribute<EVisibility>::Create([this]() { return GetOwnerPanel()->SelectionManager.IsNodeSelected(GetStoryGraphHelper()) ? EVisibility::Visible : EVisibility::Hidden; }));
}

float SNStoryGraphHelper_Image::GetTitleBarHeight() const
{
    return UserSize.Y;
}
