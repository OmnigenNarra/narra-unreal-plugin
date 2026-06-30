#include "StoryGraphSchema.h"
#include "NarraEditorPCH.h"
#include "Framework/MultiBox/MultiBoxBuilder.h"
#include "UObject/UObjectIterator.h"
#include "ScopedTransaction.h"
#include "AssetData.h"
#include "GraphEditorActions.h"
#include "ToolMenu.h"
#include "ToolMenuEntry.h"
#include "Editor/Story/StoryEditor.h"

#include "Runtime/Fact/NarraFact.h"
#include "StoryGraph.h"
#include "Runtime/Narra.h"
#include "Runtime/Story/Blocks/StoryBlock.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"
#include "Runtime/Story/Blocks/Objective/StoryBlock_Objective.h"
#include "Runtime/Story/Blocks/Sound/StoryBlock_Sound.h"
#include "Runtime/Story/Blocks/Trigger/StoryBlock_Trigger.h"
#include "Runtime/Story/Blocks/Condition/StoryBlock_Condition.h"
#include "Nodes/Start/StoryGraphNode_Start.h"
#include "Nodes/Story/StoryGraphNode_Story.h"
#include "Nodes/Objective/StoryGraphNode_Objective.h"
#include "Nodes/Sound/StoryGraphNode_Sound.h"
#include "Nodes/Fact/StoryGraphNode_Fact.h"
#include "Helpers/StoryGraphHelper.h"
#include "Helpers/Sequence/StoryGraphHelper_Sequence.h"
#include "Nodes/CustomStoryGraphNode.h"
#include "Sound/SoundCue.h"
#include "Runtime/Story/Blocks/Reroute/StoryBlock_Reroute.h"
#include "Nodes/Reroute/StoryGraphNode_Reroute.h"

#include "Runtime/Slate/Public/Framework/Application/SlateApplication.h"
#include "UnrealEdGlobals.h"
#include "Editor/UnrealEdEngine.h"
#include "Runtime/Common/RuntimeUtils.h"

#include "UnrealNarraEditor/Editor/Story/Nodes/StoryGraphNode.h"
#include "UnrealNarraEditor/Editor/Story/StoryEditor.h"

#include "EdGraphNode_Comment.h"

// Allowed classes in "Dialogue Mode"
#include "Nodes/DialogueLine/StoryGraphNode_DialogueLine.h"
#include "Nodes/End/StoryGraphNode_End.h"
#include "Nodes/Story/StoryGraphNode_Story.h"
#include "Nodes/Delay/StoryGraphNode_Delay.h"
#include "Nodes/Choice/StoryGraphNode_Choice.h"
#include "Nodes/Choice/StoryGraphNode_ChoiceTimeout.h"
// Sound 
// Reroute

#include "Helpers/Image/StoryGraphHelper_Image.h"
#include "Helpers/StickyNote/StoryGraphHelper_StickyNote.h"

#define LOCTEXT_NAMESPACE "StoryGraphSchema"

FStoryGraphConnectionDrawingPolicy::FStoryGraphConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID, float InZoomFactor, const FSlateRect& InClippingRect, class FSlateWindowElementList& InDrawElements)
	: FConnectionDrawingPolicy(InBackLayerID, InFrontLayerID, InZoomFactor, InClippingRect, InDrawElements)
{
	// Cache off the editor options
	ActiveColor = Settings->TraceAttackColor;
	InactiveColor = Settings->TraceReleaseColor;

	ActiveWireThickness = Settings->TraceAttackWireThickness;
	InactiveWireThickness = Settings->TraceReleaseWireThickness;

	ArrowImage = nullptr;

	CompleteNodeColor = FLinearColor::Green;
	ActiveNodeColor = ActiveColor;
}

bool WasBlockActivatedThroughPin(UNStoryBlock* Block, int32 InPinIdx)
{
    auto Narra = FNarra::GetInstance();

    for (auto&& Link : Block->GetInLinks())
        if (Link.PinIdx == InPinIdx)
            if (auto* FromBlock = GetObjectFromPath<UNStoryBlock>(Link.LinkedBlockPath))
                if (!Narra->GetActiveStoryData()[Block->GetStory()].CompletedBlocks.Contains(FromBlock))
                    return false;

    return true;
}

