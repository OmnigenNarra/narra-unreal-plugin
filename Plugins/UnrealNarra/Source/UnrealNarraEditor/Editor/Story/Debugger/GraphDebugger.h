#pragma once

#include "Editor/Story/Nodes/StoryGraphNode.h"
#include "Editor/Story/Nodes/Start/StoryGraphNode_Start.h"
#include "Editor/Story/StoryEditor.h"

//class UNStory;
//class UNStoryGraphNode;

class NGraphDebugger
{
public:
	NGraphDebugger();
	~NGraphDebugger();

	void Setup(TSharedRef<class FNStoryEditor> InEditorOwner);

	void OnBeginPIE(const bool bIsSimulating);
	
	void StepBackInto();
	void StepBackOver();
	void StepForwardInto();
	void StepForwardOver();
	void StepOut();
	bool CanStepBackInto() const;
	bool CanStepBackOver() const;
	bool CanStepForwardInto() const;
	bool CanStepForwardOver() const;
	bool CanStepOut() const;

	static void StopPlaySession();
	static void PausePlaySession();
	static void ResumePlaySession();
	static bool IsPlaySessionPaused();
	static bool IsPlaySessionRunning();
	static bool IsPIESimulating();
	static bool IsPIENotSimulating();

private:
	TWeakPtr<FNStoryEditor> EditorOwner;

	TArray<UNStoryGraph*> SourceStoryGraphs;

	TArray<uint16> ActiveBreakpoints;

	TQueue<const class UNStoryBlock*> BreakpointBlockQueue;
	void StopOnNextBlock();

	void CacheEditorGraphs();

	FDelegateHandle BreakpointHitHandle;
	FDelegateHandle DebuggerContainsBlockHandle;

	void OnBreakpointHit(const UNStoryBlock* Block);
	void OnContainsBlock(const UNStoryBlock* Block, bool& contains);
	void StopOnBlock(const UNStoryBlock* Block);
	void OnBreakpointResume(const bool bIsSimulating);
	void OnEndPIE(const bool bIsSimulating);

	uint32 bIsPIEActive : 1;

    const UNStoryBlock* DebugBlock = NULL;
};
