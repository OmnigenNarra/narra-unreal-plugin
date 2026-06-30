#include "GraphValidator.h"

#include "NarraEditorPCH.h"
#include "Editor/Story/Nodes/StoryGraphNode.h"
#include "Runtime/Story/NarraStory.h"
#include "StoryErrors.h"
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

#include "Runtime/Objective/NarraObjective.h"
#include "Runtime/Story/NarraStory.h"
#include "Runtime/Fact/NarraFact.h"
#include "Runtime/Entity/NarraEntity.h"

#include "Editor/Story/StoryEditor.h"

#include "Runtime/Engine/Classes/Sound/SoundCue.h"


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Constructor
NGraphValidator::NGraphValidator()
{
	ValidateVerbosity = ValidateDebugLevel::Verb3Debug;
    StoryEditor = nullptr;
} /// END  Constructor()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Constructor
NGraphValidator::NGraphValidator (FNStoryEditor* SEditor)
{
    ValidateVerbosity = ValidateDebugLevel::Verb3Debug;
    StoryEditor = SEditor;
} /// END  Constructor()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Destructor
NGraphValidator::~NGraphValidator()
{
} /// END  Destructor()

/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Main function validating story
void NGraphValidator::ValidateStory (UNStory * story, FCompilerResultsLog * logResults)
{
	logResults->SetSourcePath(story->GetPathName());
    logR = logResults;

	ValidateStorySuccessExist (story, logResults);
	ValidateStoryAllPathHaveEnd (story, logResults);

	//	return;

	//	const FString ErrorMessage = FText::Format (LOCTEXT ("PinTypeMismatch_ErrorFmt", "Can't connect pins __ and __: ___"), 1).ToString();
	//	logResults->Error (*ErrorMessage);

	//	const FString WarningMessage = FText::Format (LOCTEXT ("PinTypeMismatch_ErrorFmt", "You can't make coffee thru your game engine..."), 1).ToString ();
	//	logResults->Warning (*WarningMessage);

	//	const FString InfoMessage = FText::Format (LOCTEXT ("someid", "You should programming better..."), 1).ToString ();
	//	logResults->Note (*InfoMessage);

	const TArray<UNStoryBlock*> blocks = story->GetBlocks();

	for (UNStoryBlock* block : blocks)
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

    
    if ( StoryEditor->GetGraphOfStory(story) == nullptr )
        return;

    UNStoryGraph* Graph = StoryEditor->GetGraphOfStory(story);

	TArray<class UEdGraphNode*> & Nodes = Graph->Nodes;

	for (UEdGraphNode* Node : Nodes)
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

	//Results.Error (*LOCTEXT ("KismetCompileError_MalformedParentClasss", "Blueprint @@ has missing or NULL parent class.").ToString (), Blueprint);
} /// END  ValidateStory()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ValidateStory: check one node if have end
///
/// TODO: zwolniæ pamiêæ pointerów !!!!!!
///
/// Dany Node ma HasEnd=true jeœli wszystkie jego Output Piny maj¹ HasEnd=true, w przeciwnym razie ustawiane jest na false
/// Dany Pin ma HasEnd=true jeœli chocia¿ jedna z jego równoleg³ych œcie¿ek ma HasEnd=true
///
/// DirectEnd Node ma true jeœli:
///  - zwyk³y node Instant output pin równolegle ma choæ jeden DirectEnd=true
///  - branch node ma wszystkie output piny z DirectEnd=true
///  * dany pin output jest DirectEnd=true jeœli node jest node jest instant i choæ jedna równoleg³a œcie¿ka jest DirectEnd=true
///
/// directEnd, hasEnd, Connect
NGraphValidator::ValidateNodeReturn NGraphValidator::ValidateNodeHaveEnd (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)	//UEdGraphNode
{
	ValidateNodeReturn Ret;
    Ret.Passing = true;
	Ret.DirectEnd = true;
	//Ret.Finishes = 0;
	Ret.HasEnd = true;
	Ret.Run = NodeRun::Unknown;
	Ret.Node = GNode;
	Ret.OnlyEnd = true;
	//Ret.StateNode = ENValidationState::Valid;
	//Ret.Infos = &FStoryErrors::Valid;

    NodesRet.Add(GNode, Ret);
    WidgetsRet.Add(CWidget, Ret);

	//DIST  UClass * ThisClass = GNode->GetClass();
    Ret.Run = CWidget->Run; //DIST  GetNodeRun (ThisClass);

    Ret.End = NodeEnd::Undetermine;

    bool IsNodeBranch = (CWidget->WType == WidgetType::WT_Condition) ? true : false; //DIST  IsNodeCondition(GNode);

	FString Spaces = "\t";
	for (int i = 0; i < depth; i++) Spaces.Append("\t\t\t");
    FString ThisNodeTitle = CWidget->N_Title;  //DIST  GNode->GetNodeTitle(ENodeTitleType::FullTitle).ToString();

    FString MessageLog;
    if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
    {
        MessageLog = FString::Printf(TEXT("\n%sNote: [%s] Start Validating node"), *Spaces, *ThisNodeTitle);
        //DIST logResults->Note (*MessageLog);
        ToLog (LogMsgType::Note, MessageLog);
    };

	bool ThisNodeHasAnyOutputPin = false;


	TArray<UEdGraphPin*>	AllPins = GNode->GetAllPins();
    TArray<CleanPin*>       CAllPins = CWidget->Pins;
	TArray<bool>			AllPinsHasEnd;						/// every outpu pin can has HasEnd true or false - and Node has HasEnd=true if every pin has too
	TArray<bool>			AllPinsDirectEnd;					/// every output pin can has DirectEnd true or false - and Node has DirectEnd=true if its type is Instant and every pin has DirectEnd=true
	TArray<NodeRun>			AllPinsRun;							/// every output pin can by connected to DirectEnd node or not - with parallel pin path, only one connected to Instant node is enough to set Instant
	int						AllPinsWait = 0;					/// How many pins are wait
	int						AllPinsInstant = 0;					/// How many pins are instant
	TArray<int>				AllPinsConnect;						/// every output pin connection number
	int p = 0;													/// output pin number

//DIST	for (UEdGraphPin * Pin : AllPins)
    for (CleanPin * CPin : CAllPins)
	{
        UEdGraphPin * Pin = AllPins[CPin->Position];        //DIST - to tylko chwilowo, zeby stary kod dzialal

		//DIST  if ( Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden && Pin->PinType.PinCategory != UNStoryGraphSchema::PC_PhantomAdd )
        if ( CPin->Direction == CleanPinDirection::Output && !CPin->Hidden && !CPin->Phantom )
		{

			TArray<ENValidationState> InArray;
			Ret.StateOutPinsOfLines.Add (InArray);
			AllPinsHasEnd.Add(false);
			AllPinsDirectEnd.Add(false);
			AllPinsRun.Add(NodeRun::Unknown);
			AllPinsConnect.Add(0);
			Ret.Finishes.Add(0);
			ThisNodeHasAnyOutputPin = true;
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
            {
                MessageLog = FString::Printf(TEXT("%s Note: [%s] Output PIN %d linked to: "), *Spaces, *ThisNodeTitle, p);
                //DIST logResults->Note (*MessageLog);
                ToLog (LogMsgType::Note, MessageLog);
            };
			TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
            TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;
			//DIST  if (LinkedPins.Num() == 0)
            if (CLinkedPins.Num() == 0)
			{
				AllPinsHasEnd[p] = false;
				AllPinsDirectEnd[p] = false;
				AllPinsConnect[p] = 0;
				AllPinsRun[p] = NodeRun::Unknown;
                if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                {
                    MessageLog = FString::Printf(TEXT("%s  Note: [%s] NO LINKED NODE !!!"), *Spaces, *ThisNodeTitle);
                    //DIST logResults->Note (*MessageLog);
                    ToLog (LogMsgType::Note, MessageLog);
                };
				Ret.Finishes[p] = 0;
			};
			int waitPins = 0;
			int instantPins = 0;

			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            //DIST-INNE  for (CleanPin * CLinkedPin : CLinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
			{
                CleanPin * CLinkedPin = CLinkedPins[CLinkedPinIdx];

                UEdGraphPin * LinkedPin = LinkedPins[CLinkedPinIdx];     //DIST  - to tylko chwilowo, zeby stary kod dzialal

                Ret.StateOutPinsOfLines[p].Add (ENValidationState::Valid);

                UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;

                if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                {
                    //DIST MessageLog = FString::Printf(TEXT("%s  Note: [%s] ...linked to: %s"), *Spaces, *ThisNodeTitle, *OwningNode->GetFName().ToString());
                    MessageLog = FString::Printf(TEXT("%s  Note: [%s] ...linked to: %s"), *Spaces, *ThisNodeTitle, *OwningCWidget->B_FName.ToString());
                    //DIST logResults->Note (*MessageLog);
                    ToLog (LogMsgType::Note, MessageLog);
                };

                ValidateNodeReturn NodeRet;
                //DIST  if ( !NodesRet.Contains(OwningNode) || (NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing) )               /// Loop detection
                if ( !WidgetsRet.Contains(OwningCWidget) || (WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing) )        /// Loop detection
                { /// node is not start validating before
                    NodeRet = ValidateNodeHaveEnd(OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet);
                }
                else
                { /// node is start validating before (but we don't know if it's validated completly)
                    //DIST  NodeRet = NodesRet[OwningNode];
                    NodeRet = WidgetsRet[OwningCWidget];
                };
                if ( NodeRet.Passed )
                if ( NodeRet.DirectEnd ) Ret.Finishes[p]++;
                //if (NodeRet.DirectEnd && Ret.Run == NodeRun::Instant) Ret.DirectEnd = true;
                if ( NodeRet.DirectEnd ) AllPinsDirectEnd[p] = true;
                //OLD Version  if ( NodeRet.HasEnd ) AllPinsHasEnd[p] = true;
                if ( NodeRet.End == NodeEnd::HasEnd || NodeRet.End == NodeEnd::Undetermine ) AllPinsHasEnd[p] = true; //NEW Version
                AllPinsConnect[p]++;
                if ( NodeRet.DirectEnd )		instantPins++;
                if ( !NodeRet.DirectEnd )		waitPins++;
			};
			if (instantPins == AllPinsConnect[p])
			{
				AllPinsRun[p] = NodeRun::Instant;
				AllPinsInstant++;
			}
			else if (waitPins == AllPinsConnect[p])
			{
				AllPinsRun[p] = NodeRun::Wait;
				AllPinsWait++;
			}
			else AllPinsRun[p] = NodeRun::Unknown;

			p++;
		};
	};	/// After this for - var 'p' contain number of output pins

    //OLD Version
	//for (int i = 0; i < p; i++) if (!AllPinsHasEnd[i])		Ret.HasEnd = false;				/// If any output pin has HasEnd=false then all node HasEnd=false, otherwise Node HasEnd=true

    //NEW Version
    /// General behaviour for all nodes:
    /// a) if every output pin has end:                 NodeEnd=HasEnd
    /// b) if none output pin has end:                  NodeEnd=NoEnd
    /// c) if at least one but not every pin has end:   NodeEnd=Undetermine
    int PinHasEndNum = 0;
    for ( int i = 0; i < p; i++ )
        if ( AllPinsHasEnd[i] ) PinHasEndNum++;
    if ( PinHasEndNum == p )
    { /// Every pin has end - so NodeEnd = HasEnd 
        Ret.End = NodeEnd::HasEnd;
    }
    else if ( PinHasEndNum == 0 )
    { /// none pin has end - so NodeEnd = NoEnd
        Ret.End = NodeEnd::NoEnd;
    }
    else if ( PinHasEndNum > 0 && PinHasEndNum < p )
    { /// some pin has end and some not - so NodeEnd = Undetermine
        Ret.End = NodeEnd::Undetermine;
    };
    


	if (IsNodeBranch)
	{
		if (AllPinsWait == p) Ret.Run = NodeRun::Wait;
		else if (AllPinsInstant == p) Ret.Run = NodeRun::Instant;
		else Ret.Run = NodeRun::Unknown;
	};

	if (Ret.Run == NodeRun::Wait) Ret.DirectEnd = false;
	else for (int i = 0; i < p; i++) if (!AllPinsDirectEnd[i])	Ret.DirectEnd = false;

	if (!ThisNodeHasAnyOutputPin)
	{
		//DIST  if (GNode->GetClass() == UNStoryGraphNode_End::StaticClass())
        if (CWidget->WType == WidgetType::WT_End)
		{
			Ret.DirectEnd = true;
			Ret.HasEnd = true;
            Ret.End = NodeEnd::HasEnd; //NEW Version
			//Ret.Finishes = 1;
		};
		/// TUTAJ WMONTOWAÆ OBS£UGÊ W PRZYPADKU NP FAILURE/SUCCESS
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
        {
            MessageLog = FString::Printf(TEXT("%s  Note: [%s] NO OUTPUT PIN !!!"), *Spaces, *ThisNodeTitle);
            //DIST logResults->Note (*MessageLog);
            ToLog (LogMsgType::Note, MessageLog);
        };
	};
	/*
		{ /// Debug
			FString Fins = "";
			for (int i = 0; i < Ret.Finishes.Num(); i++) Fins.Append (FString::Printf(TEXT("[Pin-%d]=%d, "), i, Ret.Finishes[i]));
			FString StNode = "";
			switch (Ret.StateNode)
			{
				case ENValidationState::EndUnreachable:
					StNode = "EndUnreachable";
					break;
				case ENValidationState::Error:
					StNode = "Error";
					break;
				case ENValidationState::Warning:
					StNode = "Warning";
					break;
				case ENValidationState::Valid:
					StNode = "Valid";
			}; /// END  switch (Ret.StateNode)
			FString StPins = "{ ";
			for (int i = 0; i < Ret.StateOutPinLines.Num(); i++)
			{
				FString St = "";
				switch (Ret.StateOutPinLines[i])
				{
				case ENValidationState::EndUnreachable:
					St = "EndUnreachable";
					break;
				case ENValidationState::Error:
					St = "Error";
						break;
				case ENValidationState::Warning:
					St = "Warning";
					break;
				case ENValidationState::Valid:
					St = "Valid";
				}; /// END  switch (Ret.StateNode)
				StPins.Append (FString::Printf(TEXT("[Link-%d]=%s, "), i, *St));
			}; /// END  for i < Ret.StateOutPinLines.Num()
			StPins.Append (" }");
			MessageLog = FString::Printf(TEXT("%sNote: [%s] Finish Validating node:   DirectEnd=%d   HasEnd=%d   StateNode=%s   StPins=%s   %s\n"), *Spaces, *ThisNodeTitle, Ret.DirectEnd, Ret.HasEnd, *StNode, *StPins, *Fins);
			logResults->Note (*MessageLog);
		}; /// END  Debug
	*/
	//static bool aaa = true;
	//aaa = aaa ? false : true;
	//if (aaa)
	//	GNode->SetValidationState(ENValidationState::Error, "This is something bad!!!!!");
	//else
	//	GNode->SetValidationState(ENValidationState::EndUnreachable, "This is something caution!!!!!");

    Ret.Passed = true;
	NodesRet.Add(GNode, Ret);
    WidgetsRet.Add(CWidget, Ret);

	return Ret;
} /// END  ValidateNodeHaveEnd()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Oznacz nody oraz linie
NGraphValidator::ValidateNodeReturn NGraphValidator::ValidateNodeHaveEndSign (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	//DIST ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];
    Ret.Passing = true;

	//GNode->SetValidationState (ENValidationState::Error, "This is something bad!!!!!");

    bool IsNodeBranch = (CWidget->WType == WidgetType::WT_Condition) ? true : false; //DIST   IsNodeCondition(GNode);


	bool ThisNodeHasAnyOutputPin = false;
	bool ThisNodeHasAnyOutputLinkedPin = false;

	TArray<UEdGraphPin*>    AllPins = GNode->GetAllPins();
    TArray<CleanPin*>       CAllPins = CWidget->Pins;
	//	TArray<bool> AllPinsHasEnd;								/// every outpu pin can has HasEnd true or false - and Node has HasEnd=true if every pin has too
	//	TArray<bool> AllPinsDirectEnd;							/// every output pin can has DirectEnd true or false - and Node has DirectEnd=true if its type is Instant and every pin has DirectEnd=true
	//	TArray<NodeRun> AllPinsRun;								/// every output pin can by connected to DirectEnd node or not - with parallel pin path, only one connected to Instant node is enough to set Instant
	//	int					AllPinsWait = 0;					/// How many pins are wait
	//	int					AllPinsInstant = 0;					/// How many pins are instant
	//	TArray<int> AllPinsConnect;								/// every output pin connection number
	int p = 0;												/// output pin number

    //DIST  for (UEdGraphPin * Pin : AllPins)
    for (CleanPin * CPin : CAllPins)
    {
        UEdGraphPin * Pin = AllPins[CPin->Position];        //DIST - to tylko chwilowo, zeby stary kod dzialal

        //DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden)
        if (CPin->Direction == CleanPinDirection::Output && !CPin->Hidden)
		{
			//			AllPinsHasEnd.Add(false);
			//			AllPinsDirectEnd.Add(false);
			//			AllPinsRun.Add(NodeRun::Unknown);
			//			AllPinsConnect.Add(0);
			//			Ret.Finishes.Add(0);
			ThisNodeHasAnyOutputPin = true;
			//			MessageLog = FString::Printf(TEXT("%s Note: [%s] Output PIN %d linked to: "), *Spaces, *ThisNodeTitle, p);
			//			logResults->Note (*MessageLog);
			TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
            TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;
			
            //DIST  if (LinkedPins.Num() == 0)
            if (CLinkedPins.Num() == 0)
			{

				//				AllPinsHasEnd[p] = false;
				//				AllPinsDirectEnd[p] = false;
				//				AllPinsConnect[p] = 0;
				//				AllPinsRun[p] = NodeRun::Unknown;
				//				MessageLog = FString::Printf(TEXT("%s  Note: [%s] NO LINKED NODE !!!"), *Spaces, *ThisNodeTitle);
				//				logResults->Note (*MessageLog);
				//				Ret.Finishes[p] = 0;
			};
			int HasEnds = 0;
			//int DirectEnds = 0;

			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
            {
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];     //DIST  - to tylko chwilowo, zeby stary kod dzialal

                ThisNodeHasAnyOutputLinkedPin = true;
				UNStoryGraphNode *      OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget *           OwningCWidget = CLinkedPin->WidgetOwner;
				//DIST  ValidateNodeReturn      ChildRet = NodesRet[OwningNode];
                ValidateNodeReturn      ChildRet = WidgetsRet[OwningCWidget];
				//OLD Version  if (ChildRet.HasEnd) HasEnds++;
                if ( ChildRet.End != NodeEnd::NoEnd ) HasEnds++; //NEW Version

				//if (ChildRet.DirectEnd) DirectEnds++;

			};
			//if ( (HasEnds < LinkedPins.Num() && HasEnds > 0) || (LinkedPins.Num() == 1 && !ThisRet.OnlyEnd) )
			int lin = 0;	/// Current link number
			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
            {
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];     //DIST  - to tylko chwilowo, zeby stary kod dzialal

				UNStoryGraphNode *      OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget *           OwningCWidget = CLinkedPin->WidgetOwner;
				//DIST  ValidateNodeReturn ChildRet = NodesRet[OwningNode];
                ValidateNodeReturn      ChildRet = WidgetsRet[OwningCWidget];

				//DIST  if (LinkedPins.Num() == 1)
				if (CLinkedPins.Num() == 1)
				{ /// Only one link from this pin, so give this child OnlyEnd same as this node
					ChildRet.OnlyEnd = Ret.OnlyEnd;
				}
				else
				{ /// More than link from this pin, parallel paths detected
					if (HasEnds == 0)
					{
						ChildRet.OnlyEnd = Ret.OnlyEnd;
					}
					else
					{
						if (HasEnds > 1)
						{ /// We have at least two parallel path with HasEnd=true
							ChildRet.OnlyEnd = false;
						}
						else
						{
							if (HasEnds == 1)
							{ /// We have only one path with HasEnd==true
								//OLD Version  if (ChildRet.HasEnd)
                                if (ChildRet.End == NodeEnd::HasEnd || ChildRet.End == NodeEnd::Undetermine) //NEW Version
								{
									ChildRet.OnlyEnd = Ret.OnlyEnd;
								}
								else
								{
									ChildRet.OnlyEnd = false;
								};
							};
						};
					};

				};

				NodesRet[OwningNode] = ChildRet;
                WidgetsRet[OwningCWidget] = ChildRet;


				//OLD Version  if (ChildRet.HasEnd)
                if (ChildRet.End == NodeEnd::HasEnd || ChildRet.End == NodeEnd::Undetermine) //NEW Version
				{
					if ((int)ENValidationState::Valid > (int)Ret.StateOutPinsOfLines[p][lin])
						Ret.StateOutPinsOfLines[p][lin] = ENValidationState::Valid;

                    if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                    {
                        //DIST  FString MessageLog = FString::Printf(TEXT("[%s] A Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *GNode->GetFName().ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                        FString MessageLog = FString::Printf(TEXT("[%s] A Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *CWidget->B_FName.ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                        //DIST logResults->Note (*MessageLog);
                        ToLog (LogMsgType::Note, MessageLog);
                    };

				}
				else
				{ 
					if (ChildRet.OnlyEnd)
					{
						if ((int)ENValidationState::Error > (int)Ret.StateOutPinsOfLines[p][lin])
							Ret.StateOutPinsOfLines[p][lin] = ENValidationState::Error;

                        if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                        {
                            //DIST  FString MessageLog = FString::Printf(TEXT("[%s] B Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *GNode->GetFName().ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                            FString MessageLog = FString::Printf(TEXT("[%s] B Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *CWidget->B_FName.ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                            //DIST logResults->Note (*MessageLog);
                            ToLog (LogMsgType::Note, MessageLog);
                        };

						////////////////////						Ret.Infos.Add (&FStoryErrors::Err_End_LastNodeOnPathWithoutEnd);
					}
					else
					{
						if ((int)ENValidationState::EndUnreachable > (int)Ret.StateOutPinsOfLines[p][lin])
							Ret.StateOutPinsOfLines[p][lin] = ENValidationState::EndUnreachable;

                        if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                        {
                            //DIST  FString MessageLog = FString::Printf(TEXT("[%s] C Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *GNode->GetFName().ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                            FString MessageLog = FString::Printf(TEXT("[%s] C Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *CWidget->B_FName.ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                            //DIST logResults->Note (*MessageLog);
                            ToLog (LogMsgType::Note, MessageLog);
                        };

						////////////////////						Ret.Infos.Add (&FStoryErrors::Unreach_LastNodeOnPathWithoutEnd);
					};
				};

				/*
								if (!ChildRet.HasEnd)
								{
									ChildRet.OnlyEnd = false;
									NodesRet[OwningNode] = ChildRet;
									Ret.StateOutPinsOfLines[p][lin] = ENValidationState::EndUnreachable;
									OwningNode->SetValidationState (ENValidationState::EndUnreachable, "This path doesn't have end !!!!!!");
									UNStoryGraph::SetConnectionValidationState (LinkedPin, Pin, ENValidationState::EndUnreachable);
								}
				*/



				//UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
				//ValidateNodeHaveEndPrints (OwningNode, logResults, depth + 1, NodeRet);
				lin++;
			};
			//			int waitPins = 0;
			//			int instantPins = 0;
			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)		
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
            {
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];     //DIST  - to tylko chwilowo, zeby stary kod dzialal


				UNStoryGraphNode *      OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget *           OwningCWidget = CLinkedPin->WidgetOwner;
                //DIST  ValidateNodeReturn ChildRet = PassedNodes[OwningNode];
                ValidateNodeReturn      ChildRet = WidgetsRet[OwningCWidget];




				//if (!Ret.HasEnd)
				//	OwningNode->SetValidationState (ENValidationState::Error, "This is something bad!!!!!");
				//else
				//	OwningNode->SetValidationState (ENValidationState::Valid, "");