void FStoryGraphConnectionDrawingPolicy::DetermineWiringStyle(UEdGraphPin* OutputPin, UEdGraphPin* InputPin, /*inout*/ FConnectionParams& Params)
{
	FConnectionDrawingPolicy::DetermineWiringStyle(OutputPin, InputPin, Params);

	if (!InputPin || !OutputPin)
		return;

	FNarra* Narra = FNarra::GetInstance();
	auto* ToBlock = Cast<UNStoryGraphNode>(InputPin->GetOwningNode())->GetBlock();
	auto* FromBlock = Cast<UNStoryGraphNode>(OutputPin->GetOwningNode())->GetBlock();
	static FLinearColor Colors[4] = { FLinearColor::White, FLinearColor(0.12, 0.12, 1.0, 1.0), FLinearColor::Yellow, FLinearColor::Red };
    const FNStoryBlockLink* InLinkPtr = nullptr;

	//****validator 
	for (auto&& Link : ToBlock->GetInLinks())
	{
		if (GetObjectFromPath<UNStoryBlock>(Link.LinkedBlockPath) == FromBlock
			&& (GetPinFromDirIndex(InputPin->GetOwningNode(), Link.PinIdx, EGPD_Input) == InputPin)
			&& (GetPinFromDirIndex(OutputPin->GetOwningNode(), Link.LinkedPinIdx, EGPD_Output) == OutputPin))
		{
			Params.WireColor = Colors[Link.ValidationState];
			Params.WireThickness = Link.ValidationState ? 3.0 : 1.0;
            InLinkPtr = &Link;
            break;
		}
	}

	//****debugger
		
	//if PIE  is active
    if ((!GEditor->bIsSimulatingInEditor && GEditor->PlayWorld == nullptr))
        return;

    if (!Narra->GetActiveStoryData().Contains(ToBlock->GetStory()))
        return;

    auto& ActiveStoryBlocks = Narra->GetActiveStoryData()[ToBlock->GetStory()].ActiveBlocks;
    auto& CompletedStoryBlocks = Narra->GetActiveStoryData()[ToBlock->GetStory()].CompletedBlocks;

	if (CompletedStoryBlocks.Contains(FromBlock))
	{
		GUnrealEd->PlayWorld && GUnrealEd->PlayWorld->bDebugPauseExecution ? bDrawAnimatedBubbles = 0 : bDrawAnimatedBubbles = 1;
		Params.WireThickness = 3.0f;
		Params.bDrawBubbles = true;
			
        bool bCompletedByFromBlock = WasBlockActivatedThroughPin(ToBlock, InLinkPtr->PinIdx);

		if (!CompletedStoryBlocks.Contains(ToBlock) || (CompletedStoryBlocks.Contains(ToBlock) && !bCompletedByFromBlock))
		{
            // Not completed or completed but not by this.
			Params.WireColor = ActiveNodeColor;
		}
		else if (bCompletedByFromBlock)
		{
            // Completed by this.
			Params.WireColor = CompleteNodeColor;
		}
	}
}

