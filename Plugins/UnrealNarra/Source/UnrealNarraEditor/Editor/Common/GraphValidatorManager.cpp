#include "GraphValidatorManager.h"

#include "Editor/Story/StoryEditor.h"

#include "Editor/Story/StoryGraph.h"
#include "GraphValidator.h"

#include "Kismet2/CompilerResultsLog.h"

#include "Runtime/Story/Blocks/Action/StoryBlock_Action.h"
#include "Runtime/Story/Blocks/Sound/StoryBlock_Sound.h"
#include "Runtime/Story/Blocks/Event/StoryBlock_Event.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_Choice.h"
#include "Runtime/Story/Blocks/Choice/StoryBlock_ChoiceTimeout.h"
#include "Runtime/Story/Blocks/Fact/StoryBlock_Fact.h"
#include "Runtime/Story/Blocks/DialogueLine/StoryBlock_DialogueLine.h"
#include "Runtime/Story/Blocks/Objective/StoryBlock_Objective.h"
#include "Runtime/Story/Blocks/Start/StoryBlock_Start.h"
#include "Runtime/Story/Blocks/Story/StoryBlock_Story.h"
#include "Runtime/Story/Blocks/Trigger/StoryBlock_Trigger.h"
#include "Runtime/Story/Blocks/End/StoryBlock_End.h"
#include "Runtime/Story/Blocks/Condition/StoryBlock_Condition.h"
#include "Runtime/Story/Blocks/Delay/StoryBlock_Delay.h"

#include "Editor/Story/Nodes/Start/StoryGraphNode_Start.h"
#include "Editor/Story/Nodes/End/StoryGraphNode_End.h"
#include "Editor/Story/Nodes/Action/StoryGraphNode_Action.h"
#include "Editor/Story/Nodes/Sound/StoryGraphNode_Sound.h"
#include "Editor/Story/Nodes/Event/StoryGraphNode_Event.h"
#include "Editor/Story/Nodes/Choice/StoryGraphNode_Choice.h"
#include "Editor/Story/Nodes/Choice/StoryGraphNode_ChoiceTimeout.h"
#include "Editor/Story/Nodes/Fact/StoryGraphNode_Fact.h"
#include "Editor/Story/Nodes/DialogueLine/StoryGraphNode_DialogueLine.h"
#include "Editor/Story/Nodes/Objective/StoryGraphNode_Objective.h"
#include "Editor/Story/Nodes/Story/StoryGraphNode_Story.h"
#include "Editor/Story/Nodes/Trigger/StoryGraphNode_Trigger.h"
#include "Editor/Story/Nodes/Condition/StoryGraphNode_Condition.h"
#include "Editor/Story/Nodes/Delay/StoryGraphNode_Delay.h"

#include "Runtime/Engine/Classes/Sound/SoundCue.h"
#include "Runtime/Entity/NarraEntity.h"