//				MessageLog = FString::Printf(TEXT("%s  Note: [%s] ...linked to: %s"), *Spaces, *ThisNodeTitle, *OwningNode->GetFName().ToString());
//				logResults->Note (*MessageLog);

                ValidateNodeReturn NodeRet;
                //DIST  if (!NodesRet.Contains(OwningNode) || (NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing))               /// Loop detection
                if (!WidgetsRet.Contains(OwningCWidget) || (WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing))               /// Loop detection
                { /// node is not validate before
//DIST                    NodeRet = ValidateNodeHaveEndSign (OwningNode, logResults, depth + 1, NodesRet);
                    NodeRet = ValidateNodeHaveEndSign (OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet);
                }
                else
                {
                    //DIST  NodeRet = NodesRet[OwningNode];
                    NodeRet = WidgetsRet[OwningCWidget];
                };

				//ValidateNodeReturn NodeRet = ValidateNodeHaveEndSign (OwningNode, logResults, depth + 1, NodesRet);
			};

			p++;
		}; /// END  if (Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden)
	};	/// After this for - var 'p' contain number of output pins


    //OLD Version  if (IsNodeBranch && !Ret.HasEnd && !Ret.OnlyEnd)
    if (IsNodeBranch && Ret.End == NodeEnd::NoEnd && !Ret.OnlyEnd) //NEW Version
    { /// Blue path crossing through branch.
        FStoryErrorExtended ErrExt = { &FStoryErrors::Unreach_LastNodeOnPathWithoutEnd, "", "" };
        Ret.Infos.Add(ErrExt);
    }
    //OLD Version  else if (IsNodeBranch && !Ret.HasEnd && Ret.OnlyEnd)
    else if (IsNodeBranch && Ret.End == NodeEnd::NoEnd && Ret.OnlyEnd) //NEW Version
    { /// Red path crossing through branch.
        FStoryErrorExtended ErrExt = { &FStoryErrors::Err_End_LastNodeOnPathWithoutEnd, "", "" };
        Ret.Infos.Add(ErrExt);
    };
    
    /// If this is branch and Run is undetermined so some of output pins are DirectEnds in the same time this is directEnd parallel path
    ///   then show warning 
    bool ShowWarningToThisNode = false;
    if (IsNodeBranch && Ret.Run == NodeRun::Unknown)
    {
        //DIST  for (UEdGraphPin * Pin : AllPins)
        for (CleanPin * CPin : CAllPins)
        {
            UEdGraphPin * Pin = AllPins[CPin->Position];        //DIST - to tylko chwilowo, zeby stary kod dzialal

            //DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Input && !Pin->bHidden)
            if (CPin->Direction == CleanPinDirection::Input && !CPin->Hidden)
            {
                if (ValidateNodeHaveEndCheckIfInputPinIsPartOfDirectParallelPath (Pin, CPin, NodesRet, WidgetsRet, ENValidationState::Warning))
                {
                    ShowWarningToThisNode = true;
                };
            };
        }; /// END  for AllPins
    }; /// END  if (IsNodeBranch && Ret.Run == NodeRun::Unknown)
    if (ShowWarningToThisNode)
    {
        FStoryErrorExtended ErrExt = { &FStoryErrors::War_BranchUndeterminedAndDirectParallel, "", "" };
        Ret.Infos.Add(ErrExt);
    };


	if (ThisNodeHasAnyOutputPin && !ThisNodeHasAnyOutputLinkedPin)
	{
		//OLD Version  if (!Ret.HasEnd && !Ret.OnlyEnd)
        if (Ret.End == NodeEnd::NoEnd && !Ret.OnlyEnd) //NEW Version
		{
			//Ret.StateNode = ENValidationState::EndUnreachable;
			FStoryErrorExtended ErrExt = { &FStoryErrors::Unreach_LastNodeOnPathWithoutEnd, "", "" };
			Ret.Infos.Add (ErrExt);
			//Ret.Infos.Add (&FStoryErrors::Unreach_LastNodeOnPathWithoutEnd);
			//GNode->SetValidationState (ENValidationState::EndUnreachable, "This path doesn't have end !!!!!!");
		};
		//OLD Version  if (!Ret.HasEnd && Ret.OnlyEnd)
		if (Ret.End == NodeEnd::NoEnd && Ret.OnlyEnd) //NEW Version
		{
			//Ret.StateNode = ENValidationState::Error;
			FStoryErrorExtended ErrExt = {&FStoryErrors::Err_End_LastNodeOnPathWithoutEnd, "", ""};
			Ret.Infos.Add (ErrExt);
			//Ret.Infos.Add (&FStoryErrors::Err_End_LastNodeOnPathWithoutEnd);
		};

	};

	NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;

	FStoryErrorExtended ErrExt;
	ErrExt.TipExt = " Problem found in output pins: ";
	bool IsErr = false;
	for (int i = 0; i < Ret.Finishes.Num(); i++)
	{
		if (Ret.Finishes[i] > 0 && Ret.StateOutPinsOfLines[i].Num() > 1)
		{
            //DIST  for (TPair<UNStoryGraphNode*, ValidateNodeReturn> Ret2 : NodesRet) NodesRet[Ret2.Key].Passing2 = false;
            for (TPair<CleanWidget*, ValidateNodeReturn> Ret2 : WidgetsRet) WidgetsRet[Ret2.Key].Passing2 = false;
			ValidateNodeHaveEndColorChildrenLinesPin (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet, ENValidationState::Error, i);
            //DIST  for (TPair<UNStoryGraphNode*, ValidateNodeReturn> Ret2 : NodesRet) NodesRet[Ret2.Key].Passing2 = false;
            for (TPair<CleanWidget*, ValidateNodeReturn> Ret2 : WidgetsRet) WidgetsRet[Ret2.Key].Passing2 = false;
            ValidateNodeHaveEndColorParentsLinesNode (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet, ENValidationState::Error);
			if (IsErr) ErrExt.TipExt.Append (", ");
			IsErr = true;
			ErrExt.TipExt.Append (FString::Printf(TEXT("%d"), i));
		};
	};
	if (IsErr)
	{
		//DIST  Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget];
			ErrExt.LogExt = ErrExt.TipExt;
			ErrExt.Error = &FStoryErrors::Err_Parallel_DirectEndNotAlone;
			Ret.Infos.Add (ErrExt);
			//Ret.Infos.AddUnique (&FStoryErrors::Err_Parallel_DirectEndNotAlone);
		//DIST  NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
	};


    Ret.Passed = true;
	return Ret;
} /// END  ValidateNodeHaveEndSing()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool NGraphValidator::ValidateNodeHaveEndCheckIfInputPinIsPartOfDirectParallelPath (UEdGraphPin * InputPin, CleanPin * CInputPin, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state)
{
    bool ShowWarningToThisNode = false;
    TArray<UEdGraphPin*>    ThisLinkedPins = InputPin->LinkedTo;
    TArray<CleanPin*>       CThisLinkedPins = CInputPin->LinkedTo;

    int p = 0;      /// output pin number
    int lin = 0;    /// Current link number
    //DIST  for (UEdGraphPin * ThisLinkedPin : ThisLinkedPins)
    for (int CThisLinkedPinIdx = 0; CThisLinkedPinIdx < CThisLinkedPins.Num(); CThisLinkedPinIdx++)
    { /// this is output pin connected to branch
        CleanPin *      CThisLinkedPin = CThisLinkedPins[CThisLinkedPinIdx];
        UEdGraphPin *   ThisLinkedPin = ThisLinkedPins[CThisLinkedPinIdx];     //DIST  - to tylko chwilowo, zeby stary kod dzialal

        UNStoryGraphNode *      ParOwningNode = Cast<UNStoryGraphNode>(ThisLinkedPin->GetOwningNode());
        CleanWidget *           ParOwningCWidget = CThisLinkedPin->WidgetOwner;

        //ValidateNodeReturn ThisChildRet = PassedNodes[ParOwningNode];
        //DIST  ValidateNodeReturn & ParRet = NodesRet[ParOwningNode];
        ValidateNodeReturn & ParRet = WidgetsRet[ParOwningCWidget];
        /// check if this pin is parallel
        TArray<UEdGraphPin*>    ThisOutputLinkedPins = ThisLinkedPin->LinkedTo;
        TArray<CleanPin*>       CThisOutputLinkedPins = CThisLinkedPin->LinkedTo;
        //DIST  if (ThisOutputLinkedPins.Num() > 1)
        if (CThisOutputLinkedPins.Num() > 1)
        { /// this pin has parallel paths !!!

            /// Sing path for colouring
            /// Check every links of every output pins of parent - if it connect to this node and has parallel paths, set it state/colour
            TArray<UEdGraphPin*>    Par_AllPins = ParOwningNode->GetAllPins();
            TArray<CleanPin*>       CPar_AllPins = ParOwningCWidget->Pins;
            int Par_p = 0;
            //DIST  for (UEdGraphPin * Par_Pin : Par_AllPins)            
            for (int CPar_PinIdx = 0; CPar_PinIdx < CPar_AllPins.Num(); CPar_PinIdx++)
            { /// this is output pin connected to branch
                CleanPin *      CPar_Pin = CPar_AllPins[CPar_PinIdx];
                UEdGraphPin *   Par_Pin = Par_AllPins[CPar_PinIdx];                     //DIST  - to tylko chwilowo, zeby stary kod dzialal

                //DIST  if (Par_Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Par_Pin->bHidden)
                if (CPar_Pin->Direction == CleanPinDirection::Output && !CPar_Pin->Hidden)
                {
                    TArray<UEdGraphPin*>    Par_LinkedPins = Par_Pin->LinkedTo;
                    TArray<CleanPin*>       CPar_LinkedPins = CPar_Pin->LinkedTo;
                    int Par_lin = 0;
                    //DIST  for (UEdGraphPin * Par_LinkedPin : Par_LinkedPins)      /// Links o output pins of parent - one of them is "InputPin" 
                    for (CleanPin * CPar_LinkedPin : CPar_LinkedPins)      /// Links o output pins of parent - one of them is "InputPin" 
                    {
                        //DIST  if (Par_LinkedPin == InputPin && Par_LinkedPins.Num() > 1)
                        if (CPar_LinkedPin == CInputPin && CPar_LinkedPins.Num() > 1)
                        {
                            if ((int)state > (int)ParRet.StateOutPinsOfLines[Par_p][Par_lin])
                                ParRet.StateOutPinsOfLines[Par_p][Par_lin] = state;
                        };
                        Par_lin++;
                    };
                    Par_p++;
                };
            };

            ShowWarningToThisNode = true;
            //break;
        }
        else
        { /// this pin has not any parallel paths
            if (ParRet.Run == NodeRun::Instant)
            { /// if this node is instant, is important to check next level deep of parallel path

                TArray<UEdGraphPin*>    ThisAllPins = ParOwningNode->GetAllPins();
                TArray<CleanPin*>       CThisAllPins = ParOwningCWidget->Pins;
                //DIST  for (UEdGraphPin * ThisPin : ThisAllPins)
                for (int CThisPinIdx = 0; CThisPinIdx < CThisAllPins.Num(); CThisPinIdx++)
                {
                    CleanPin *      CThisPin = CThisAllPins[CThisPinIdx];
                    UEdGraphPin *   ThisPin = ThisAllPins[CThisPinIdx];

                    //DIST  if (ThisPin->Direction == EEdGraphPinDirection::EGPD_Input && !ThisPin->bHidden)
                    if (CThisPin->Direction == CleanPinDirection::Input && !CThisPin->Hidden)
                    {
                        //DIST  if (ValidateNodeHaveEndCheckIfInputPinIsPartOfDirectParallelPath (ThisPin, NodesRet, state))
                        if (ValidateNodeHaveEndCheckIfInputPinIsPartOfDirectParallelPath (ThisPin, CThisPin, NodesRet, WidgetsRet, state))
                        {
                            ShowWarningToThisNode = true;
                            break;
                        };
                    };
                };

            };
        };
    };

    return ShowWarningToThisNode;
}; /// END  ValidateNodeHaveEndCheckIfInputPinIsPartOfDirectParallelPath()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Pokoloruj wszystkie linie rodziców tego noda na zadany stan/kolor - wszystkie piny wejœciowe
void NGraphValidator::ValidateNodeHaveEndColorParentsLinesNode (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state)
{
    //DIST  if ( !NodesRet.Contains(GNode) ) return;
    if ( !WidgetsRet.Contains(CWidget) ) return;
    //DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
    ValidateNodeReturn & Ret = WidgetsRet[CWidget];
    Ret.Passing2 = true;

	TArray<UEdGraphPin*> AllPins = GNode->GetAllPins();
	TArray<CleanPin*> CAllPins = CWidget->Pins;
	int p = 0;												/// output pin number
	//DIST  for (UEdGraphPin * Pin : AllPins)
    for (int CPinIdx = 0; CPinIdx < CAllPins.Num(); CPinIdx++)
	{
        CleanPin *      CPin = CAllPins[CPinIdx];
        UEdGraphPin *   Pin = AllPins[CPinIdx];

		//DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Input && !Pin->bHidden)
        if (CPin->Direction == CleanPinDirection::Input && CPin->Hidden)
		{
			TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
            TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;

			int lin = 0;	/// Current link number
			//for (UEdGraphPin * LinkedPin : LinkedPins)
			for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
            {
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

				UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;
                //DIST  if ( NodesRet.Contains(OwningNode) ) // DODA£EM TO TYLKO DLATEGO ¯E NIE ZNAJDOWA£ JEDNEGO Z BLOCZKÓW I BY£ CRASH !!!!!!!!!!!!!!!!!!!
                if ( WidgetsRet.Contains(OwningCWidget) ) // DODA£EM TO TYLKO DLATEGO ¯E NIE ZNAJDOWA£ JEDNEGO Z BLOCZKÓW I BY£ CRASH !!!!!!!!!!!!!!!!!!!
                {
                    //DIST  ValidateNodeReturn ParentRet = NodesRet[OwningNode];
                    ValidateNodeReturn ParentRet = WidgetsRet[OwningCWidget];

                    /// Check every links of every output pins of parent - if it connect to this node, set it state/colour
                    TArray<UEdGraphPin*> Par_AllPins = OwningNode->GetAllPins();
                    TArray<CleanPin*> CPar_AllPins = OwningCWidget->Pins;
                    int Par_p = 0;
                    //for ( UEdGraphPin * Par_Pin : Par_AllPins )
                    for ( int CPar_PinIdx = 0; CPar_PinIdx < CPar_AllPins.Num(); CPar_PinIdx++ )
                    {
                        CleanPin *      CPar_Pin = CPar_AllPins[CPar_PinIdx];
                        UEdGraphPin *   Par_Pin = Par_AllPins[CPar_PinIdx];

                        //DIST  if ( Par_Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Par_Pin->bHidden )
                        if ( CPar_Pin->Direction == CleanPinDirection::Output && !CPar_Pin->Hidden )
                        {
                            TArray<UEdGraphPin*> Par_LinkedPins = Par_Pin->LinkedTo;
                            TArray<CleanPin*> CPar_LinkedPins = CPar_Pin->LinkedTo;
                            int Par_lin = 0;
                            //DIST  for ( UEdGraphPin * Par_LinkedPin : Par_LinkedPins )
                            for ( int CPar_LinkedPinIdx = 0; CPar_LinkedPinIdx < CPar_LinkedPins.Num(); CPar_LinkedPinIdx++ )
                            {
                                CleanPin *      CPar_LinkedPin = CPar_LinkedPins[CPar_LinkedPinIdx];
                                UEdGraphPin *   Par_LinkedPin = Par_LinkedPins[CPar_LinkedPinIdx];

                                UNStoryGraphNode * Par_OwningNode = Cast<UNStoryGraphNode> (Par_LinkedPin->GetOwningNode());
                                CleanWidget * Par_OwningCWidget = CPar_LinkedPin->WidgetOwner;
                                //DIST  ValidateNodeReturn & Par_ChildRet = NodesRet[Par_OwningNode];
                                ValidateNodeReturn & Par_ChildRet = WidgetsRet[Par_OwningCWidget];

                                //DIST  if ( Par_OwningNode == GNode )
                                if ( Par_OwningCWidget == CWidget )
                                { /// This is link to this node
                                    if ( (int)state > (int)ParentRet.StateOutPinsOfLines[Par_p][Par_lin] )
                                        ParentRet.StateOutPinsOfLines[Par_p][Par_lin] = state;
                                };
                                NodesRet[OwningNode] = ParentRet;
                                WidgetsRet[OwningCWidget] = ParentRet;

                                Par_lin++;
                            };
                            Par_p++;
                        };
                    };

                }; // to doda³em tylko dlatego ¿e mia³em crash'a
				lin++;
			};

			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
			{
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

				UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;

                ValidateNodeReturn NodeRet;
                //DIST  if (!NodesRet.Contains(OwningNode) || (NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing2))               /// Loop detection
                if (!WidgetsRet.Contains(OwningCWidget) || (WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing2))               /// Loop detection
                { /// node is not validate before
                    ValidateNodeHaveEndColorParentsLinesNode(OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet, state);
                }
                else
                {
                };

				//ValidateNodeHaveEndColorParentsLinesNode (OwningNode, logResults, depth + 1, NodesRet, state);
			};

			p++;
		};
	};	/// After this for - var 'p' contain number of output pins

} /// END  ValidateNodeHaveEndColorParentsLinesNode()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Pokoloruj wszystkie linie dzieci tego noda na zadany stan/kolor - wszystkie piny wyjœciowe
void NGraphValidator::ValidateNodeHaveEndColorChildrenLinesNode (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state)
{
	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];
    Ret.Passing3 = true; 

	TArray<UEdGraphPin*> AllPins = GNode->GetAllPins();
    TArray<CleanPin*> CAllPins = CWidget->Pins;
	int p = 0;												/// output pin number
	//DIST  for (UEdGraphPin * Pin : AllPins)
    for (int CPinIdx = 0; CPinIdx < CAllPins.Num(); CPinIdx++)
	{
        CleanPin *      CPin = CAllPins[CPinIdx];
        UEdGraphPin *   Pin = AllPins[CPinIdx];

		//DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden)
        if (CPin->Direction == CleanPinDirection::Output && !CPin->Hidden)
		{
			TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
            TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;

			int lin = 0;	/// Current link number
			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
			{
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

				if ((int)state > (int)Ret.StateOutPinsOfLines[p][lin])
					Ret.StateOutPinsOfLines[p][lin] = state;

                if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                {
                    //DIST  FString MessageLog = FString::Printf(TEXT("[%s] Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *GNode->GetFName().ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                    FString MessageLog = FString::Printf(TEXT("[%s] Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *CWidget->B_FName.ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                    //DIST logResults->Note (*MessageLog);
                    ToLog (LogMsgType::Note, MessageLog);
                };

				lin++;
			};

			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
            {
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

				UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;
				//DIST  ValidateNodeReturn ChildRet = PassedNodes[OwningNode];
				ValidateNodeReturn ChildRet = PassedWidgets[OwningCWidget];


                //ValidateNodeReturn NodeRet;
                //DIST  if ( NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing3 )               /// Loop detection
                if ( WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing3 )               /// Loop detection
                { /// node is not validate before - in this function only!!!
                    ValidateNodeHaveEndColorChildrenLinesNode (OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet, state);
                }
                else
                { /// here maybe I can write messago loop exist/detected
                };


			};

			p++;
		};
	};	/// After this for - var 'p' contain number of output pins

    return;
} /// END  ValidateNodeHaveEndColorChildrenLinesNode()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Pokoloruj wszystkie linie dzieci tego noda na zadany stan/kolor - tylko linie wychodz¹ce z konkretnego pina wyjœciowego
NGraphValidator::ValidateNodeReturn NGraphValidator::ValidateNodeHaveEndColorChildrenLinesPin (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state, int32 PinNr)
{ 
	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];
    Ret.Passing2 = true;

	TArray<UEdGraphPin*> AllPins = GNode->GetAllPins();
    TArray<CleanPin*> CAllPins = CWidget->Pins;
	int p = 0;												/// output pin number
	//DIST  for (UEdGraphPin * Pin : AllPins)
    for (int CPinIdx = 0; CPinIdx < CAllPins.Num(); CPinIdx++)
	{
        CleanPin *      CPin = CAllPins[CPinIdx];
        UEdGraphPin *   Pin = AllPins[CPinIdx];

		//DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden)
        if (CPin->Direction == CleanPinDirection::Output && !CPin->Hidden)
		{
			if (p == PinNr)
			{
				TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
                TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;

				int lin = 0;	/// Current link number
				//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
                for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
				{
                    CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                    UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

					if ((int)state > (int)Ret.StateOutPinsOfLines[p][lin])
						Ret.StateOutPinsOfLines[p][lin] = state;

                    if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                    {
                        //DIST  FString MessageLog = FString::Printf(TEXT("[%s] PIN Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *GNode->GetFName().ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                        FString MessageLog = FString::Printf(TEXT("[%s] PIN Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *CWidget->B_FName.ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
                        //DIST logResults->Note (*MessageLog);
                        ToLog (LogMsgType::Note, MessageLog);
                    };

					lin++;
				};

				//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
                for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
				{
                    CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                    UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

					UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                    CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;
					//DIST  ValidateNodeReturn ChildRet = PassedNodes[OwningNode];
					ValidateNodeReturn ChildRet = PassedWidgets[OwningCWidget];

                    ValidateNodeReturn NodeRet;
                    //DIST  if (!NodesRet.Contains(OwningNode) || (NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing2))               /// Loop detection
                    if (!WidgetsRet.Contains(OwningCWidget) || (WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing2))         /// Loop detection
                    { /// node is not validate before
                        //DIST  for ( TPair<UNStoryGraphNode*, ValidateNodeReturn> Ret2 : NodesRet ) NodesRet[Ret2.Key].Passing3 = false;
                        for ( TPair<CleanWidget*, ValidateNodeReturn> Ret2 : WidgetsRet ) WidgetsRet[Ret2.Key].Passing3 = false;
                        ValidateNodeHaveEndColorChildrenLinesNode(OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet, state);
                    }
                    else
                    {
                    };

					//ValidateNodeHaveEndColorChildrenLinesNode (OwningNode, logResults, depth + 1, NodesRet, state);
				};
			};
			p++;
		};
	};	/// After this for - var 'p' contain number of output pins

	NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;

	return Ret;
} /// END  ValidateNodeHaveEndColorChildrenLinesPin()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Wypisz oznaczenia nodów oraz pokoloruj linie
NGraphValidator::ValidateNodeReturn NGraphValidator::ValidateNodeHaveEndPrints (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];
    Ret.Passing = true;

     
	FString MessageLog = "";
	FString Spaces = "\t";
	for (int i = 0; i < depth; i++) Spaces.Append("\t\t\t");
	//DIST  FString ThisNodeTitle = GNode->GetNodeTitle(ENodeTitleType::FullTitle).ToString();
    FString ThisNodeTitle = CWidget->N_Title;


	//	bool ThisNodeHasAnyOutputPin = false;
	//	bool ThisNodeHasAnyOutputLinkedPin = false;

	TArray<UEdGraphPin*> AllPins = GNode->GetAllPins();
    TArray<CleanPin*> CAllPins = CWidget->Pins;
	int OutputPinIdx = 0;
	//DIST  for (UEdGraphPin * Pin : AllPins)
    for (int CPinIdx = 0; CPinIdx < CAllPins.Num(); CPinIdx++)
	{
        CleanPin * CPin = CAllPins[CPinIdx];
        UEdGraphPin * Pin = AllPins[CPinIdx];

		//DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden)
		if (CPin->Direction == CleanPinDirection::Output && !CPin->Hidden)
		{
			//			AllPinsHasEnd.Add(false);
			//			AllPinsDirectEnd.Add(false);
			//			AllPinsRun.Add(NodeRun::Unknown);
			//			AllPinsConnect.Add(0);
			//			Ret.Finishes.Add(0);
//			ThisNodeHasAnyOutputPin = true;
			//			MessageLog = FString::Printf(TEXT("%s Note: [%s] Output PIN %d linked to: "), *Spaces, *ThisNodeTitle, p);
			//			logResults->Note (*MessageLog);
			TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
            TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;
			//DIST  if (LinkedPins.Num() == 0)
            if (CLinkedPins.Num() == 0)
			{

				//				AllPinsHasEnd[p] = false;
				//				AllPinsDirectEnd[p] = false;
				//				AllPinsConnect[p] = 0;
				//				AllPinsRun[p] = NodeRun::Unknown;
				//				MessageLog = FString::Printf(TEXT("%s  Note: [%s] NO LINKED NODE !!!"), *Spaces, *ThisNodeTitle);
				//				logResults->Note (*MessageLog);
				//				Ret.Finishes[p] = 0;
			};
			//			int HasEnds = 0;
			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
			//DIST  {
				//				ThisNodeHasAnyOutputLinkedPin = true;
				//				UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
				//				ValidateNodeReturn ChildRet = NodesRet[OwningNode];
				//				if (ChildRet.HasEnd) HasEnds++;

			//DIST  };
			//if ( (HasEnds < LinkedPins.Num() && HasEnds > 0) || (LinkedPins.Num() == 1 && !ThisRet.OnlyEnd) )
			//if (  )
			{
				int lin = 0;	/// Current link number 
				//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
                for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
				{
                    CleanPin * CLinkedPin = CLinkedPins[CLinkedPinIdx];
                    UEdGraphPin * LinkedPin = LinkedPins[CLinkedPinIdx];

					//					UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
					//					ValidateNodeReturn ChildRet = NodesRet[OwningNode];
					//					if (!ChildRet.HasEnd)
					//					{
					//						ChildRet.OnlyEnd = false;
					//						NodesRet[OwningNode] = ChildRet;
					//						//OwningNode->SetValidationState (ENValidationState::EndUnreachable, "This path doesn't have end !!!!!!");

											////////////////UNStoryGraph::SetConnectionValidationState (LinkedPin, Pin, Ret.StateOutPinLines[lin]);
					UNStoryGraph::SetConnectionValidationState (LinkedPin, Pin, Ret.StateOutPinsOfLines[OutputPinIdx][lin]);

                    if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
                    {
                        //DIST  FString InPinStr = LinkedPin->GetOwningNode()->GetNodeTitle(ENodeTitleType::FullTitle).ToString();
                        FString InPinStr = CLinkedPin->WidgetOwner->N_Title;
                        //DIST  FString OutPinStr = Pin->GetOwningNode()->GetNodeTitle(ENodeTitleType::FullTitle).ToString();
                        FString OutPinStr = CPin->WidgetOwner->N_Title;
                        MessageLog = FString::Printf(TEXT("%sNote: [%s] Colouring Link[%d]:   State=%d   In=%s   Out=%s\n"), *Spaces, *ThisNodeTitle, lin, (int)Ret.StateOutPinsOfLines[OutputPinIdx][lin], *InPinStr, *OutPinStr);
                        //DIST logResults->Note (*MessageLog);
                        ToLog (LogMsgType::Note, MessageLog);
                    };
					//					}

										//UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
										//ValidateNodeHaveEndPrints (OwningNode, logResults, depth + 1, NodeRet);
					lin++;
				};
			};
			//			int waitPins = 0;
			//			int instantPins = 0;
			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
			{
                CleanPin * CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin * LinkedPin = LinkedPins[CLinkedPinIdx];

				UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;
				//				ValidateNodeReturn ChildRet = PassedNodes[OwningNode];



								//if (!Ret.HasEnd)
								//	OwningNode->SetValidationState (ENValidationState::Error, "This is something bad!!!!!");
								//else
								//	OwningNode->SetValidationState (ENValidationState::Valid, "");


				//				MessageLog = FString::Printf(TEXT("%s  Note: [%s] ...linked to: %s"), *Spaces, *ThisNodeTitle, *OwningNode->GetFName().ToString());
				//				logResults->Note (*MessageLog);

                ValidateNodeReturn NodeRet;
                //DIST  if (!NodesRet.Contains(OwningNode) || (NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing))               /// Loop detection
                if (!WidgetsRet.Contains(OwningCWidget) || (WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing))               /// Loop detection
                { /// node is not validate before
                    //DIST  NodeRet = ValidateNodeHaveEndPrints (OwningNode, logResults, depth + 1, NodesRet);
                    NodeRet = ValidateNodeHaveEndPrints (OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet);
                }
                else
                {
                    //DIST NodeRet = NodesRet[OwningNode];
                    NodeRet = WidgetsRet[OwningCWidget];
                };

				//ValidateNodeReturn NodeRet = ValidateNodeHaveEndPrints (OwningNode, logResults, depth + 1, NodesRet);
			};

            OutputPinIdx++;
		};
	};	/// After this for - var 'p' contain number of output pins