void FStoryGraphConnectionDrawingPolicy::DrawConnection(int32 LayerId, const FVector2D& Start, const FVector2D& End, const FConnectionParams& Params)
{
	const FVector2D& P0 = Start;
	const FVector2D& P1 = End;

	const FVector2D SplineTangent = ComputeSplineTangent(P0, P1);
	const FVector2D P0Tangent = (Params.StartDirection == EGPD_Output) ? SplineTangent : -SplineTangent;
	const FVector2D P1Tangent = (Params.EndDirection == EGPD_Input) ? SplineTangent : -SplineTangent;

	if (Settings->bTreatSplinesLikePins)
	{
		// Distance to consider as an overlap
		const float QueryDistanceTriggerThresholdSquared = FMath::Square(Settings->SplineHoverTolerance + Params.WireThickness * 0.5f);

		// Distance to pass the bounding box cull test (may want to expand this later on if we want to do 'closest pin' actions that don't require an exact hit)
		const float QueryDistanceToBoundingBoxSquared = QueryDistanceTriggerThresholdSquared;

		bool bCloseToSpline = false;
		{
			// The curve will include the endpoints but can extend out of a tight bounds because of the tangents
			// P0Tangent coefficient maximizes to 4/27 at a=1/3, and P1Tangent minimizes to -4/27 at a=2/3.
			const float MaximumTangentContribution = 4.0f / 27.0f;
			FBox2D Bounds(ForceInit);

			Bounds += FVector2D(P0);
			Bounds += FVector2D(P0 + MaximumTangentContribution * P0Tangent);
			Bounds += FVector2D(P1);
			Bounds += FVector2D(P1 - MaximumTangentContribution * P1Tangent);

			bCloseToSpline = Bounds.ComputeSquaredDistanceToPoint(LocalMousePosition) < QueryDistanceToBoundingBoxSquared;

			// Draw the bounding box for debugging
#if 0
#define DrawSpaceLine(Point1, Point2, DebugWireColor) {const FVector2D FakeTangent = (Point2 - Point1).GetSafeNormal(); FSlateDrawElement::MakeDrawSpaceSpline(DrawElementsList, LayerId, Point1, FakeTangent, Point2, FakeTangent, ClippingRect, 1.0f, ESlateDrawEffect::None, DebugWireColor); }

			if (bCloseToSpline)
			{
				const FLinearColor BoundsWireColor = bCloseToSpline ? FLinearColor::Green : FLinearColor::White;

				FVector2D TL = Bounds.Min;
				FVector2D BR = Bounds.Max;
				FVector2D TR = FVector2D(Bounds.Max.X, Bounds.Min.Y);
				FVector2D BL = FVector2D(Bounds.Min.X, Bounds.Max.Y);

				DrawSpaceLine(TL, TR, BoundsWireColor);
				DrawSpaceLine(TR, BR, BoundsWireColor);
				DrawSpaceLine(BR, BL, BoundsWireColor);
				DrawSpaceLine(BL, TL, BoundsWireColor);
			}
#endif
		}

		if (bCloseToSpline)
		{
			// Find the closest approach to the spline
			FVector2D ClosestPoint(ForceInit);
			float ClosestDistanceSquared = FLT_MAX;

			const int32 NumStepsToTest = 16;
			const float StepInterval = 1.0f / (float)NumStepsToTest;
			FVector2D Point1 = FMath::CubicInterp(P0, P0Tangent, P1, P1Tangent, 0.0f);
			for (float TestAlpha = 0.0f; TestAlpha < 1.0f; TestAlpha += StepInterval)
			{
				const FVector2D Point2 = FMath::CubicInterp(P0, P0Tangent, P1, P1Tangent, TestAlpha + StepInterval);

				const FVector2D ClosestPointToSegment = FMath::ClosestPointOnSegment2D(LocalMousePosition, Point1, Point2);
				const float DistanceSquared = (LocalMousePosition - ClosestPointToSegment).SizeSquared();

				if (DistanceSquared < ClosestDistanceSquared)
				{
					ClosestDistanceSquared = DistanceSquared;
					ClosestPoint = ClosestPointToSegment;
				}

				Point1 = Point2;
			}

			// Record the overlap
			if (ClosestDistanceSquared < QueryDistanceTriggerThresholdSquared)
			{
				if (ClosestDistanceSquared < SplineOverlapResult.GetDistanceSquared())
				{
					const float SquaredDistToPin1 = (Params.AssociatedPin1 != nullptr) ? (P0 - ClosestPoint).SizeSquared() : FLT_MAX;
					const float SquaredDistToPin2 = (Params.AssociatedPin2 != nullptr) ? (P1 - ClosestPoint).SizeSquared() : FLT_MAX;

					SplineOverlapResult = FGraphSplineOverlapResult(Params.AssociatedPin1, Params.AssociatedPin2, ClosestDistanceSquared, SquaredDistToPin1, SquaredDistToPin2);
				}
			}
		}
	}
	//USE THIS FOR FANCY SPLINES
#if 0
	if (P0.X > P1.X)
	{
		// Loop mode
		float Distance = P0.X - P1.X;
		const FVector2D Offset = { 50.0f + 0.5f * Distance, 250.0f * ZoomFactor };
		const float SplineAsymptoteY = (P0.Y > P1.Y) ? P0.Y + Offset.Y : P0.Y - Offset.Y;
		const auto P0T = P0 + FVector2D(Offset.X, 0);
		const auto P1T = P1 + FVector2D(-Offset.X, 0);

		// From start pin to midpoint
		FSlateDrawElement::MakeCubicBezierSpline(DrawElementsList, LayerId, FPaintGeometry(), P0, P0T, FVector2D(P0T.X, SplineAsymptoteY), FVector2D((P0.X + P1.X)*0.5f, SplineAsymptoteY), Params.WireThickness, ESlateDrawEffect::None, Params.WireColor);
		// From end pin to midpoint
		FSlateDrawElement::MakeCubicBezierSpline(DrawElementsList, LayerId, FPaintGeometry(), P1, P1T, FVector2D(P1T.X, SplineAsymptoteY), FVector2D((P0.X + P1.X)*0.5f, SplineAsymptoteY), Params.WireThickness, ESlateDrawEffect::None, Params.WireColor);
	}
	else
#endif
	{
		// Default mode
		FSlateDrawElement::MakeDrawSpaceSpline(DrawElementsList, LayerId, P0, P0Tangent, P1, P1Tangent, Params.WireThickness, ESlateDrawEffect::None, Params.WireColor);
	}

	if (Params.bDrawBubbles || (MidpointImage != nullptr))
	{
		// This table maps distance along curve to alpha
		FInterpCurve<float> SplineReparamTable;
		const float SplineLength = MakeSplineReparamTable(P0, P0Tangent, P1, P1Tangent, SplineReparamTable);

		// Draw bubbles on the spline
		if (Params.bDrawBubbles)
		{
			const float BubbleSpacing = 64.f * ZoomFactor;
			const float BubbleSpeed = 192.f * ZoomFactor;
			const FVector2D BubbleSize = BubbleImage->ImageSize * ZoomFactor * 0.2f * Params.WireThickness;

			float Time = bDrawAnimatedBubbles ? (FPlatformTime::Seconds() - GStartTime) : 0;
			const float BubbleOffset = FMath::Fmod(Time * BubbleSpeed, BubbleSpacing);
			const int32 NumBubbles = FMath::CeilToInt(SplineLength / BubbleSpacing);
			for (int32 i = 0; i < NumBubbles; ++i)
			{
				const float Distance = ((float)i * BubbleSpacing) + BubbleOffset;
				if (Distance < SplineLength)
				{
					const float Alpha = SplineReparamTable.Eval(Distance, 0.f);
					FVector2D BubblePos = FMath::CubicInterp(P0, P0Tangent, P1, P1Tangent, Alpha);
					BubblePos -= (BubbleSize * 0.5f);

					FSlateDrawElement::MakeBox(
						DrawElementsList,
						LayerId,
						FPaintGeometry(BubblePos, BubbleSize, ZoomFactor),
						BubbleImage,
						ESlateDrawEffect::None,
						Params.WireColor
					);
				}
			}
		}

		// Draw the midpoint image
		if (MidpointImage != nullptr)
		{
			// Determine the spline position for the midpoint
			const float MidpointAlpha = SplineReparamTable.Eval(SplineLength * 0.5f, 0.f);
			const FVector2D Midpoint = FMath::CubicInterp(P0, P0Tangent, P1, P1Tangent, MidpointAlpha);

			// Approximate the slope at the midpoint (to orient the midpoint image to the spline)
			const FVector2D MidpointPlusE = FMath::CubicInterp(P0, P0Tangent, P1, P1Tangent, MidpointAlpha + KINDA_SMALL_NUMBER);
			const FVector2D MidpointMinusE = FMath::CubicInterp(P0, P0Tangent, P1, P1Tangent, MidpointAlpha - KINDA_SMALL_NUMBER);
			const FVector2D SlopeUnnormalized = MidpointPlusE - MidpointMinusE;

			// Draw the arrow
			const FVector2D MidpointDrawPos = Midpoint - MidpointRadius;
			const float AngleInRadians = SlopeUnnormalized.IsNearlyZero() ? 0.0f : FMath::Atan2(SlopeUnnormalized.Y, SlopeUnnormalized.X);

			FSlateDrawElement::MakeRotatedBox(
				DrawElementsList,
				LayerId,
				FPaintGeometry(MidpointDrawPos, MidpointImage->ImageSize * ZoomFactor, ZoomFactor),
				MidpointImage,
				ESlateDrawEffect::None,
				AngleInRadians,
				TOptional<FVector2D>(),
				FSlateDrawElement::RelativeToElement,
				Params.WireColor
			);
		}
	}
}