/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
NGraphValidatorManager::NGraphValidatorManager()
{

}


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
NGraphValidatorManager::NGraphValidatorManager(FNStoryEditor* SEditor)
{
    StoryEditor = SEditor;
}


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
NGraphValidatorManager::~NGraphValidatorManager()
{

}


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Main function validating story
void NGraphValidatorManager::ValidateStory (UNStory * story, FCompilerResultsLog * logResults)
{
    NGraphValidator GraphValidator (StoryEditor);

    FulfillCleanWidget (story, GraphValidator);

    GraphValidator.ValidateStory (story, logResults);

    /// Show all saved logs
    logResults->SetSourcePath(story->GetPathName());
    for (auto Log : GraphValidator.Logs)
    {
        switch (Log.Type)
        {
        case NGraphValidator::LogMsgType::Note:
            logResults->Note (*Log.Msg);
            break;
        case NGraphValidator::LogMsgType::Warning:
            logResults->Warning (*Log.Msg);
            break;
        case NGraphValidator::LogMsgType::Error:
            logResults->Error (*Log.Msg);
        };
    };

} /// END  ValidateStory()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidatorManager::FulfillCleanWidget (UNStory * story, NGraphValidator & GraphValidator)
{
    UNStoryGraph* Graph = StoryEditor->GetGraphOfStory(story);

    TArray<class UEdGraphNode*> & Nodes = Graph->Nodes;

    /// Get all nodes information (without links)
    for (UEdGraphNode* Node : Nodes)
    {
        NGraphValidator::CleanWidget * CurCleanWidget = new NGraphValidator::CleanWidget();

        UNStoryGraphNode * StoryGraphNode = Cast<UNStoryGraphNode>(Node);
        if (StoryGraphNode)
        {
            UNStoryBlock * StoryBlock = StoryGraphNode->GetBlock();

            CurCleanWidget->Id = Node->GetName();  //Node->GetClass()->GetName();
            CurCleanWidget->WType = GetWidgetType (Node->GetClass());
            CurCleanWidget->B_FName = StoryBlock->GetFName();
            CurCleanWidget->B_Name = StoryBlock->GetName();
            CurCleanWidget->N_FullName = StoryGraphNode->GetFullName();
            CurCleanWidget->Run = GetNodeRun (Node->GetClass());
            CurCleanWidget->N_Title = Node->GetNodeTitle(ENodeTitleType::FullTitle).ToString();
            
            /// Get assets
            ///######################################################################## SOUND
            if (CurCleanWidget->WType == WidgetType::WT_Sound)
            {
                if (StoryBlock->GetAssetRefs().Contains(USoundCue::StaticClass()->GetName()))
                {
                    auto& Assets = StoryBlock->GetAssetRefs()[USoundCue::StaticClass()->GetName()].Refs;
                    //if (Assets.Num() == 0)
                    //    CurCleanWidget->B_AssetsSound.Add ("");
                    for (int32 i = 0; i < Assets.Num(); ++i)
                        if (auto* Asset = GetAssetFromBlock<USoundCue>(StoryBlock, i))
                        { /// Sound asset exist
                            CurCleanWidget->B_AssetsSound.Add (FSoftObjectPath(Asset).ToString());
                        }
                        else
                        { /// Sound asset do not exist
                            CurCleanWidget->B_AssetsSound.Add ("");
                        };
                }
                else
                { /// Sound asset do not exist
                    CurCleanWidget->B_AssetsSound.Add ("");
                };
            }; /// END  Sound
            ///######################################################################## FACT
            if (CurCleanWidget->WType == WidgetType::WT_Fact)
            {
                if (StoryBlock->GetAssetRefs().Contains(UNFact::StaticClass()->GetName()))
                {
                    auto& Assets = StoryBlock->GetAssetRefs()[UNFact::StaticClass()->GetName()].Refs;
                    if (Assets.Num() == 0)
                        CurCleanWidget->B_AssetsFact.Add ("");
                    for (int32 i = 0; i < Assets.Num(); ++i)
                        if (auto* Asset = GetAssetFromBlock<UNFact>(StoryBlock, i))
                        { /// Sound asset exist
                            CurCleanWidget->B_AssetsFact.Add (FSoftObjectPath(Asset).ToString());
                        }
                        else
                        { /// Sound asset do not exist
                            CurCleanWidget->B_AssetsFact.Add ("");
                        };
                }
                else
                { /// Fact asset do not exist
                    CurCleanWidget->B_AssetsFact.Add ("");
                };
            }; /// END  Fact
            ///######################################################################## DIALOGUE LINE
            if (CurCleanWidget->WType == WidgetType::WT_DialogueLine)
            {
                if (StoryBlock->GetAssetRefs().Contains(UNEntity::StaticClass()->GetName()))
                {
                    auto& Assets = StoryBlock->GetAssetRefs()[UNEntity::StaticClass()->GetName()].Refs;
                    if (Assets.Num() == 0)
                        CurCleanWidget->B_AssetsEntity.Add ("");
                    for (int32 i = 0; i < Assets.Num(); ++i)
                        if (auto* Asset = GetAssetFromBlock<UNEntity>(StoryBlock, i))
                        { /// Entity asset exist
                            CurCleanWidget->B_AssetsEntity.Add (FSoftObjectPath(Asset).ToString());
                        }
                        else
                        { /// Sound asset do not exist
                            CurCleanWidget->B_AssetsEntity.Add ("");
                        };
                }
                else
                { /// Fact asset do not exist
                    CurCleanWidget->B_AssetsEntity.Add ("");
                };

                ///#### Meta
                UNStoryBlock_DialogueLine * DLBlock = Cast<UNStoryBlock_DialogueLine>(StoryBlock);
                /// Meta Time
                float ObjTime = DLBlock->GetTime();
                FString ObjTimeStr = FString::Printf (TEXT("%f"), ObjTime);
                CurCleanWidget->Meta["DisplayTime"] = TCHAR_TO_UTF8(*ObjTimeStr);
                /// Meta Text
                FString ObjText = DLBlock->GetText().ToString();
                CurCleanWidget->Meta["Text"] = TCHAR_TO_UTF8(*ObjText);
            }; /// END  DialogueLine
            ///######################################################################## OBJECTIVE
            if (CurCleanWidget->WType == WidgetType::WT_Objective)
            {
                if (StoryBlock->GetAssetRefs().Contains(UNObjective::StaticClass()->GetName()))
                {
                    auto& Assets = StoryBlock->GetAssetRefs()[UNObjective::StaticClass()->GetName()].Refs;
                    if (Assets.Num() == 0)
                        CurCleanWidget->B_AssetsObjective.Add ("");
                    for (int32 i = 0; i < Assets.Num(); ++i)
                        if (auto* Asset = GetAssetFromBlock<UNObjective>(StoryBlock, i))
                        { /// Objective asset exist
                            CurCleanWidget->B_AssetsObjective.Add (FSoftObjectPath(Asset).ToString());
                        }
                        else
                        { /// Objective asset do not exist
                            CurCleanWidget->B_AssetsObjective.Add ("");
                        };
                }
                else
                { /// Objective asset do not exist
                    CurCleanWidget->B_AssetsObjective.Add ("");
                };
            }; /// END  Objective
            ///######################################################################## ACTION
            if (CurCleanWidget->WType == WidgetType::WT_Action)
            {
                UNStoryBlock_Action * ABlock = Cast<UNStoryBlock_Action>(StoryBlock);

                ///##### Action Fields (What is expected in fields)
                TArray<UNActionBase::Params> Fields = ABlock->GetFieldParams();
                for (UNActionBase::Params Field : Fields)
                {
                    NGraphValidator::CleanNarraActionField CurField;
                    CurField.Label = TCHAR_TO_UTF8(*Field.Label);
                    CurField.AssetClass = TCHAR_TO_UTF8(*Field.AssetClass->GetName());
                    CurField.Mandatory = Field.bMandatory;

                    std::vector<std::string> ETypes;
                    for (auto EType : Field.EntityTypes)
                    {
                        FString ETypeStr = EType.Get()->GetName();
                        ETypes.push_back (TCHAR_TO_UTF8(*ETypeStr));
                    };
                    CurField.EntityTypes = ETypes;

                    CurCleanWidget->ActionFields.push_back (CurField);
                };


                ///#### Get Real Assets from this NarraNode
                auto Assets = StoryBlock->GetAssetRefs(); 
                int AssetIdx = 0;
                for (auto Asset : Assets)
                {
                    NGraphValidator::CleanNarraActionField CurField = CurCleanWidget->ActionFields[AssetIdx];   /// Assets and ActionField MUST corresponding one to one
                    //tutaj  jesli CurField ma entity ale assetu nie ma to dodac pusta pozycje w CWidget->EntityTypes

                    FString KeyFStr = Asset.Key;
                    std::vector<std::string> AssetsPaths;
                    for (auto Ref : Asset.Value.Refs)
                    {
                        /// Get Entity
                        if (!Ref.IsNull())
                        {
                            AssetsPaths.push_back (TCHAR_TO_UTF8(*Ref.GetAssetPathName().ToString()));
                        }
                        else
                        {
                            AssetsPaths.push_back ("");
                        };
                    
                        /// Get Entity Types
                        UObject * ObjectEntity = nullptr;
                        if (!Ref.IsNull())
                        {
                            ObjectEntity = Ref.ResolveObject();
                            if (!ObjectEntity)
                            {
                                ObjectEntity = Ref.TryLoad();
                            };
                        }
                        else
                        {
                            /// Add empty array for this Real Entity, because we do not find anything
                            std::vector<std::string> RealEntityTypes;
                            CurCleanWidget->EntityTypes.push_back (RealEntityTypes);
                        };
                        if (ObjectEntity != nullptr)
                        {
                            UNEntity * ObjectEntityCast = Cast<UNEntity>(ObjectEntity);
                            std::vector<std::string> RealEntityTypes;
                            for (auto EType : ObjectEntityCast->EntityTypes)
                            {
                                FString ETypeName = EType.Get()->GetName();
                                RealEntityTypes.push_back (TCHAR_TO_UTF8(*ETypeName));
                            };
                            CurCleanWidget->EntityTypes.push_back (RealEntityTypes);
                        };
                    
                    
                    };
                    CurCleanWidget->B_Assets[TCHAR_TO_UTF8(*KeyFStr)] = AssetsPaths;

                    AssetIdx++;
                };

                ///##### Meta
                /// Meta ActionType
                FString ClassName = ABlock->GetActionType()->GetName();
                CurCleanWidget->Meta["ActionType"] = TCHAR_TO_UTF8(*ClassName);

            }; /// END  Action
            ///######################################################################## TRIGGER
            if (CurCleanWidget->WType == WidgetType::WT_Trigger)
            {
                std::vector<std::string> AssetsPaths;
                if (StoryBlock->GetAssetRefs().Contains(UNFact::StaticClass()->GetName()))
                {
                    auto& Assets = StoryBlock->GetAssetRefs()[UNFact::StaticClass()->GetName()].Refs;
                    if (Assets.Num() == 0)
                        CurCleanWidget->B_AssetsFact.Add ("");
                    for (int32 i = 0; i < Assets.Num(); ++i)
                        if (auto* Asset = GetAssetFromBlock<UNFact>(StoryBlock, i))
                        { /// Fact asset exist
                            CurCleanWidget->B_AssetsFact.Add (FSoftObjectPath(Asset).ToString());
                            AssetsPaths.push_back (TCHAR_TO_UTF8(*FSoftObjectPath(Asset).ToString()));
                        }
                        else
                        { /// Objective asset do not exist
                            CurCleanWidget->B_AssetsFact.Add ("");
                            AssetsPaths.push_back ("");
                        };
                }
                else
                { /// Objective asset do not exist
                    CurCleanWidget->B_AssetsFact.Add ("");
                    AssetsPaths.push_back ("");
                };

                CurCleanWidget->B_Assets["NFact"] = AssetsPaths;

                ///##### Meta
                UNStoryBlock_Trigger * TBlock = Cast<UNStoryBlock_Trigger>(StoryBlock);
                /// Meta "Mode"

                FString TriggerModeStr;
                ENTriggerActivationMode TriggerMode = TBlock->GetActivationMode();
                switch (TriggerMode)
                {
                case ENTriggerActivationMode::OnChange:
                    TriggerModeStr = "OnChange";
                    break;
                case ENTriggerActivationMode::OnDecrease:
                    TriggerModeStr = "OnDecrease";
                    break;
                case ENTriggerActivationMode::OnIncrease:
                    TriggerModeStr = "OnIncrease";
                    break;
                case ENTriggerActivationMode::OnValueReached:
                    TriggerModeStr = "OnValueReached";
                };
                CurCleanWidget->Meta["Mode"] = TCHAR_TO_UTF8(*TriggerModeStr);


            }; /// END  Trigger


            GraphValidator.CleanWidgets.Add (CurCleanWidget);
        };
        ///// TU ZACZAC ????????
                /// if (!GetStoryNode()->GetBlock()->CanHaveComponents())
    }


    /// Get nodes Pins
    for (auto * CWidget : GraphValidator.CleanWidgets)
    {
        /// Find node of this CleanWidget
        UEdGraphNode * WidgetNode = nullptr;
        for (UEdGraphNode* Node : Nodes)
        {
            if (CWidget->Id.Compare(Node->GetName()) == 0)
            {
                WidgetNode = Node;
                break;              /// We assume, name of every node is unique
            };
        };

        if (WidgetNode)
        {
            UNStoryGraphNode * StoryGraphNode = Cast<UNStoryGraphNode>(WidgetNode);
            if (StoryGraphNode)
            {
                UNStoryBlock * WidgetBlock = StoryGraphNode->GetBlock();

                TArray<UEdGraphPin*> AllPins = StoryGraphNode->GetAllPins();
                int Pos = 0;                /// Pin position (every type of pins are mixed)
                for (auto OnePin : AllPins)
                {
                    NGraphValidator::CleanPin * Pin = new NGraphValidator::CleanPin;

                    /// Pin Widget Owner
                    Pin->WidgetOwner = CWidget;

                    /// Pin position
                    Pin->Position = Pos;

                    /// Find direction
                    switch (OnePin->Direction)
                    {
                    case EEdGraphPinDirection::EGPD_Input:
                        Pin->Direction = NGraphValidator::CleanPinDirection::Input;
                        break;
                    case EEdGraphPinDirection::EGPD_Output:
                        Pin->Direction = NGraphValidator::CleanPinDirection::Output;
                        break;
                    default:
                        Pin->Direction = NGraphValidator::CleanPinDirection::Unknown;
                    };

                    /// Find Hidden
                    Pin->Hidden = OnePin->bHidden;

                    /// Find Phantom
                    Pin->Phantom = (OnePin->PinType.PinCategory == UNStoryGraphSchema::PC_PhantomAdd) ? true : false;

                    /// Add this pin to the list
                    CWidget->Pins.Add(Pin);
                    Pos++;
                };

                //                const TArray<FNStoryBlockLink> inLinks = WidgetBlock->GetInLinks();
                //                const TArray<FNStoryBlockLink> outLinks = WidgetBlock->GetOutLinks();
            };
        };

    };

    /// Get nodes Pins Links
    for (auto * CWidget : GraphValidator.CleanWidgets)
    {
        /// Find node of this CleanWidget
        UEdGraphNode * CWidgetNode = nullptr;
        for (UEdGraphNode* Node : Nodes)
        {
            if (CWidget->Id.Compare(Node->GetName()) == 0)
            {
                CWidgetNode = Node;
                break;              /// We assume, name of every node is unique
            };
        };

        if (CWidgetNode)
        {
            int PinPos = 0;
            for (NGraphValidator::CleanPin * Pin : CWidget->Pins)
            {
                /// Find all links from this pin
                int NodePinPos = 0;
                for (UEdGraphPin * NodePin : CWidgetNode->Pins)
                {
                    if (PinPos == NodePinPos)
                    { /// We found corresponding Pin Node and CleanPin (oryginal/oryginal)
                        for (UEdGraphPin * LinkedNodePin : NodePin->LinkedTo)
                        {
                            /// Find corresponding linked pin
                            UEdGraphNode * LinkedNode = LinkedNodePin->GetOwningNode();
                            for (auto * LinkedWidget : GraphValidator.CleanWidgets)
                            {
                                if (LinkedWidget->Id.Compare(LinkedNode->GetName()) == 0)
                                { /// We found corresponding Node (Linked) and Clean Widget (Linked)
                                    int PinOfLinkedNodePos = 0;
                                    for (UEdGraphPin * PinOfLinkedNode : LinkedNode->Pins)
                                    {
                                        if (PinOfLinkedNode == LinkedNodePin)
                                        {
                                            Pin->LinkedTo.Add (LinkedWidget->Pins[PinOfLinkedNodePos]);
                                        };

                                        PinOfLinkedNodePos++;
                                    };
                                };
                            };
                        };
                    };
                    NodePinPos++;
                };

                PinPos++;
            };
        };

    };

    /*
        const TArray<UNStoryBlock*> blocks = story->GetBlocks ();

        for ( UNStoryBlock* block : blocks )
        {
            FName fName = block->GetFName();
            FString editorName = block->GetEditorName();
            FName exportedName = block->GetExporterName();
            const TArray<FNStoryBlockLink> inLinks = block->GetInLinks();
            const TArray<FNStoryBlockLink> outLinks = block->GetOutLinks();
            FString name = block->GetName();
            FString pathName = block->GetPathName();
            FString detailedInfo = block->GetDetailedInfo();
            EObjectFlags flags = block->GetFlags();

        };

        UNStoryGraph* Graph = StoryEditor->GetGraphOfStory(story);

        TArray<class UEdGraphNode*> & Nodes = Graph->Nodes;

        for ( UEdGraphNode* Node : Nodes )
        {
            TArray<UEdGraphPin*> AllPins = Node->GetAllPins();
            FString CName = Node->GetClass()->GetName();
            FString DescriptiveCompiledName = Node->GetDescriptiveCompiledName();
            FString DetailedInfo = Node->GetDetailedInfo();
            EObjectFlags Flags = Node->GetFlags();
            FName FName = Node->GetFName();
            FString FullName = Node->GetFullName();
            //FString FullGroupName = Node->GetFullGroupName(bool bStartWithOuter);
            FString Name = Node->GetName();
            //FText NodeTitle = Node->GetNodeTitle(ENodeTitleType::Type TitleType);
            //UEdGraphPin * PassThoughPin = Node->GetPassThroughPin(const UEdGraphPin * FromPin);
            FString PathName = Node->GetPathName();
            //UEdGraphPin * PinAt = Node->GetPinAt(int32 index);
            //FText PinDisplayName = Node->GetPinDisplayName(const UEdGraphPin * pin);
            //Node->GetPinIndex(const UEdGraphPin * Pin);
            TArray<UEdGraphPin*> Pins = Node->Pins;
        }
    */
} /// END  FulFillCleanWidget()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Return default node Run value
WidgetType NGraphValidatorManager::GetWidgetType (UClass * CheckClass)
{
    WidgetType WType;

    if (CheckClass == UNStoryGraphNode_End::StaticClass())			        WType = WidgetType::WT_End;
    else if (CheckClass == UNStoryGraphNode_Fact::StaticClass())		    WType = WidgetType::WT_Fact;
    else if (CheckClass == UNStoryGraphNode_Objective::StaticClass())	    WType = WidgetType::WT_Objective;
    else if (CheckClass == UNStoryGraphNode_Start::StaticClass())		    WType = WidgetType::WT_Start;
    else if (CheckClass == UNStoryGraphNode_Event::StaticClass())		    WType = WidgetType::WT_Event;
    else if (CheckClass == UNStoryGraphNode_DialogueLine::StaticClass())    WType = WidgetType::WT_DialogueLine;
    else if (CheckClass == UNStoryGraphNode_Sound::StaticClass())           WType = WidgetType::WT_Sound;
    else if (CheckClass == UNStoryGraphNode_Action::StaticClass())		    WType = WidgetType::WT_Action;
    else if (CheckClass == UNStoryGraphNode_Trigger::StaticClass())		    WType = WidgetType::WT_Trigger;
    else if (CheckClass == UNStoryGraphNode_Choice::StaticClass())          WType = WidgetType::WT_Choice;
    else if (CheckClass == UNStoryGraphNode_ChoiceTimeout::StaticClass())   WType = WidgetType::WT_ChoiceTimeout;
    else if (CheckClass == UNStoryGraphNode_Delay::StaticClass())           WType = WidgetType::WT_Delay;
    else if (CheckClass == UNStoryGraphNode_Condition::StaticClass())	    WType = WidgetType::WT_Condition;
    else if (CheckClass == UNStoryGraphNode_Story::StaticClass())		    WType = WidgetType::WT_Story;
    else																    WType = WidgetType::WT_Custom;

    return WType;
} /// END  GetWidgetType()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Return default node Run value
NGraphValidator::NodeRun NGraphValidatorManager::GetNodeRun(UClass * CheckClass)
{
    NGraphValidator::NodeRun Run;

    if (CheckClass == UNStoryGraphNode_End::StaticClass())			        Run = NGraphValidator::NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Fact::StaticClass())		    Run = NGraphValidator::NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Objective::StaticClass())	    Run = NGraphValidator::NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Start::StaticClass())		    Run = NGraphValidator::NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Event::StaticClass())		    Run = NGraphValidator::NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_DialogueLine::StaticClass())    Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Sound::StaticClass())           Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Action::StaticClass())		    Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Trigger::StaticClass())		    Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Choice::StaticClass())          Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_ChoiceTimeout::StaticClass())   Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Delay::StaticClass())           Run = NGraphValidator::NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Condition::StaticClass())	    Run = NGraphValidator::NodeRun::Unknown;
    else if (CheckClass == UNStoryGraphNode_Story::StaticClass())		    Run = NGraphValidator::NodeRun::Unknown;
    else																    Run = NGraphValidator::NodeRun::Unknown;

    return Run;
} /// END  GetNodeRun()



