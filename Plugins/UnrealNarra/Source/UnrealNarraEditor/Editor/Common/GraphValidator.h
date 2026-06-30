#pragma once

#include <iostream>
#include <map>
#include <vector>
#include <list>
#include <algorithm>
#include <set>

#include "Editor/NarraEditorUtils.h"

//#include "GraphValidator.generated.h"


enum class WidgetType
{
    WT_DialogueLine = 0,
    WT_Image,
    WT_StickyNote,
    WT_Choice,
    WT_ChoiceTimeout,
    WT_Action,
    WT_Condition,
    WT_Delay,
    WT_End,
    WT_Start,
    WT_Event,
    WT_Fact,
    WT_Objective,
    WT_Sound,
    WT_Story,
    WT_Trigger,
    WT_Custom
};


struct FNStoryBlockLink;


class UNStory;
class UNStoryGraphNode;
struct FStoryError;
struct FStoryErrorExtended;
class FNStoryEditor;


//UCLASS()
//class UNREALNARRAEDITOR_API NGraphValidator
class NGraphValidator
{
//    GENERATED_BODY()

public:
	NGraphValidator();
    NGraphValidator(FNStoryEditor* SEditor);
	~NGraphValidator();

	/// Validate Story - main validation function
	void ValidateStory (UNStory * story, FCompilerResultsLog * logResults);


	enum class NodeRun
	{
		Unknown,
		Wait,
		Instant
	};

    enum class NodeEnd
    {
        NoEnd,          /// None output pin Has End
        HasEnd,         /// Every output pin Has End
        Undetermine     /// At least one output pin Has End
    };

	class ValidateNodeReturn
	{
	public:
		/// First pass - variables needed for first pass
		bool								HasEnd;				/// Czy ka¿dy jego pin ma poprawne zakoñczenie (przynajmniej jedno)
		bool								DirectEnd;			/// Czy ten node jest bezpoœrednim zakoñczeniem, nody przejmuj¹ t¹ w³asnoœæ od koñca do pocz¹tku, chyba, ¿e po drodze pojawi siê node nienatychmiastowy:
																///   - (true)success
																///   - (true)fact - (true)success
																///   - (false)action - (true)fact - (true)success
		TArray<int>							Finishes;			/// Number of DirectEnds of the the pin
		NodeRun                             Run;
        NodeEnd                             End;

		/// Second pass - variables needed for second pass
		UNStoryGraphNode *					Node;				/// This node
		bool								OnlyEnd;			/// Czy ten node jest jedynym zakoñczeniem (jeœli true, to HasEnd==false powoduje Error; jeœli false, to HasEnd==false powoduje BLUE), (jeœli HasEnd==true to ta zmienna NIE jest u¿ywana)
																/// Przydatne tylko i wy³¹cznie kiedy HasEnd==false
		TArray<TArray<ENValidationState>>	StateOutPinsOfLines;

		//ENValidationState					StateNode;			/// State of current node
		TArray<FStoryErrorExtended>			Infos;				/// Errors, Warnings, End unreachables (can be more than once for one node)

        /// Loop detection
        bool                                Passing;             /// did start Passing or not ?
        bool                                Passing2;            /// did start Passing or not ? - inside loops
        bool                                Passing3;            /// did satrt Passing or not ? - inside loops of inside loops
        bool                                Passed;              /// did end Passed or not ?
	};

	enum class ValidateDebugLevel
	{
		Verb0Quiet = 0,				/// Show only validation success/failed   
		Verb1Normal = 1,			/// Show Errors, Warning, EndUnreachable
		Verb2Verbose = 2,			/// Show valid messeges
		Verb3Debug = 3				/// Show all debug messages and Notes
	} ValidateVerbosity;

    enum class LogMsgType
    {
        Note = 0,
        Warning,
        Error
    };

    struct LogMsg
    {
        LogMsgType  Type;
        FString     Msg;
    };

public:
    enum class CleanPinDirection
    {
        Input,
        Output,
        Unknown                                 /// Engine has other pin type, I need to ignore it simply
    };