// Initialize static properties
const FName UNStoryGraphSchema::PC_Exec = TEXT("exec");
const FName UNStoryGraphSchema::PC_CustomExec = TEXT("custom_exec");
const FName UNStoryGraphSchema::PC_ContentExec = TEXT("content_exec");
const FName UNStoryGraphSchema::PC_PhantomAdd = TEXT("phantom_add");
const FName UNStoryGraphSchema::PC_ContentPhantomAdd = TEXT("content_phantom_add");

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// UNStoryGraphSchema

bool UNStoryGraphSchema::ConnectionCausesLoop(const UEdGraphPin* InputPin, const UEdGraphPin* OutputPin) const
{
	return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin EdGraphSchema Interface
void UNStoryGraphSchema::GetGraphContextActions(FGraphContextMenuBuilder& ContextMenuBuilder) const
{
	GetAllStoryNodeActions(ContextMenuBuilder);

	// Get actual cursor position
	FVector2D CursorPosition = FSlateApplication::Get().GetCursorPos();

    auto MakeActionThatCreatesNode = [](int32 ClassIdx)
    {
        auto* DefaultObject = FNStoryEditor::NodeClasses[ClassIdx]->GetDefaultObject<UNStoryGraphNode>();
        FString Name = DefaultObject->GetNodeTitle(ENodeTitleType::MenuTitle).ToString();
        FString Category = DefaultObject->GetCategory();
        FString Description = DefaultObject->GetDesc();
        TSharedPtr<FEdGraphSchemaAction> Action(new FNStoryGraphCreateNodeAction(FText::FromString(Category), FText::FromString(Name), FText::FromString(Description), 0, FNStoryEditor::NodeClasses[ClassIdx], FNStoryEditor::BlockClasses[ClassIdx]));
        return Action;
    };

    auto MakeActionThatCreatesHelper = [](int32 ClassIdx)
    {
        auto* DefaultObject = FNStoryEditor::GraphHelperClasses[ClassIdx]->GetDefaultObject<UNStoryGraphHelper>();
        FString Name = DefaultObject->GetNodeTitle(ENodeTitleType::MenuTitle).ToString();
        FString Category = TEXT("Helper");
        FString Description = DefaultObject->GetDesc();
        TSharedPtr<FEdGraphSchemaAction> Action(new FNStoryGraphCreateHelperAction(FText::FromString(Category), FText::FromString(Name), FText::FromString(Description), 0, FNStoryEditor::GraphHelperClasses[ClassIdx], FNStoryEditor::HelperClasses[ClassIdx]));
        return Action;
    };

    // Load classes lookup tables
    FNStoryEditor::InitClasses();

	// Menu not from a pin, directly right clicked on the graph canvas
	if (!ContextMenuBuilder.SelectedObjects.Num())
	{
		for (int32 i = 0; i < FNStoryEditor::NodeClasses.Num(); ++i)
		{
			if (FNStoryEditor::NodeClasses[i] == UNStoryGraphNode_Start::StaticClass())
				continue;

            if (FNStoryEditor::NodeClasses[i] == UNCustomStoryGraphNode::StaticClass())
                continue;

			// "Dialogue mode"
			static TArray<UClass*> DialogueModeClasses =
			{
				UNStoryGraphNode_DialogueLine::StaticClass(),
				UNStoryGraphNode_End::StaticClass(),
				UNStoryGraphNode_Story::StaticClass(),
				UNStoryGraphNode_Delay::StaticClass(),
				UNStoryGraphNode_Choice::StaticClass(),
				UNStoryGraphNode_ChoiceTimeout::StaticClass(),
				UNStoryGraphNode_Sound::StaticClass(),
				UNStoryGraphNode_Reroute::StaticClass()
			};

			if (DialogueModeClasses.Contains(FNStoryEditor::NodeClasses[i]))
				ContextMenuBuilder.AddAction(MakeActionThatCreatesNode(i));
		}

        for (int32 i = 0; i < FNStoryEditor::GraphHelperClasses.Num(); ++i)
        {
            if (FNStoryEditor::GraphHelperClasses[i] == UNStoryGraphHelper_Sequence::StaticClass())
                continue;

            // "Dialogue mode"
			static TArray<UClass*> DialogueModeHelperClasses =
			{
				UNStoryGraphHelper_Image::StaticClass(),
				UNStoryGraphHelper_StickyNote::StaticClass()
			};

			if (DialogueModeHelperClasses.Contains(FNStoryEditor::GraphHelperClasses[i]))
				ContextMenuBuilder.AddAction(MakeActionThatCreatesHelper(i));
        }
	}

    
}

void UNStoryGraphSchema::GetContextMenuActions(UToolMenu* Menu, UGraphNodeContextMenuContext* Context) const
{
	if (Context->Node)
	{
		// Menu for right clicking on node
		auto&& NodeActionsSection = Menu->AddSection("StoryGraphSchemaNodeActions");
		{
			// This action is handled in UNStoryGraphSchema::BreakNodeLinks, and the action is registered in SGraphEditorImpl (not by us)
			NodeActionsSection.AddMenuEntry(FGraphEditorCommands::Get().BreakNodeLinks);
		}

        auto* StoryPin = const_cast<UEdGraphPin*>(Context->Pin);

        // Branch case OR custom pin
        if (StoryPin && (StoryPin->bAdvancedView || (StoryPin->PinType.PinCategory == PC_CustomExec)))
        {
			NodeActionsSection.AddMenuEntry(TEXT("Remove pin"), FText::FromString(TEXT("Remove pin")), FText(), FSlateIcon(), FExecuteAction::CreateLambda([this, StoryPin]
            {
                FScopedTransaction const Transaction(LOCTEXT("StoryEditRemovePin", "Removed Custom Pin"));
                auto* Node = Cast<UNStoryGraphNode>(StoryPin->GetOwningNode());
                BreakPinLinks(*StoryPin, true);
                Node->OnRemoveCustomPin(StoryPin);
                Node->RemovePin(StoryPin);
                Node->GetGraph()->NotifyGraphChanged();
            }));
        }
	}

	// The rest of the menus are implemented in the each nodes GetContextMenuActions method
	Super::GetContextMenuActions(Menu, Context);
}

void UNStoryGraphSchema::CreateDefaultNodesForGraph(UEdGraph& Graph) const
{
	// This should only be called on empty graphs
	check(Graph.Nodes.Num() == 0);
	UNStoryGraph* StoryGraph = CastChecked<UNStoryGraph>(&Graph);

	// Create, link and position nodes
	StoryGraph->CreateGraphNodesFromStory();

}

FPinConnectionResponse UNStoryGraphSchema::CopyPinLinks(UEdGraphPin& CopyFromPin, UEdGraphPin& CopyToPin, bool bIsIntermediateCopy) const
{
	return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, LOCTEXT("ConnectionMovePinLinks", "Copy Pin Links Not implemented"));
}