//	if (ThisNodeHasAnyOutputPin && !ThisNodeHasAnyOutputLinkedPin)
//	{
//		if (!ThisRet.HasEnd && !ThisRet.OnlyEnd)
//		{
//			GNode->SetValidationState (ENValidationState::EndUnreachable, "This path doesn't have end !!!!!!");
//		};
//	};


	/// Setup this node Error State and ToolTip
	FString Tips = "\n";
	ENValidationState State = ENValidationState::Valid;
	for (FStoryErrorExtended Info : Ret.Infos)
	{
        if ( Tips != "" )
            Tips.Append ("\n");
        
        FString St = "";
		FString Log = "";
		switch (Info.Error->State)
		{ 
		case ENValidationState::EndUnreachable:
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
            {
                St = "End Unreachable: ";
                Log = Info.Error->Log;
                Log.Append (Info.LogExt);
                MessageLog = FString::Printf(TEXT("%s%s\n"), *St, *Log);
                //DIST logResults->Note (*MessageLog);
                ToLog (LogMsgType::Note, MessageLog);
            };
			break;
		case ENValidationState::Error:
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
            {
                St = "Error: ";
                Log = Info.Error->Log;
                Log.Append (Info.LogExt);
                MessageLog = FString::Printf(TEXT("%s%s\n"), *St, *Log);
                //DIST logResults->Error (*MessageLog);
                ToLog (LogMsgType::Error, MessageLog);
            };
			break;
		case ENValidationState::Warning:
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
            {
                St = "Warning: ";
                Log = Info.Error->Log;
                Log.Append (Info.LogExt);
                MessageLog = FString::Printf(TEXT("%s%s\n"), *St, *Log);
                //DIST logResults->Warning (*MessageLog);
                ToLog (LogMsgType::Warning, MessageLog);
            };
			break;
		case ENValidationState::Valid:
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
            {
                St = "Valid: ";
                Log = Info.Error->Log;
                Log.Append (Info.LogExt);
                MessageLog = FString::Printf(TEXT("%s%s\n"), *St, *Log);
                //DIST logResults->Note (*MessageLog);
                ToLog (LogMsgType::Note, MessageLog);
            };
		}; /// END  switch (Info->State)
		
		if (Info.Error->Tip != "" || Info.TipExt != "")
			Tips.Append (St);
		Tips.Append (Info.Error->Tip);
		Tips.Append (Info.TipExt);
		if ((int)Info.Error->State > (int)State) State = Info.Error->State;
	};
	GNode->SetValidationState (State, Tips);    //DISTDIST


	{ /// Debug
		FString Fins = "";
		FString StPins = "";
		for (int p = 0; p < Ret.Finishes.Num(); p++)
		{
			Fins.Append (FString::Printf(TEXT("[Pin-%d]=%d, "), p, Ret.Finishes[p]));

			StPins.Append ("{ ");
			for (int i = 0; i < Ret.StateOutPinsOfLines[p].Num(); i++)
			{
				FString St = "";
				switch (Ret.StateOutPinsOfLines[p][i])
				{
				case ENValidationState::EndUnreachable:
					St = "EndUnreachable";
					break;
				case ENValidationState::Error:
					St = "Error";
					break;
				case ENValidationState::Warning:
					St = "Warning";
					break;
				case ENValidationState::Valid:
					St = "Valid";
				}; /// END  switch (Ret.StateNode)
				StPins.Append (FString::Printf(TEXT("[Pin-%d, Link-%d]=%s, "), p, i, *St));
			}; /// END  for i < Ret.StateOutPinLines.Num()
			StPins.Append (" }");

		}; /// END  for p < Ret.Finishes.Num()

		FString StNode = "";
		switch (State)
		{
		case ENValidationState::EndUnreachable:
			StNode = "EndUnreachable";
			break;
		case ENValidationState::Error:
			StNode = "Error";
			break;
		case ENValidationState::Warning:
			StNode = "Warning";
			break;
		case ENValidationState::Valid:
			StNode = "Valid";
		}; /// END  switch (Ret.StateNode)
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
        {
            MessageLog = FString::Printf(TEXT("%sNote: [%s] Finish Validating node:   DirectEnd=%d   HasEnd=%d   OnlyEnd=%d   StateNode=%s   StPins=%s   %s\n"), *Spaces, *ThisNodeTitle, Ret.DirectEnd, Ret.HasEnd, Ret.OnlyEnd, *StNode, *StPins, *Fins);
            //DIST logResults->Note (*MessageLog);
            ToLog (LogMsgType::Note, MessageLog);
        };

        if ( ValidateVerbosity >= ValidateDebugLevel::Verb3Debug )
        {
            ///##### Add debug tips
            FString RRun;
            switch ( Ret.Run )
            {
            case NodeRun::Instant:
                RRun = "Instant";
                break;
            case NodeRun::Wait:
                RRun = "Wait";
                break;
            case NodeRun::Unknown:
                RRun = "Unknown";
            };
            FString Fin = "";
            for ( int j = 0; j < Ret.Finishes.Num(); j++ )
            {
                if ( j > 0 ) Fin.Append (",");
                Fin.AppendInt (Ret.Finishes[j]);
            };
            FString DTip = FString::Printf(TEXT("DEBUG: HasEnd=%d; DirectEnd=%d; OnlyEnd=%d; Run=%s; End=%d; Finishes=%s"), Ret.HasEnd, Ret.DirectEnd, Ret.OnlyEnd, *RRun, (int)Ret.End, *Fin);
            Tips.Append ("\n");
            Tips.Append (DTip);
            GNode->SetValidationState (State, Tips);    //DISTDIST
        };

	}; /// END  Debug


	return Ret;
} /// END  ValidateNodeHaveEndPrints()