    class CleanWidget;

    class CleanNarraActionField
    {
    public:
        std::string                 Label;
        std::string                 AssetClass;     /// Expected asset class
        std::vector<std::string>    EntityTypes;    /// if AssetClass is Entity, Expected EntityTypes
        bool                        Mandatory;      /// if asset in this field is mandatory
    };

    class CleanPin
    {
    public:
        CleanWidget *       WidgetOwner;        /// Clean Widget owner of this pin
        TArray<CleanPin*>   LinkedTo;         /// List of all pins which is connected to
        CleanPinDirection   Direction;
        bool                Hidden;
        bool                Phantom;
        int32               Position;           /// Pin number from 0

    };

    class CleanWidget
    {
    public:
        FString                         Id;
        WidgetType                      WType;
        NodeRun                         Run;
        TArray<CleanPin*>               Pins;

        // Node
        FString                         N_Title;
        FString                         N_FullName;

        // Block
        FString                         B_Name;
        FName                           B_FName;
        TArray<FString>                 B_AssetsFact;
        TArray<FString>                 B_AssetsEntity;
        TArray<FString>                 B_AssetsSound;
        TArray<FString>                 B_AssetsActor;
        TArray<FString>                 B_AssetsObjective;

        std::map<std::string, std::vector<std::string>>     B_Assets;       /// Real Assets
        std::vector<std::vector<std::string>>               EntityTypes;    /// Real Entity types of Asset map position of NEntity'ies
        std::vector<CleanNarraActionField>                  ActionFields;   /// Expected fields

        std::map<std::string, std::string>      Meta;
    };


public:
    TArray<CleanWidget*>    CleanWidgets;
    TArray<LogMsg>          Logs;


protected:
	void				ValidateStorySuccessExist       (UNStory * story, FCompilerResultsLog * logResults);
	void				ValidateStoryAllPathHaveEnd     (UNStory * story, FCompilerResultsLog * logResults);
	ValidateNodeReturn	ValidateNodeHaveEnd             (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	ValidateNodeReturn	ValidateNodeHaveEndSign         (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	ValidateNodeReturn	ValidateNodeHaveEndPrints       (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
    bool                ValidateNodeHaveEndCheckIfInputPinIsPartOfDirectParallelPath    (UEdGraphPin * InputPin, CleanPin * CInputPin, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state);
	void            	ValidateNodeHaveEndColorChildrenLinesNode                       (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state);
	ValidateNodeReturn	ValidateNodeHaveEndColorChildrenLinesPin                        (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state, int32 PinNr);
	void				ValidateNodeHaveEndColorParentsLinesNode                        (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet, ENValidationState state);
	void				ValidateNodeContentExist    (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	void				ContentExist_Sound          (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	void				ContentExist_Event          (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	void				ContentExist_Choice         (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	void				ContentExist_Fact           (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	void				ContentExist_Objective      (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
	void				ContentExist_Action         (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
    void				ContentExist_Story          (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
    void				ContentExist_DialogueLine   (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
    void				ContentExist_Trigger        (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);
    void				ContentExist_Condition      (UNStoryGraphNode * GNode, CleanWidget * CWidget, FCompilerResultsLog * logResults, int depth, TMap<UNStoryGraphNode*, ValidateNodeReturn> & NodesRet, TMap<CleanWidget*, ValidateNodeReturn> & WidgetsRet);

	void				SetValidateDebugLevel (ValidateDebugLevel Level);
	ValidateDebugLevel	GetValidateDebugLevel();

    NodeRun             GetNodeRun (UClass * CheckClass);
    bool                IsNodeCondition (UNStoryGraphNode * GNode);

    void                ToLog (LogMsgType MsgType, FString & Msg);
    FCompilerResultsLog * logR; //DIST - wywalic to !!!!!


	TMap<UNStoryGraphNode*, ValidateNodeReturn> PassedNodes;
    TMap<CleanWidget*, ValidateNodeReturn>      PassedWidgets;


private:
    FNStoryEditor* StoryEditor;

};