const FPinConnectionResponse UNStoryGraphSchema::CanCreateConnection(const UEdGraphPin* PinA, const UEdGraphPin* PinB) const
{
	if (PinA->Direction == PinB->Direction)
		return FPinConnectionResponse(CONNECT_RESPONSE_DISALLOW, TEXT("Both inputs are the same "));

	return FPinConnectionResponse(CONNECT_RESPONSE_MAKE, FText::GetEmpty());
}

bool UNStoryGraphSchema::TryCreateConnection(UEdGraphPin* PinA, UEdGraphPin* PinB) const
{
	if (!PinA || !PinB)
		return false;

    bool bIsLoadingLinks = Cast<UNStoryGraphNode>(PinA->GetOwningNode())->bIsLoadingLinks
        || Cast<UNStoryGraphNode>(PinB->GetOwningNode())->bIsLoadingLinks;

	const FPinConnectionResponse Response = CanCreateConnection(PinA, PinB);
    if (Response.Response != CONNECT_RESPONSE_DISALLOW)
    {
        if (PinA->PinType.PinCategory == PC_PhantomAdd || PinA->PinType.PinCategory == PC_ContentPhantomAdd)
        {
            const FScopedTransaction Transaction(LOCTEXT("StoryEditModifyWidgetAddPin", "Story Editor: Add Pin"), !bIsLoadingLinks);
            PinA->GetOwningNode()->Modify();
            UEdGraphNode::FCreatePinParams Params;
            Params.Index = GetPinIndex(PinA);
            auto* NewPin = Cast<UNStoryGraphNode>(PinA->GetOwningNode())->CreateCustomPin(PinA->Direction, FString(), Params);
            bool Result = TryCreateConnection(NewPin, PinB);
            Cast<UNStoryGraphNode>(NewPin->GetOwningNode())->OnNodeChanged.ExecuteIfBound();
            return Result;
        }

        if (PinB->PinType.PinCategory == PC_PhantomAdd || PinA->PinType.PinCategory == PC_ContentPhantomAdd)
        {
            const FScopedTransaction Transaction(LOCTEXT("StoryEditModifyWidgetAddPin", "Story Editor: Add Pin"), !bIsLoadingLinks);
            PinB->GetOwningNode()->Modify();
            UEdGraphNode::FCreatePinParams Params;
            Params.Index = GetPinIndex(PinB);
            auto* NewPin = Cast<UNStoryGraphNode>(PinB->GetOwningNode())->CreateCustomPin(PinB->Direction, FString(), Params);
            bool Result = TryCreateConnection(PinA, NewPin);
            Cast<UNStoryGraphNode>(NewPin->GetOwningNode())->OnNodeChanged.ExecuteIfBound();
            return Result;
        }
    }
    else if ((PinA == PinB) && (PinA->PinType.PinCategory == PC_PhantomAdd || PinA->PinType.PinCategory == PC_ContentPhantomAdd))
    {
        const FScopedTransaction Transaction(LOCTEXT("StoryEditModifyWidgetAddPin", "Story Editor: Add Pin"), !bIsLoadingLinks);
        PinB->GetOwningNode()->Modify();
        UEdGraphNode::FCreatePinParams Params;
        Params.Index = GetPinIndex(PinB);
        Cast<UNStoryGraphNode>(PinB->GetOwningNode())->CreateCustomPin(PinB->Direction, FString(), Params);
        Cast<UNStoryGraphNode>(PinB->GetOwningNode())->OnNodeChanged.ExecuteIfBound();
    }

	bool bModified = false;

	switch (Response.Response)
	{
	case CONNECT_RESPONSE_MAKE:
		bModified = true;
		break;

	case CONNECT_RESPONSE_BREAK_OTHERS_A:
		PinA->BreakAllPinLinks(true);
		bModified = true;
		break;

	case CONNECT_RESPONSE_BREAK_OTHERS_B:
		PinB->BreakAllPinLinks(true);
		bModified = true;
		break;

	case CONNECT_RESPONSE_BREAK_OTHERS_AB:
		PinA->BreakAllPinLinks(true);
		PinB->BreakAllPinLinks(true);
		bModified = true;
		break;

	case CONNECT_RESPONSE_MAKE_WITH_CONVERSION_NODE:
		bModified = CreateAutomaticConversionNodeAndConnections(PinA, PinB);
		break;
		break;

	case CONNECT_RESPONSE_DISALLOW:
	default:
		break;
	}

#if WITH_EDITOR
    UEdGraph* Graph = PinA->GetOwningNode()->GetGraph();
	if (bModified)
	{
		if (!Cast<UNStoryGraph>(Graph)->bIsLoadingStory)
		{
			PinA->Modify();
			PinB->Modify();
		}

		check(!PinA->bWasTrashed);

		// Make sure we don't already link to it
		if (!PinA->LinkedTo.Contains(PinB))
		{
			// Add to both lists
			PinA->LinkedTo.Add(PinB);
			PinB->LinkedTo.Add(PinA);
		}

		PinA->GetOwningNode()->PinConnectionListChanged(PinA);
		PinB->GetOwningNode()->PinConnectionListChanged(PinB);
	}
#endif	//#if WITH_EDITOR

	return bModified;
}