/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ValidateStory: check if every path have end (success of failed node)
void NGraphValidator::ValidateStoryAllPathHaveEnd (UNStory * story, FCompilerResultsLog * logResults)
{
	const TArray<UNStoryBlock*> Blocks = story->GetBlocks();
	//UClass * NodeClassStart = UNStoryBlock_Start::StaticClass();

	// Find the start block
	UNStoryBlock_Start * BStart = nullptr;
	story->GetBlocks().FindItemByClass<UNStoryBlock_Start>(&BStart);
	const TArray<FNStoryBlockLink> BStartOutLinks = BStart->GetOutLinks();


    UNStoryGraph *                      Graph = StoryEditor->GetGraphOfStory(story);
	TArray<class UEdGraphNode*> &		Nodes = Graph->Nodes;

	UNStoryGraphNode_Start *			NStart = nullptr;
	Graph->Nodes.FindItemByClass<UNStoryGraphNode_Start>(&NStart);


    CleanWidget *             CW_Start = nullptr;
    for (auto& CWidget : CleanWidgets)
    {
        if (CWidget->WType == WidgetType::WT_Start)
        {
            CW_Start = CWidget;
            break;                  /// We assume to have only one (!) start node. If this change in the future, we need to modify this code
        };
    };

	//UNStory::GetMatchingBlockClass(...);
	//UNStory::GetMatchingNodeClass(...);

	TArray<ValidateNodeReturn>	NodesPass;

	/// Pass 1
	//OLD Version  if (ValidateNodeHaveEnd (NStart, logResults, 0, PassedNodes).HasEnd)
    if (ValidateNodeHaveEnd (NStart, CW_Start, logResults, 0, PassedNodes, PassedWidgets).End != NodeEnd::NoEnd) //NEW Version
	{
		FString NoteMessage = FString::Printf (TEXT("Note: Validation \"All path have end\" passed."));
		//DIST logResults->Note (*NoteMessage);
        ToLog (LogMsgType::Note, NoteMessage);
	}
	else
	{
		FString ErrorMessage = FString::Printf (TEXT("Error: Not every path finish by node \"Success\" or \"Failed\"."));
		//DIST logResults->Error (*ErrorMessage);
        ToLog (LogMsgType::Error, ErrorMessage);
	};

	PassedNodes.Find(NStart);

	/// Pass 2
    for ( TPair<UNStoryGraphNode*, ValidateNodeReturn> Ret : PassedNodes )
    {
        PassedNodes[Ret.Key].Passing = false;
        PassedNodes[Ret.Key].Passed = false;
    };
    for (TPair<CleanWidget*, ValidateNodeReturn> CRet : PassedWidgets)
    {
        PassedWidgets[CRet.Key].Passing = false;
        PassedWidgets[CRet.Key].Passed = false;
    };
    //DIST	ValidateNodeHaveEndSign ((UNStoryGraphNode*)NStart, logResults, 0, PassedNodes);
    ValidateNodeHaveEndSign ((UNStoryGraphNode*)NStart, CW_Start, logResults, 0, PassedNodes, PassedWidgets);

	/// Pass 3
    for ( TPair<UNStoryGraphNode*, ValidateNodeReturn> Ret : PassedNodes )
    {
        PassedNodes[Ret.Key].Passing = false;
        PassedNodes[Ret.Key].Passed = false;
    };
    for (TPair<CleanWidget*, ValidateNodeReturn> CRet : PassedWidgets)
    {
        PassedWidgets[CRet.Key].Passing = false;
        PassedWidgets[CRet.Key].Passed = false;
    };
    ValidateNodeContentExist ((UNStoryGraphNode*)NStart, CW_Start, logResults, 0, PassedNodes, PassedWidgets);

	/// Pass 4
    for ( TPair<UNStoryGraphNode*, ValidateNodeReturn> Ret : PassedNodes )
    {
        PassedNodes[Ret.Key].Passing = false;
        PassedNodes[Ret.Key].Passed = false;
    };
    for (TPair<CleanWidget*, ValidateNodeReturn> CRet : PassedWidgets)
    {
        PassedWidgets[CRet.Key].Passing = false;
        PassedWidgets[CRet.Key].Passed = false;
    };
    ValidateNodeHaveEndPrints ((UNStoryGraphNode*)NStart, CW_Start, logResults, 0, PassedNodes, PassedWidgets);




	return;

	/*
		UNStoryBlock * BStart;
		for (UNStoryBlock* Block : Blocks)
		{
			UClass * BClass = Block->GetClass();
			//if (BClass == NodeClass)
			//{
			//	SuccessExist = true;
			//	break;
			//};
		};

		if (SuccessExist)
		{
			const FString InfoMessage = FText::Format (LOCTEXT ("someid", "Note: Validation \"Success exist\" pass."), 1).ToString ();
			logResults->Note (*InfoMessage);
		}
		else {
			const FString ErrorMessage = FText::Format (LOCTEXT ("someid", "Error: Can't find any \"Success\" node. Need to by at least one!"), 1).ToString ();
			logResults->Error (*ErrorMessage);
		}
	*/
} /// END  ValidateStoryAllPathHaveEnd()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ValidateNodeContentExist (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];
    Ret.Passing = true;

	//DIST FString		GNodeName = GNode->GetFullName();
	FString		    CWidgetName = CWidget->N_FullName;
	FString		    MessageLog;
	//DIST  UClass *	    ThisClass = GNode->GetClass();
    WidgetType &    WType = CWidget->WType;

	//DIST  if (ThisClass == UNStoryGraphNode_End::StaticClass())
    if ( WType == WidgetType::WT_End )
	{ ///##################################################################################### Node: END
	}
    //DIST  else if ( ThisClass == UNStoryGraphNode_DialogueLine::StaticClass() )
    else if ( WType == WidgetType::WT_DialogueLine )
    { ///##################################################################################### Node: DIALOGUE LINE

        NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_DialogueLine (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
        Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
    //DIST  else if ( ThisClass == UNStoryGraphNode_Event::StaticClass() )
    else if ( WType == WidgetType::WT_Event )
    { ///##################################################################################### Node: EVENT

        NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Event (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
        Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
    else if ( WType == WidgetType::WT_Choice )
    { ///##################################################################################### Node: OPTION

        NodesRet[GNode] = Ret;
        ContentExist_Choice (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
        Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
    //DIST  else if ( ThisClass == UNStoryGraphNode_Sound::StaticClass() )
    else if (WType == WidgetType::WT_Sound)
    { ///##################################################################################### Node: SOUND

        NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Sound (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
        Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
	//DIST  else if (ThisClass == UNStoryGraphNode_Fact::StaticClass())
    else if (WType == WidgetType::WT_Fact)
    { ///##################################################################################### Node: FACT

		NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Fact (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
		Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
	//DIST  else if (ThisClass == UNStoryGraphNode_Objective::StaticClass())
    else if (WType == WidgetType::WT_Objective)
    { ///##################################################################################### Node: OBJECTIVE

		NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Objective (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
		Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
	//DIST  else if (ThisClass == UNStoryGraphNode_Start::StaticClass())
    else if (WType == WidgetType::WT_Start)
    { ///##################################################################################### Node: START
	}
	//DIST  else if (ThisClass == UNStoryGraphNode_Action::StaticClass())
    else if (WType == WidgetType::WT_Action)
	{ ///##################################################################################### Node: ACTION

		NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Action (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
		Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
	//DIST  else if (ThisClass == UNStoryGraphNode_Trigger::StaticClass())
    else if (WType == WidgetType::WT_Trigger)
    { ///##################################################################################### Node: TRIGGER

		NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Trigger (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
		Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
	//DIST  else if (ThisClass == UNStoryGraphNode_Condition::StaticClass())
    else if (WType == WidgetType::WT_Condition)
    { ///##################################################################################### Node: CONDITION

		NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Condition (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
		Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
    }
	//DIST  else if (ThisClass == UNStoryGraphNode_Story::StaticClass())
    else if (WType == WidgetType::WT_Story)
    { ///##################################################################################### Node: STORY

		NodesRet[GNode] = Ret;
        WidgetsRet[CWidget] = Ret;
        ContentExist_Story (GNode, CWidget, logResults, depth, NodesRet, WidgetsRet);
		Ret = NodesRet[GNode];
        Ret = WidgetsRet[CWidget] = Ret;
	}
	else
	{ ///##################################################################################### Node:	UNKNOWN
	};



	//ValidateNodeReturn Ret = NodesRet[GNode];

	TArray<UEdGraphPin*> AllPins = GNode->GetAllPins();
    TArray<CleanPin*> CAllPins = CWidget->Pins;
	int p = 0;												/// output pin number
	//DIST  for (UEdGraphPin * Pin : AllPins)
    for (int CPinIdx = 0; CPinIdx < CAllPins.Num(); CPinIdx++)
	{
        CleanPin *      CPin = CAllPins[CPinIdx];
        UEdGraphPin *   Pin = AllPins[CPinIdx];

		//DIST  if (Pin->Direction == EEdGraphPinDirection::EGPD_Output && !Pin->bHidden)
        if ( CPin->Direction == CleanPinDirection::Output && !CPin->Hidden )
		{
			TArray<UEdGraphPin*> LinkedPins = Pin->LinkedTo;
            TArray<CleanPin*> CLinkedPins = CPin->LinkedTo;

			int lin = 0;	/// Current link number
//			for (UEdGraphPin * LinkedPin : LinkedPins)
//			{
//				if ((int)state > (int)Ret.StateOutPinsOfLines[p][lin])
//					Ret.StateOutPinsOfLines[p][lin] = state;
//
//				FString MessageLog = FString::Printf(TEXT("[%s] PIN Ret.StateOutPinsOfLines[%d][%d]:  %d\n"), *GNode->GetFName().ToString(), p, lin, (int)Ret.StateOutPinsOfLines[p][lin]);
//				logResults->Note (*MessageLog);
//
//				lin++;
//			};

			//DIST  for (UEdGraphPin * LinkedPin : LinkedPins)
            for (int CLinkedPinIdx = 0; CLinkedPinIdx < CLinkedPins.Num(); CLinkedPinIdx++)
			{
                CleanPin *      CLinkedPin = CLinkedPins[CLinkedPinIdx];
                UEdGraphPin *   LinkedPin = LinkedPins[CLinkedPinIdx];

				UNStoryGraphNode * OwningNode = Cast<UNStoryGraphNode> (LinkedPin->GetOwningNode());
                CleanWidget * OwningCWidget = CLinkedPin->WidgetOwner;
				//DIST  ValidateNodeReturn ChildRet = PassedNodes[OwningNode];
				ValidateNodeReturn ChildRet = PassedWidgets[OwningCWidget];

				NodesRet[GNode] = Ret;
                WidgetsRet[CWidget] = Ret;

                //DIST  if (!NodesRet.Contains(OwningNode) || (NodesRet.Contains(OwningNode) && !NodesRet[OwningNode].Passing))               /// Loop detection
                if (!WidgetsRet.Contains(OwningCWidget) || (WidgetsRet.Contains(OwningCWidget) && !WidgetsRet[OwningCWidget].Passing))               /// Loop detection
                { /// node is not validate before
                    ValidateNodeContentExist(OwningNode, OwningCWidget, logResults, depth + 1, NodesRet, WidgetsRet);
                }
                else
                {
                };

				//ValidateNodeContentExist (OwningNode, logResults, depth + 1, NodesRet);
				Ret = NodesRet[GNode];
                Ret = WidgetsRet[CWidget];
			};
			p++;
		};
	};	/// After this for - var 'p' contain number of output pins

	NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;

//	return Ret;




} /// END  ValidateNodeContentExist()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Sound (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
    //DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
    ValidateNodeReturn & Ret = WidgetsRet[CWidget];

    if (CWidget->B_AssetsSound.Num() == 0)
    { /// There is no asset - call WARNING
        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Sound\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    {
        for (int i = 0; i < CWidget->B_AssetsSound.Num(); i++)
        {
            if (i == 0) /// Asset on X field position
            {
                FString & AssetStr = CWidget->B_AssetsSound[i];
                if (AssetStr.IsEmpty())
                { /// There is no asset - call WARNING
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"Sound\"."));
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                }
                else
                { /// Found asset sound - call VALID
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
                        //DIST  ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjSound->GetName());
                        ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *AssetStr);
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                };
            };
        };
    };

/*
    UNStoryBlock_Sound * Block = Cast<UNStoryBlock_Sound>(GNode->GetBlock());
    auto* ObjSound = GetAssetFromBlock<USoundCue>(Block);

    if ( ObjSound != NULL )
    { /// Sound exist - call VALID
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjSound->GetName());
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    { /// Sound do not exist - call WARNING
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Sound\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };
*/

    NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;
} /// END  ContentExist_Sound()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Event (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
    ValidateNodeReturn & Ret = NodesRet[GNode];

    UNStoryBlock_Event * Block = Cast<UNStoryBlock_Event>(GNode->GetBlock());
    FString ObjID = Block->GetEventID();

    if ( ObjID != "" )
    { /// ID exist - call VALID
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjID);
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    { /// ID do not exist - call WARNING
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"ID\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };

    NodesRet[GNode] = Ret;
} /// END  ContentExist_Event()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Choice (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
    ValidateNodeReturn & Ret = NodesRet[GNode];

    UNStoryBlock_Choice * Block = Cast<UNStoryBlock_Choice>(GNode->GetBlock());
    FString ObjName = Block->GetEditorName();

    if ( ObjName != "" )
    { /// Description exist - call VALID
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjName);
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    { /// Description do not exist - call WARNING
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CannotBeEmpty_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Description\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };

    NodesRet[GNode] = Ret;

} /// END  ContentExist_Choice()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Fact (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	ValidateNodeReturn & Ret = NodesRet[GNode];

	UNStoryBlock_Fact * Block = Cast<UNStoryBlock_Fact>(GNode->GetBlock());
	auto* ObjFact = GetAssetFromBlock<UNFact>(Block);

	if (ObjFact != NULL)
	{ /// Fact exist - so check only check other fields 
		if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
			ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjFact->GetName());
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
		ENFactModificationMode Mode = Block->GetModificationMode();
		FString Val = "";
		switch (Mode)
		{
		case ENFactModificationMode::Set:
            /// Value can be anything number or letters but cannot be empty (whitespace is prohibited too) 
            Val = Block->GetValue();
            Val.TrimStartInline();
            if ( Val.IsEmpty() )
            { /// Value is empty - WARNING
                if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
                {
                    FStoryErrorExtended ErrExt;
                    ErrExt.Error = &FStoryErrors::War_Content_CannotBeEmpty_NotMandatory;
                    ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
                    ErrExt.LogExt = ErrExt.TipExt;
                    Ret.Infos.Add (ErrExt);
                };
            }
            else
            { /// There is anything - so correct
                if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
                {
                    FStoryErrorExtended ErrExt;
                    ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
                    ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
                    ErrExt.LogExt = ErrExt.TipExt;
                    Ret.Infos.Add (ErrExt);
                };
            };

			break;
		case ENFactModificationMode::IncrementBy:
		case ENFactModificationMode::DecrementBy:
			/// Value can be only numeric
			Val = Block->GetValue();
            Val.TrimStartInline();
            if ( Val.IsEmpty() )
            { /// Value is empty - WARNING
                if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
                {
                    FStoryErrorExtended ErrExt;
                    ErrExt.Error = &FStoryErrors::War_Content_CannotBeEmpty_NotMandatory;
                    ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
                    ErrExt.LogExt = ErrExt.TipExt;
                    Ret.Infos.Add (ErrExt);
                };
            }
            else
            { /// There is anything - so check if is correct
                if ( Val.IsNumeric() )
                {
                    if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                }
                else
                {
                    if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::War_Content_NotNumeric_NotMandatory;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                };
            };
			break;
		case ENFactModificationMode::AddElement:
		case ENFactModificationMode::RemoveElement:
			/// Value should be anything number or letters but cannot be empty (whitespace is prohibited too)
			Val = Block->GetValue();
			Val.TrimStartInline();
			if (Val.IsEmpty())
			{ /// Value is empty - WARNING
				if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
				{
					FStoryErrorExtended ErrExt;
					ErrExt.Error = &FStoryErrors::War_Content_CannotBeEmpty_NotMandatory;
					ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
					ErrExt.LogExt = ErrExt.TipExt;
					Ret.Infos.Add (ErrExt);
				};
			}
			else
			{ /// There is anything - so correct
				if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
				{
					FStoryErrorExtended ErrExt;
					ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
					ErrExt.TipExt = FString::Printf (TEXT(" \"Value\"."));
					ErrExt.LogExt = ErrExt.TipExt;
					Ret.Infos.Add (ErrExt);
				};
			};

		}; /// END  switch (Mode)
        Block->GetValue();

	}
	else
	{ /// Fact do not exist - call WARNING
		if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
			ErrExt.TipExt = FString::Printf (TEXT(" \"Fact\"."));
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	};

	NodesRet[GNode] = Ret;
} /// END  ContentExist_Fact()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_DialogueLine (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
    ///////////////////////////////////
        //DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
    ValidateNodeReturn & Ret = WidgetsRet[CWidget];

    if (CWidget->B_AssetsEntity.Num() == 0)
    { /// There is no asset - call WARNING
        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Actor\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    {
        for (int i = 0; i < CWidget->B_AssetsEntity.Num(); i++)
        {
            if (i == 0) /// Asset on X field position
            {
                FString & AssetStr = CWidget->B_AssetsEntity[i];
                if (AssetStr.IsEmpty())
                { /// There is no asset - call WARNING
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"Actor\"."));
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                }
                else
                { /// Found asset Entity - call VALID
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *AssetStr);
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                };
            };
        };
    };


    ///////////////////////////////////

    //DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
//DIST    ValidateNodeReturn & Ret = WidgetsRet[CWidget];

//DIST    UNStoryBlock_DialogueLine * Block = Cast<UNStoryBlock_DialogueLine>(GNode->GetBlock());
/*DIST
    auto* ObjActor = GetAssetFromBlock<UNEntity>(Block);

    if ( ObjActor != NULL )
    { /// Actor exist - call VALID
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjActor->GetName());
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    { /// Actor do not exist - call WARNING
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Actor\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };
DIST*/
    
    //DIST  float ObjTime = Block->GetTime();
    std::string TimeStr = "0.0";
    if (CWidget->Meta.count("DisplayTime") > 0 )
        TimeStr = CWidget->Meta["DisplayTime"];

    float ObjTime = std::atof ( TimeStr.c_str() );

    if ( ObjTime <= 0.0 )
    { /// Time is zero or less - ERROR
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Err_Content_NumericMustBeHigherThanZero;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    { /// Time is higher than zero - VALID
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
            FString TimeLabel = "Display Time";
            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *TimeLabel);
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };

    //DIST  FString ObjSpokenLine = Block->GetText().ToString();
    std::string SpokenLineStr = "";
    if (CWidget->Meta.count("Text") > 0)        /// 
        SpokenLineStr = CWidget->Meta["Text"];

    //DIST ObjSpokenLine.TrimStartInline();
    //TODO: zamiast trimowac dac oddzielny error ze sa spacje
    //DIST  if ( ObjSpokenLine.IsEmpty() )
    if ( SpokenLineStr.empty() )
    { /// Value is empty - WARNING
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CannotBeEmpty_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Spoken Line\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    { /// There is anything - so correct
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Spoken Line\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };

    NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;

} /// END  ContentExist_DialogueLine()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Objective (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];


    if (CWidget->B_AssetsObjective.Num() == 0)
    { /// There is no asset - call WARNING
        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Objective\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    }
    else
    {
        for (int i = 0; i < CWidget->B_AssetsObjective.Num(); i++)
        {
            if (i == 0) /// Asset on X field position
            {
                FString & AssetStr = CWidget->B_AssetsObjective[i];
                if (AssetStr.IsEmpty())
                { /// There is no asset - call WARNING
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"Objective\"."));
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                }
                else
                { /// Found asset Objective - call VALID
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
                        //DIST  ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjSound->GetName());
                        ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *AssetStr);
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                };
            };
        };
    };


/*DIST
	UNStoryBlock_Objective * Block = Cast<UNStoryBlock_Objective>(GNode->GetBlock());
	auto* Obj = GetAssetFromBlock<UNObjective>(Block);

	if (Obj != NULL)
	{
		if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
			ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Obj->GetName());
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	}
	else
	{
		if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
			ErrExt.TipExt = FString::Printf (TEXT(" \"Objective\"."));
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	};
DIST*/

	NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;
} /// END  ContentExist_Objective()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Action (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
 	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
 	ValidateNodeReturn & Ret = WidgetsRet[CWidget];
 
 	UNStoryBlock_Action * Block = Cast<UNStoryBlock_Action>(GNode->GetBlock());
 
    TSubclassOf<UNActionBase> AActionClass = Block->GetActionType();

    TArray<UNActionBase::Params> Params = Block->GetFieldParams();
    std::vector<CleanNarraActionField> &        AFields = CWidget->ActionFields;

    UNEntity* ObjEntity = nullptr;

    int iFieldEntity = 0;
    //DIST  for ( int i = 0; i<Params.Num(); i++ )                      /// Fields in node
    for (int iField = 0; iField < AFields.size(); iField++)                     /// Fields in NarraNode
    {
        auto& Param = Params[iField];
        CleanNarraActionField &     AField = AFields[iField];

        bool IsParamExist = false;
        bool IsParamGoodType = false;

        //DIST  UE_LOG(LogNarra, Warning, TEXT("[WAB] Param.Label = %s"), *Param.Label );
        UE_LOG(LogNarra, Warning, TEXT("[WAB] ActionField.Label = %s"), UTF8_TO_TCHAR(AField.Label.c_str()));
        //DIST  if ( !Param.AssetClass )
        if ( AField.AssetClass.empty() )
        { /// Can't find any object in the field
            //DIST  if ( Param.bMandatory )
            if ( AField.Mandatory )
            { /// Object is mandatory
                if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                {
                    FStoryErrorExtended ErrExt;
                    ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                    //DIST  ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                    ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), AField.Label.c_str());
                    ErrExt.LogExt = ErrExt.TipExt;
                    Ret.Infos.Add (ErrExt);
                };
            }
            else
            { /// Object is not mandatory
                if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                {
                    FStoryErrorExtended ErrExt;
                    ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                    //DIST  ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                    ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), AField.Label.c_str());
                    ErrExt.LogExt = ErrExt.TipExt;
                    Ret.Infos.Add (ErrExt);
                };
            };
        }
        else
        { /// Found object in the field
            //DIST  if ( Param.AssetClass != UNEntity::StaticClass() )      /// What kind of pointer is inside field
            if ( AField.AssetClass.compare ("NEntity") != 0 )          /// What kind of pointer is inside field
            { /// if something else than Entity is in this field, check it

                std::vector<std::string> & AssetsStr = CWidget->B_Assets["NEntity"];
                if (!AssetsStr[iField].empty())
                { /// Object jest put into field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       Object Class Name = %s, Expect Class Name = %s"), UTF8_TO_TCHAR(AssetsStr[iField].c_str()), UTF8_TO_TCHAR(AField.AssetClass.c_str()));
                };
                //TODO: TUTAJ DALEJ ROBIC DIST !!!!!

                auto& PathObject = GetInBlockAssetPath(Block, Param.AssetClass, iField);

                UObject * ObjectObject = nullptr;
                if ( !PathObject.IsNull() )
                {
                    ObjectObject = PathObject.ResolveObject();
                    if ( !ObjectObject )
                    {
                        ObjectObject = PathObject.TryLoad();
                    };
                };
                if ( ObjectObject != nullptr )
                { /// Object Object is put into field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       ObjectObject Class Name = %s, Name = %s, Expect Class Name = %s"), *ObjectObject->GetClass()->GetName(), *ObjectObject->GetName(), *Param.AssetClass->GetName() );
                    if ( ObjectObject->GetClass() == Param.AssetClass )
                    {
                        UE_LOG(LogNarra, Warning, TEXT("[WAB]          ObjectObject->GetClass() == Param.AssetClass"));
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Val_Custom;
                            ErrExt.TipExt = FString::Printf (TEXT("Field \"%s\" contain object \"%s\" of right type."), *Param.Label, *ObjectObject->GetName());
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    }
                    else
                    {
                        UE_LOG(LogNarra, Warning, TEXT("[WAB]          ObjectObject->GetClass() != Param.AssetClass"));
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Err_Custom;
                            ErrExt.TipExt = FString::Printf (TEXT("Field \"%s\" contain object \"%s\" of bad type!"), *Param.Label, *ObjectObject->GetName());
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    };

                }
                else
                { /// There is no object Object in the field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       Object not found in the field"));

                    if ( Param.bMandatory )
                    { /// Object is mandatory
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    }
                    else
                    { /// Object is not mandatory
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    };

                };

            }
            else
            { /// if Entity should be here, then, check what kind of Entity

                std::vector<std::string> & AssetsStr = CWidget->B_Assets["NEntity"];    /// Real Assets
                if (!AssetsStr[iFieldEntity].empty())
                { /// Object entity is put into field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       Object Class Name = %s, Expect Class Name = %s"), UTF8_TO_TCHAR(AssetsStr[iFieldEntity].c_str()), UTF8_TO_TCHAR(AField.AssetClass.c_str()));

                    std::vector<std::string> ETypesFitted;
                    for (auto & ExpectedEType : AField.EntityTypes)
                    {
                        for (auto RealEType : CWidget->EntityTypes[iField])
                        {
                            if (ExpectedEType.compare(RealEType) == 0)
                                ETypesFitted.push_back(RealEType);
                        };
                    };
                    ETypesFitted.erase (std::unique(ETypesFitted.begin(), ETypesFitted.end()), ETypesFitted.end() );     /// Remove duplicates from std::vector

                    if (ETypesFitted.size())
                    { /// Some entity types fitted entity types of the field
                        //DIST  FString ETypesFittedStr = "";
                        std::string ETypesFittedStr = "";
                        for (int i2 = 0; i2 < ETypesFitted.size(); i2++)
                        {
                            if (i2 > 0)
                                ETypesFittedStr.append(", ");

                            auto& ETFitted = ETypesFitted[i2];
                            ETypesFittedStr.append(ETFitted);
                        };
                        UE_LOG(LogNarra, Warning, TEXT("[WAB]          Found object in field with accepted Types: %s"), UTF8_TO_TCHAR(ETypesFittedStr.c_str()));

                        if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Val_Custom;
                            //DIST  ErrExt.TipExt = FString::Printf (TEXT("Field \"%s\" contain object \"%s\"."), UTF8_TO_TCHAR(AField.Label.c_str()), *ObjectEntityCast->GetName());
                            ErrExt.TipExt = FString::Printf (TEXT("Field \"%s\" contain object \"%s\"."), UTF8_TO_TCHAR(AField.Label.c_str()), UTF8_TO_TCHAR(AssetsStr[iField].c_str()));
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    }
                    else
                    { /// Object Entity do not have any EntityTypes
                        //TODO: Nigdy uzytkownik nie powinien miec mozliwosci wstawic entity bez wlasciwego Entity Types - wiec tutaj nigdy nie ma prawa wejsc - mozna dodac error w razie W
                    };

                }
                else
                {  /// There is no object Entity in the field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       Object not found in the field"));

                    //DIST  if (Param.bMandatory)
                    if (AField.Mandatory)
                    { /// Object is mandatory
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                            //DIST  ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), UTF8_TO_TCHAR(AField.Label.c_str()) );
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    }
                    else
                    { /// Object is not mandatory
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                            //DIST  ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), UTF8_TO_TCHAR(AField.Label.c_str()) );
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    };
                };

                iFieldEntity++;


            






/*DIST
                auto& PathEntity = GetInBlockAssetPath(Block, Param.AssetClass, i);

                UObject * ObjectEntity = nullptr;
                if ( !PathEntity.IsNull() )
                {
                    ObjectEntity = PathEntity.ResolveObject();
                    if ( !ObjectEntity )
                    {
                        ObjectEntity = PathEntity.TryLoad();
                    };
                };
                if ( ObjectEntity != nullptr )
                { /// Object Entity is put into field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       ObjectEntity Class Name = %s"), *ObjectEntity->GetClass()->GetName());
                    UNEntity* ObjectEntityCast = Cast<UNEntity>(ObjectEntity);


                    TArray<TSubclassOf<UNEntityType>> ETypesFitted;
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]          Param.Class is a type of UNEntity..."));
                    for ( auto& EType : Param.EntityTypes )             /// possible types of objects (only this types should be here
                    {
                        for ( auto& RealEType : ObjectEntityCast->EntityTypes )
                        { 
                            if ( RealEType->IsChildOf(EType) )
                                ETypesFitted.AddUnique(EType);
                        };
                    };

                    if ( ETypesFitted.Num() )
                    { /// Some entity types fitted entity types of the field
                        FString ETypesFittedStr = "";
                        for ( int i2 = 0; i2 < ETypesFitted.Num(); i2++ )
                        {
                            if ( i2 > 0 ) 
                                ETypesFittedStr.Append(", ");

                            auto& ETFitted = ETypesFitted[i2];
                            ETypesFittedStr.Append(ETFitted->GetName());
                        };
                        UE_LOG(LogNarra, Warning, TEXT("[WAB]          Found object in field with accepted Types: %s"), *ETypesFittedStr);

                        if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Val_Custom;
                            ErrExt.TipExt = FString::Printf (TEXT("Field \"%s\" contain object \"%s\"."), *Param.Label, *ObjectEntityCast->GetName());
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };

                    }

                }
                else
                { /// There is no object Entity in the field
                    UE_LOG(LogNarra, Warning, TEXT("[WAB]       Object not found in the field"));

                    if ( Param.bMandatory )
                    { /// Object is mandatory
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    }
                    else
                    { /// Object is not mandatory
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
                            ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Param.Label);
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    };

                };
DIST*/
            };

        };
    };

 	NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;
} /// END  ContentExist_Action()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Trigger (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	//DIST  ValidateNodeReturn & Ret = NodesRet[GNode];
	ValidateNodeReturn & Ret = WidgetsRet[CWidget];


    ///##### Check fact exist
    std::vector<std::string> & AssetsStr = CWidget->B_Assets["NFact"];
    if (AssetsStr.size() > 0)
    { /// We have at least one Fact asset
        /// In Trigger we have only one Fact asset
        std::string AssetStr = AssetsStr[0];
        if (AssetStr.empty())
        { /// There is no asset - call ERROR
            if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
            {
                FStoryErrorExtended ErrExt;
                ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                ErrExt.TipExt = FString::Printf (TEXT(" \"Fact\"."));
                ErrExt.LogExt = ErrExt.TipExt;
                Ret.Infos.Add (ErrExt);
            };
        }
        else
        { /// There is anything - so correct
            if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
            {
                FStoryErrorExtended ErrExt;
                ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
                ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), UTF8_TO_TCHAR(AssetStr.c_str()));
                ErrExt.LogExt = ErrExt.TipExt;
                Ret.Infos.Add (ErrExt);
            };
        };
    }
    else
    { /// There is no asset - call ERROR
        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
            ErrExt.TipExt = FString::Printf (TEXT(" \"Fact\"."));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };



	UNStoryBlock_Trigger * Block = Cast<UNStoryBlock_Trigger>(GNode->GetBlock());
    /*DIST
    auto* ObjFact = GetAssetFromBlock<UNFact>(Block);

	if (ObjFact != NULL)
	{
		if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
			ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *ObjFact->GetName());
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	}
	else
	{
		if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
			ErrExt.TipExt = FString::Printf (TEXT(" \"Fact\"."));
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	};
DIST*/



    FString ObjAwaitedValue;
    ENTriggerActivationMode TAMode = Block->GetActivationMode();
    std::string TAModeStr = "";
    if (CWidget->Meta.count("Mode") > 0)
        TAModeStr = CWidget->Meta["Mode"];

    if (TAModeStr.compare("OnChange") == 0 || TAModeStr.compare("OnDecrease") == 0 || TAModeStr.compare("OnIncrease") == 0)
    { /// Do nothing
    };

    if (TAModeStr.compare("OnValueReached") == 0)
    {
        //TUTAJ_KONTYNUOWAC_WALIDATOR
    };



    switch ( TAMode )
    {
    case ENTriggerActivationMode::OnChange:
    case ENTriggerActivationMode::OnDecrease:
    case ENTriggerActivationMode::OnIncrease:
        break;
    case ENTriggerActivationMode::OnValueReached:
        ObjAwaitedValue = Block->GetAwaitedValue();
        ObjAwaitedValue.TrimStartInline();
        if ( ObjAwaitedValue.IsEmpty() )
        { /// Value is empty - WARNING
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb1Normal )
            {
                FStoryErrorExtended ErrExt;
                ErrExt.Error = &FStoryErrors::War_Content_CannotBeEmpty_NotMandatory;
                ErrExt.TipExt = FString::Printf (TEXT(" \"Awaited Value\"."));
                ErrExt.LogExt = ErrExt.TipExt;
                Ret.Infos.Add (ErrExt);
            };
        }
        else
        { /// There is anything - so correct
            if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
            {
                FStoryErrorExtended ErrExt;
                ErrExt.Error = &FStoryErrors::Val_Content_CorrectValue;
                ErrExt.TipExt = FString::Printf (TEXT(" \"Awaited Value\"."));
                ErrExt.LogExt = ErrExt.TipExt;
                Ret.Infos.Add (ErrExt);
            };
        };
        break;
    default:
        if ( ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose )
        {
            FStoryErrorExtended ErrExt;
            ErrExt.Error = &FStoryErrors::Val_Custom;
            ErrExt.TipExt = FString::Printf (TEXT("This Trigger Activation Mode is not supported by Validator!"));
            ErrExt.LogExt = ErrExt.TipExt;
            Ret.Infos.Add (ErrExt);
        };
    };


	NodesRet[GNode] = Ret;
    WidgetsRet[CWidget] = Ret;
} /// END  ContentExist_Trigger()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Condition (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
    ValidateNodeReturn & Ret = NodesRet[GNode];

 	auto* Block = Cast<UNStoryBlock_Condition>(GNode->GetBlock());
 
    auto* ObjFact = GetAssetFromBlock<UNFact>(Block);

    auto* Impl = Block->GetImplementation();

    ///######################################################################################  BRANCH
    if ( Impl->GetClass() == UNConditionBranch::StaticClass() )
    {
        auto* ImplBranch = Cast<UNConditionBranch>(Impl);

        auto& Cases = ImplBranch->GetCases();
        for ( int iCase = 0; iCase < Cases.Num(); iCase++ )
        {
            auto Case = Cases[iCase];

            auto& Rules = Case->GetRules();
            for ( int iRule = 0; iRule < Rules.Num(); iRule++ )
            {
                auto Rule = Rules[iRule];

                Rule->bHasFactRequirement;
                Rule->CheckedFactIdx; 
                Rule->RequirementValue;
                Rule->RequirementFact;

                UNFact* FactRule = GetAssetFromBlock<UNFact>(Block, Rule->CheckedFactIdx);
                
                if ( FactRule != nullptr )
                { /// Fact exist
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::Val_Custom;
                        ErrExt.TipExt = FString::Printf (TEXT("\"Case %d / Rule %d\" contain object \"%s\"."), iCase+1, iRule+1, *FactRule->GetName() );  /// For normal people counting start from 1
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };

                    if ( Rule->CompareOp != ENBranchCompareOp::Exists )
                    {
                        if ( Rule->RequirementValue != "" )
                        { /// Value exist
                            if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                            {
                                FStoryErrorExtended ErrExt;
                                ErrExt.Error = &FStoryErrors::Val_Custom;
                                ErrExt.TipExt = FString::Printf (TEXT("\"Case %d / Rule %d\" contain correct value \"%s\"."), iCase + 1, iRule + 1, *Rule->RequirementValue);  /// For normal people counting start from 1
                                ErrExt.LogExt = ErrExt.TipExt;
                                Ret.Infos.Add (ErrExt);
                            };

                            /// When I'm here - this rule is good
                        }
                        else
                        { /// Value do not exist, maybe requirementFact exist in field value
                            if ( Rule->bHasFactRequirement )
                            { /// RequirementFact exist - someone in field value wrote correct Fact Name (yellow font)
                                auto* ReqFact = GetObjectFromPath<UNFact>(Rule->RequirementFact.ToSoftObjectPath());
                                if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
                                {
                                    FStoryErrorExtended ErrExt;
                                    ErrExt.Error = &FStoryErrors::Val_Custom;
                                    ErrExt.TipExt = FString::Printf (TEXT("\"Case %d / Rule %d\" contain correct fact name in field value \"%s\"."), iCase + 1, iRule + 1, *ReqFact->GetName());  /// For normal people counting start from 1
                                    ErrExt.LogExt = ErrExt.TipExt;
                                    Ret.Infos.Add (ErrExt);
                                };
                            }
                            else
                            { /// RequirementFact do not exist - and also value do not exist - field "value" is empty
                                if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                                {
                                    FStoryErrorExtended ErrExt;
                                    ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                                    ErrExt.TipExt = FString::Printf (TEXT(" \"Case %d / Rule %d\" field value is mandatory but is empty."), iCase + 1, iRule + 1); /// For normal people counting start from 1
                                    ErrExt.LogExt = ErrExt.TipExt;
                                    Ret.Infos.Add (ErrExt);
                                };
                            };
                        };
                    };
                }
                else
                { /// Fact do not exist
                    if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                    {
                        FStoryErrorExtended ErrExt;
                        ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                        ErrExt.TipExt = FString::Printf (TEXT(" \"Case %d / Rule %d\" field fact is mandatory but is empty."), iCase+1, iRule+1); /// For normal people counting start from 1
                        ErrExt.LogExt = ErrExt.TipExt;
                        Ret.Infos.Add (ErrExt);
                    };
                };
            };
        };

    }
    else
    ///######################################################################################  SWITCH
    if ( Impl->GetClass() == UNConditionSwitch::StaticClass() )
    {
        auto* ImplBranch = Cast<UNConditionSwitch>(Impl);

        /// Check if fact is put it
        UNFact* Fact = GetAssetFromBlock<UNFact>(Block, 0);
        if ( Fact != nullptr )
        { /// Fact exist
            if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
            {
                FStoryErrorExtended ErrExt;
                ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
                ErrExt.TipExt = FString::Printf (TEXT(" \"%s\""), *Fact->GetName());
                ErrExt.LogExt = ErrExt.TipExt;
                Ret.Infos.Add (ErrExt);
            };

            /// Check if every case has unique name
            auto& Cases = ImplBranch->GetCases();
            TArray<int> AllCaseEquals;
            for ( int iCase = 0; iCase < Cases.Num(); iCase++ )
            {
                auto Case = Cases[iCase];

                if ( !AllCaseEquals.Contains(iCase) )
                {
                    TArray<int> CaseEquals;
                    for ( int iC = 0; iC < Cases.Num(); iC++ )
                    {
                        auto C = Cases[iC];

                        if ( iCase != iC && iC > iCase )
                            if ( Case.Equals(C) )
                            {
                                CaseEquals.Add(iC);
                                AllCaseEquals.Add(iC);
                            };
                    }; /// END  for C

                    if ( CaseEquals.Num() > 0 )
                    {
                        FString CaseEqualsStr = "";
                        int iCaseEqual = 0;
                        for ( int CaseEqual : CaseEquals )
                        {
                            if ( iCaseEqual ) CaseEqualsStr.Append(", ");
                            CaseEqualsStr.AppendInt(CaseEqual + 2);
                            iCaseEqual++;
                        };
                        if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
                        {
                            FStoryErrorExtended ErrExt;
                            ErrExt.Error = &FStoryErrors::Err_Custom;
                            ErrExt.TipExt = FString::Printf (TEXT("Pin %d, %s are the same. Every path name must be unique!"), iCase + 2, *CaseEqualsStr); /// For normal people counting start from 1 and next 1 is because Default pin is before every cases
                            ErrExt.LogExt = ErrExt.TipExt;
                            Ret.Infos.Add (ErrExt);
                        };
                    };

                };
            }; /// END  for Cases

        }
        else
        { /// Fact do not exist
            if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
            {
                FStoryErrorExtended ErrExt;
                ErrExt.Error = &FStoryErrors::Err_Content_CantFindObject;
                ErrExt.TipExt = FString::Printf (TEXT(" Fact."));
                ErrExt.LogExt = ErrExt.TipExt;
                Ret.Infos.Add (ErrExt);
            };
        };
    }
    ///######################################################################################  RANDOM
    if ( Impl->GetClass() == UNConditionRandom::StaticClass() )
    {
        /// We don't need validate RANDOM variation
    }
    ///######################################################################################  DON
    if ( Impl->GetClass() == UNConditionDoN::StaticClass() )
    {
        /// We don't need validate DON variation
    }
    ///######################################################################################  Iterate
    if ( Impl->GetClass() == UNConditionIterate::StaticClass() )
    {
        /// We don't need validate Iterate variation
    };
    

  
    NodesRet[GNode] = Ret;
} /// END  ContentExist_Condition()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ContentExist_Story (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet)
{
	ValidateNodeReturn & Ret = NodesRet[GNode];

	UNStoryBlock_Story * n = Cast<UNStoryBlock_Story>(GNode->GetBlock());
	auto* Obj = GetAssetFromBlock<UNStory>(n);

	if (Obj != NULL)
	{
		if (ValidateVerbosity >= ValidateDebugLevel::Verb2Verbose)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::Val_Content_FoundObject;
			ErrExt.TipExt = FString::Printf (TEXT(" \"%s\"."), *Obj->GetName());
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	}
	else
	{
		if (ValidateVerbosity >= ValidateDebugLevel::Verb1Normal)
		{
			FStoryErrorExtended ErrExt;
			ErrExt.Error = &FStoryErrors::War_Content_CantFindObject_NotMandatory;
			ErrExt.TipExt = FString::Printf (TEXT(" \"Story\"."));
			ErrExt.LogExt = ErrExt.TipExt;
			Ret.Infos.Add (ErrExt);
		};
	};

	NodesRet[GNode] = Ret;
} /// END  ContentExist_Story()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ValidateStory: check if minimum one node "Success" exist
void NGraphValidator::ValidateStorySuccessExist (UNStory * story, FCompilerResultsLog * logResults)
{
	const TArray<UNStoryBlock*> Blocks = story->GetBlocks();
	UClass * NodeClass = UNStoryBlock_End::StaticClass();

	bool SuccessExist = false;
	for (UNStoryBlock* Block : Blocks)
	{
		UClass * BClass = Block->GetClass();
		if (BClass == NodeClass)
		{
			SuccessExist = true;
			break;
		};
	};

	if (SuccessExist)
	{
		FString InfoMessage = FString::Printf (TEXT("Note: Validation \"Success exist\" passed."));
		//DIST logResults->Note (*InfoMessage);
        ToLog (LogMsgType::Note, InfoMessage);
	}
	else
	{
		FString ErrorMessage = FString::Printf (TEXT("Error: Can't find any \"Success\" node. Need to by at least one!"));
		//DIST logResults->Error (*ErrorMessage);
        ToLog (LogMsgType::Error, ErrorMessage);
	}

} /// END  ValidateStorySuccessExist()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// Return default node Run value
NGraphValidator::NodeRun NGraphValidator::GetNodeRun(UClass * CheckClass)
{
    NodeRun Run;

    if (CheckClass == UNStoryGraphNode_End::StaticClass())			        Run = NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Fact::StaticClass())		    Run = NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Objective::StaticClass())	    Run = NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Start::StaticClass())		    Run = NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_Event::StaticClass())		    Run = NodeRun::Instant;
    else if (CheckClass == UNStoryGraphNode_DialogueLine::StaticClass())    Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Sound::StaticClass())           Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Action::StaticClass())		    Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Trigger::StaticClass())		    Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Choice::StaticClass())          Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_ChoiceTimeout::StaticClass())   Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Delay::StaticClass())           Run = NodeRun::Wait;
    else if (CheckClass == UNStoryGraphNode_Condition::StaticClass())	    Run = NodeRun::Unknown;
    else if (CheckClass == UNStoryGraphNode_Story::StaticClass())		    Run = NodeRun::Unknown;
    else																    Run = NodeRun::Unknown;

    return Run;
} /// END  GetNodeRun()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool NGraphValidator::IsNodeCondition (UNStoryGraphNode * GNode)
{
    UClass * ThisClass = GNode->GetClass();
    bool IsNodeBranch = false;
    if ( ThisClass == UNStoryGraphNode_Condition::StaticClass() )
        IsNodeBranch = true;

    return IsNodeBranch;
} /// END  IsNodeCondition()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::SetValidateDebugLevel (ValidateDebugLevel Level)
{
	ValidateVerbosity = Level;
} /// END  SetValidateDebugLevel()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
NGraphValidator::ValidateDebugLevel NGraphValidator::GetValidateDebugLevel()
{
	return ValidateVerbosity;
} /// END  ValidateDebugLevel()


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void NGraphValidator::ToLog (LogMsgType MsgType, FString & Msg)
{
    Logs.Add ( { MsgType, Msg } );


    switch (MsgType)
    {
    case NGraphValidator::LogMsgType::Note:
        logR->Note (*Msg);
        break;
    case NGraphValidator::LogMsgType::Warning:
        logR->Warning (*Msg);
        break;
    case NGraphValidator::LogMsgType::Error:
        logR->Error (*Msg);
    };

} /// END  ToLog()


