#include "StoryGraphPins.h"
#include "NarraEditorPCH.h"
#include "Runtime/Story/Blocks/StoryBlock.h"
#include "Editor/Common/NarraStyle.h"
#include "Editor/Story/Nodes/StoryGraphNode.h"
#include "Editor/Story/Nodes/SStoryGraphNode.h"
#include "SLevelOfDetailBranchNode.h"
#include "Editor/Story/StoryEditor.h"
#include "UnrealNarraEditor.h"

////////////////////////////////////////////////////////////////////////////////////
void SStoryGraphPinExec::Construct(FArguments Args, UEdGraphPin* InPin)
{
    SGraphPinExec::Construct(SGraphPinExec::FArguments(), InPin);
    CachedImg_Pin_BackgroundHovered = CachedImg_Pin_Background;

    auto Content = ChildSlot.GetWidget();
    ChildSlot
        [
            SNew(SLevelOfDetailBranchNode)
            .HighDetail()
        [
            Content
        ]
    .LowDetail()
        [
            SNew(SBox)
        ]
    .UseLowDetailSlot_Lambda([this]()
        {
            auto* Node = Cast<UNStoryGraphNode>(GetPinObj()->GetOwningNode());
            auto&& Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Node->GetBlock()->GetStory());
            return Editor->GetActiveView()->GraphPanel->GetZoomAmount() < SNStoryGraphNode::ICON_VIEW_THRESHOLD;
        })
    ];
}

const FSlateBrush* SStoryGraphPinExec::GetPinIcon() const
{
    auto* Node = Cast<UNStoryGraphNode>(GraphPinObj->GetOwningNode());
    ENPinWidgetState State = ENPinWidgetState::Default;

    if (IsHovered())
        State = ENPinWidgetState::Hovered;
    else if (GraphPinObj->LinkedTo.Num())
        State = ENPinWidgetState::Active;

    return SNStoryGraphNode::GetPinImage(Node->GetNodeTitleColor(), State);
}

FSlateColor SStoryGraphPinExec::GetPinColor() const
{
	return FLinearColor::White;
}