bool UNStoryGraphSchema::ShouldHidePinDefaultValue(UEdGraphPin* Pin) const
{
	return true;
}

void UNStoryGraphSchema::OnPinConnectionDoubleCicked(UEdGraphPin* PinA, UEdGraphPin* PinB, const FVector2D& GraphPosition) const
{
    const FScopedTransaction Transaction(LOCTEXT("CreateRerouteNodeOnWire", "Create Reroute Node"));

    static const FVector2D NodeSize(40.0f, 30.0f);
    const FVector2D KnotTopLeft = GraphPosition - (NodeSize * 0.5f);

    // Create a new knot
    auto* ParentGraph = Cast<UNStoryGraph>(PinA->GetOwningNode()->GetGraph());
    UEdGraphNode* NewKnot = ParentGraph->CreateNodeInEditor(KnotTopLeft, UNStoryGraphNode_Reroute::StaticClass(), UNStoryBlock_Reroute::StaticClass());

    BreakSinglePinLink(PinA, PinB);
    TryCreateConnection(PinA, NewKnot->Pins[0]);
    TryCreateConnection(PinB, NewKnot->Pins[2]);
}

void UNStoryGraphSchema::BreakNodeLinks(UEdGraphNode& TargetNode) const
{
	// NOTE: The SGraphEditorImpl::BreakNodeLinks that calls this (method) has the transaction declared, so do not make another one here.
	auto* Graph = CastChecked<UNStoryGraph>(TargetNode.GetGraph());
    auto* StoryNode = Cast<UNStoryGraphNode>(&TargetNode);

    if (StoryNode && StoryNode->bIsLoadingLinks)
        return Super::BreakNodeLinks(TargetNode);

    Graph->Modify();
    TargetNode.Modify();
    Graph->GetStory()->Modify();

    Super::BreakNodeLinks(TargetNode);
}

void UNStoryGraphSchema::BreakPinLinks(UEdGraphPin& TargetPin, bool bSendsNodeNotifcation) const
{
	const FScopedTransaction Transaction(LOCTEXT("GraphEd_BreakPinLinks", "Story Editor: Break Pin Links"));
    auto* Node = Cast<UNStoryGraphNode>(TargetPin.GetOwningNode());
    auto* Graph = Cast<UNStoryGraph>(Node->GetGraph());
	UNStory* Story = Graph->GetStory();

	// Mark for undo system
	if (!Graph->bIsLoadingStory && !Node->bIsLoadingLinks)
	{
		verify(Node->Modify());
		verify(Graph->Modify());
		verify(Story->Modify());
	}

	Super::BreakPinLinks(TargetPin, bSendsNodeNotifcation);
}

void UNStoryGraphSchema::BreakSinglePinLink(UEdGraphPin* SourcePin, UEdGraphPin* TargetPin) const
{
	const FScopedTransaction Transaction(LOCTEXT("GraphEd_BreakSinglePinLink", "Story Editor: Break Pin Link"));
	// Modify() is called in BreakLinkTo
	Super::BreakSinglePinLink(SourcePin, TargetPin);
}

template<typename NodeType>
NodeType* CreateNodeForAsset(const FAssetData& Asset, const FVector2D& GraphPosition, UEdGraph* Graph)
{
	FNStoryGraphCreateNodeAction CreateNodeAction;
	CreateNodeAction.BlockClass = FNStoryEditor::GetMatchingBlockClass(NodeType::StaticClass());
	CreateNodeAction.NodeClass = NodeType::StaticClass();

	return Cast<NodeType>(CreateNodeAction.PerformAction(Graph, nullptr, GraphPosition, true));
}

void UNStoryGraphSchema::DroppedAssetsOnGraph(const TArray<FAssetData>& Assets, const FVector2D& GraphPosition, UEdGraph* Graph) const
{
    static const FVector2D Offset(20, 20);
    int32 CurrentAsset = 0;

    UNStoryGraphNode* NewNode = nullptr;

	for (const auto& Asset : Assets)
	{
		if (Asset.GetClass() == UNStory::StaticClass())
		{
            NewNode = CreateNodeForAsset<UNStoryGraphNode_Story>(Asset, GraphPosition + Offset * CurrentAsset++, Graph);
			auto* Block = Cast<UNStoryBlock_Story>(NewNode->GetBlock());
			SetAssetInBlock(Block, Asset);
			Block->SetEditorName(Asset.AssetName.ToString());
            NewNode->ResetOutputPins();
		}
		else if (Asset.GetClass() == UNFact::StaticClass())
		{
            NewNode = CreateNodeForAsset<UNStoryGraphNode_Fact>(Asset, GraphPosition + Offset * CurrentAsset++, Graph);
			auto* Block = Cast<UNStoryBlock_Fact>(NewNode->GetBlock());
			SetAssetInBlock(Block, Asset);
			Block->SetEditorName(TEXT("Set") + Asset.AssetName.ToString());
		}
        else if (Asset.GetClass() == UNObjective::StaticClass())
        {
            NewNode = CreateNodeForAsset<UNStoryGraphNode_Objective>(Asset, GraphPosition + Offset * CurrentAsset++, Graph);
            auto* Block = Cast<UNStoryBlock_Objective>(NewNode->GetBlock());
            SetAssetInBlock(Block, Asset);
            Block->SetEditorName(TEXT("Set ") + Asset.AssetName.ToString());
        }
        else if (Asset.GetClass() == USoundCue::StaticClass())
        {
            NewNode = CreateNodeForAsset<UNStoryGraphNode_Sound>(Asset, GraphPosition + Offset * CurrentAsset++, Graph);
            auto* Block = Cast<UNStoryBlock_Sound>(NewNode->GetBlock());
            SetAssetInBlock(Block, Asset);
            Block->SetEditorName(TEXT("Play ") + Asset.AssetName.ToString());
        }
	}
    
    if (NewNode)
    {
        auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(NewNode->GetBlock()->GetStory());
        Editor->RefreshOutliner();
        Editor->RefreshHierarchy();
    }
}

void UNStoryGraphSchema::GetAssetsGraphHoverMessage(const TArray<FAssetData>& Assets, const UEdGraph* HoverGraph, FString& OutTooltipText, bool& OutOkIcon) const
{
    static const TArray<UClass*> AllowedAssetClasses = { UNStory::StaticClass(), UNFact::StaticClass(), UNObjective::StaticClass(), USoundCue::StaticClass() };

    for (const auto& Asset : Assets)
        if (AllowedAssetClasses.Contains(Asset.GetClass()))
            OutOkIcon = true;
}

// End EdGraphSchema Interface
////////////////////////////////////////////////////////////////////////////////////////////////////////////////