FReply SStoryGraphPinExec::OnPinMouseDown(const FGeometry& SenderGeometry, const FPointerEvent& MouseEvent)
{
    bIsMovingLinks = false;

if (MouseEvent.GetEffectingButton() == EKeys::LeftMouseButton)
{
    if (IsEditingEnabled())
    {
        if (MouseEvent.IsAltDown())
        {
            // Alt-Left clicking will break all existing connections to a pin
            const UEdGraphSchema* Schema = GraphPinObj->GetSchema();
            Schema->BreakPinLinks(*GraphPinObj, true);
            return FReply::Handled();
        }

        TSharedPtr<SGraphNode> OwnerNodePinned = OwnerNodePtr.Pin();
        if (MouseEvent.IsControlDown() && (GraphPinObj->LinkedTo.Num() > 0))
        {
            // Get a reference to the owning panel widget
            check(OwnerNodePinned.IsValid());
            TSharedPtr<SGraphPanel> OwnerPanelPtr = OwnerNodePinned->GetOwnerPanel();
            check(OwnerPanelPtr.IsValid());

            // Obtain the set of all pins within the panel
            TSet<TSharedRef<SWidget> > AllPins;
            OwnerPanelPtr->GetAllPins(AllPins);

            // Construct a UEdGraphPin->SGraphPin mapping for the full pin set
            TMap< FGraphPinHandle, TSharedRef<SGraphPin> > PinToPinWidgetMap;
            for (const TSharedRef<SWidget>& SomePinWidget : AllPins)
            {
                const SGraphPin& PinWidget = static_cast<const SGraphPin&>(SomePinWidget.Get());

                UEdGraphPin* GraphPin = PinWidget.GetPinObj();
                if (GraphPin->LinkedTo.Num() > 0)
                {
                    PinToPinWidgetMap.Add(FGraphPinHandle(GraphPin), StaticCastSharedRef<SGraphPin>(SomePinWidget));
                }
            }

            // Define a local struct to temporarily store lookup information for pins that we are currently linked to
            struct FLinkedToPinInfo
            {
                // Pin name string
                FName PinName;

                UNStoryGraphNode* Node;
            };

            // Build a lookup table containing information about the set of pins that we're currently linked to
            TArray<FLinkedToPinInfo> LinkedToPinInfoArray;
            for (UEdGraphPin* Pin : GetPinObj()->LinkedTo)
            {
                if (TSharedRef<SGraphPin> * PinWidget = PinToPinWidgetMap.Find(Pin))
                {
                    FLinkedToPinInfo PinInfo;
                    PinInfo.PinName = (*PinWidget)->GetPinObj()->PinName;
                    PinInfo.Node = Cast<UNStoryGraphNode>((*PinWidget)->GetPinObj()->GetOwningNode());
                    LinkedToPinInfoArray.Add(MoveTemp(PinInfo));
                }
            }

            // Now iterate over our lookup table to find the instances of pin widgets that we had previously linked to
            TArray<TSharedRef<SGraphPin>> PinArray;
            for (FLinkedToPinInfo PinInfo : LinkedToPinInfoArray)
                for (UEdGraphPin* Pin : PinInfo.Node->Pins)
                    if ((Pin->PinName == PinInfo.PinName) && (Pin->Direction != GraphPinObj->Direction) && (Pin->LinkedTo.Contains(GraphPinObj)))
                        if (TSharedRef<SGraphPin> * pWidget = PinToPinWidgetMap.Find(FGraphPinHandle(Pin)))
                            PinArray.Add(*pWidget);

            TSharedPtr<FDragDropOperation> DragEvent;
            if (PinArray.Num() > 0)
            {
                DragEvent = SpawnPinDragEvent(OwnerPanelPtr.ToSharedRef(), PinArray);
            }

            // Control-Left clicking will break all existing connections to a pin
            // Note: that for some nodes, this can cause reconstruction. In that case, pins we had previously linked to may now be destroyed. 
            //       So the break MUST come after the SpawnPinDragEvent(), since that acquires handles from PinArray (the pins need to be
            //       around for us to construct valid handles from).
            const UEdGraphSchema* Schema = GraphPinObj->GetSchema();
            Schema->BreakPinLinks(*GraphPinObj, true);

            if (DragEvent.IsValid())
            {
                bIsMovingLinks = true;
                return FReply::Handled().BeginDragDrop(DragEvent.ToSharedRef());
            }
            else
            {
                // Shouldn't get here, but just in case we lose our previous links somehow after breaking them, we'll just skip the drag.
                return FReply::Handled();
            }
        }

        if (!GraphPinObj->bNotConnectable)
        {
            // Start a drag-drop on the pin
            if (ensure(OwnerNodePinned.IsValid()))
            {
                TArray<TSharedRef<SGraphPin>> PinArray;
                PinArray.Add(SharedThis(this));

                return FReply::Handled().BeginDragDrop(SpawnPinDragEvent(OwnerNodePinned->GetOwnerPanel().ToSharedRef(), PinArray));
            }
            else
            {
                return FReply::Unhandled();
            }
        }
    }

    // It's not connectible, but we don't want anything above us to process this left click.
    return FReply::Handled();
}
else
{
    return FReply::Unhandled();
}
}

///////////////////////////////////////////////////////////////////////////
void SStoryGraphPinAdd::Construct(FArguments Args, UEdGraphPin* InPin)
{
    SGraphPinExec::Construct(SGraphPinExec::FArguments(), InPin);
    CachedImg_Pin_BackgroundHovered = CachedImg_Pin_Background;

    auto Content = ChildSlot.GetWidget();
    ChildSlot
        [
            SNew(SLevelOfDetailBranchNode)
            .HighDetail()
        [
            Content
        ]
    .LowDetail()
        [
            SNew(SBox)
        ]
    .UseLowDetailSlot_Lambda([this]()
        {
            auto* Node = Cast<UNStoryGraphNode>(GetPinObj()->GetOwningNode());
            auto&& Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Node->GetBlock()->GetStory());
            return Editor->GetActiveView()->GraphPanel->GetZoomAmount() < SNStoryGraphNode::ICON_VIEW_THRESHOLD;
        })
        ];
}

const FSlateBrush* SStoryGraphPinAdd::GetPinIcon() const
{
    auto* Node = Cast<UNStoryGraphNode>(GraphPinObj->GetOwningNode());
    ENPinWidgetState State = ENPinWidgetState::Default;

    if (IsHovered())
        State = ENPinWidgetState::Hovered;
    else if (GraphPinObj->LinkedTo.Num())
        State = ENPinWidgetState::Active;

    return SNStoryGraphNode::GetAddPinImage(Node->GetNodeTitleColor(), State);
}