FConnectionDrawingPolicy* UNStoryGraphSchema::CreateConnectionDrawingPolicy(int32 InBackLayerID, int32 InFrontLayerID, float InZoomFactor, const FSlateRect& InClippingRect, class FSlateWindowElementList& InDrawElements, class UEdGraph* InGraphObj) const
{
	return new FStoryGraphConnectionDrawingPolicy(InBackLayerID, InFrontLayerID, InZoomFactor, InClippingRect, InDrawElements);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// Begin own functions
void UNStoryGraphSchema::BreakLinkTo(UEdGraphPin* FromPin, UEdGraphPin* ToPin, bool bSendsNodeNotifcation) const
{
	const FScopedTransaction Transaction(LOCTEXT("GraphEd_BreakPinLink", "Story Editor: Break Pin Link"));
	UEdGraphNode* FromNode = FromPin->GetOwningNode();
	UEdGraphNode* ToNode = ToPin->GetOwningNode();
	auto* Graph = Cast<UNStoryGraph>(FromNode->GetGraph());
	//UNStory* Story = FStoryEditorUtilities::GetStoryForGraph(Graph);

	// Mark for undo system
	if (!Graph->bIsLoadingStory)
	{
		verify(FromNode->Modify());
		verify(ToNode->Modify());
		verify(Graph->Modify());
	}

	// Break
	FromPin->BreakLinkTo(ToPin);

	// Notify
	FromNode->PinConnectionListChanged(FromPin);
	ToNode->PinConnectionListChanged(ToPin);

	if (bSendsNodeNotifcation)
	{
		FromNode->NodeConnectionListChanged();
		ToNode->NodeConnectionListChanged();
	}
}

void UNStoryGraphSchema::GetAllStoryNodeActions(FGraphActionMenuBuilder& ActionMenuBuilder) const
{
	FText ToolTip, MenuDesc;

	// when dragging from an input pin
	if (ActionMenuBuilder.FromPin == nullptr)
	{
		// Just right clicked on the empty graph
		ToolTip = LOCTEXT("NewStoryNodeTooltip", "Adds {Name} to the graph");
		MenuDesc = LOCTEXT("NewStoryNodeMenuDescription", "{Name}");
	}
	else if (ActionMenuBuilder.FromPin->Direction == EGPD_Input)
	{
		// From an input pin
		ToolTip = LOCTEXT("NewStoryNodeTooltip_FromInputPin", "Adds {Name} to the graph as a parent to the current node");
		MenuDesc = LOCTEXT("NewStoryNodeMenuDescription_FromInputPin", "Add {Name} parent");
	}
	else
	{
		// From an output pin
		check(ActionMenuBuilder.FromPin->Direction == EGPD_Output);
		ToolTip = LOCTEXT("NewStoryNodeTooltip_FromOutputPin", "Adds {Name} to the graph as a child to the current node");
		MenuDesc = LOCTEXT("NewStoryNodeMenuDescription_FromOutputPin", "Add {Name} child");
	}

	int32 Grouping = 0;
	FFormatNamedArguments Arguments;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////

FNStoryGraphCreateNodeAction::FNStoryGraphCreateNodeAction(FText InNodeCategory, FText InMenuDesc, FText InToolTip, const int32 InGrouping, UClass* InNodeClass, UClass* InBlockClass, FText InKeywords /*= FText()*/, int32 InSectionID /*= 0*/)
	: FEdGraphSchemaAction(InNodeCategory, InMenuDesc, InToolTip, InGrouping, InKeywords, InSectionID)
	, NodeClass(InNodeClass)
	, BlockClass(InBlockClass)
{
}

UEdGraphNode* FNStoryGraphCreateNodeAction::PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode)
{
	const FScopedTransaction Transaction (LOCTEXT("StoryEditCreateWidget", "Add Node"));
    auto* CastedGraph = Cast<UNStoryGraph>(ParentGraph);

    CastedGraph->Modify();
    CastedGraph->GetStory()->Modify();

	auto* Node = CastedGraph->CreateNodeInEditor(Location, NodeClass, BlockClass);

	if (bSelectNewNode)
		ParentGraph->SelectNodeSet({ Node }, true);

	if (auto* StoryNode = Cast<UNStoryGraphNode>(Node))
	{
        if (FromPin)
            if (FromPin->Direction == EGPD_Output)
                ParentGraph->GetSchema()->TryCreateConnection(FromPin, StoryNode->GetInputPin(Pins::InPhantom));
            else
                if (!ParentGraph->GetSchema()->TryCreateConnection(FromPin, StoryNode->GetOutputPin(Pins::OutDefault)))
                    for (int32 i = 0; i < StoryNode->Pins.Num(); ++i)
                        if (StoryNode->Pins[i]->Direction == EGPD_Input && StoryNode->Pins[i]->PinType.PinCategory == UNStoryGraphSchema::PC_PhantomAdd)
                        {
                            ParentGraph->GetSchema()->TryCreateConnection(FromPin, StoryNode->Pins[i]);
                            break;
                        }
	}
    
    if (auto* CastedNode = Cast<UNStoryGraphNode>(Node))
    {
        auto * Block = CastedNode->GetBlock();
        if (Block)
        {
            auto Editor = FUnrealNarraEditorModule::GetEditor<FNStoryEditor>(Block->GetStory());
            if (Editor)
                Editor->RefreshOutliner();
        }
    }

	return Node;
}

//~ End own functions
////////////////////////////////////////////////////////////////////////////////////////////////////////////////



FNStoryGraphCreateHelperAction::FNStoryGraphCreateHelperAction(FText InNodeCategory, FText InMenuDesc, FText InToolTip, const int32 InGrouping, UClass* InEditorClass, UClass* InRuntimeClass, FText InKeywords /*= FText()*/, int32 InSectionID /*= 0*/)
    : FEdGraphSchemaAction(InNodeCategory, InMenuDesc, InToolTip, InGrouping, InKeywords, InSectionID)
    , EditorClass(InEditorClass)
    , RuntimeClass(InRuntimeClass)
{
}

UEdGraphNode* FNStoryGraphCreateHelperAction::PerformAction(UEdGraph* ParentGraph, UEdGraphPin* FromPin, const FVector2D Location, bool bSelectNewNode)
{
    const FScopedTransaction Transaction(LOCTEXT("StoryEditCreateWidget", "Add Helper"));
    ParentGraph->Modify();

    auto* CastedGraph = Cast<UNStoryGraph>(ParentGraph);
    auto* Node = CastedGraph->CreateNodeInEditor(Location, EditorClass, RuntimeClass);

    if (bSelectNewNode)
        ParentGraph->SelectNodeSet({ Node }, true);

    return Node;
}

#undef LOCTEXT_NAMESPACE
