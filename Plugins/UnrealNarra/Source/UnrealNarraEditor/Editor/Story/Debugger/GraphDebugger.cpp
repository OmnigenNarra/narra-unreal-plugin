#include "GraphDebugger.h"

#include "Editor.h"
#include "UnrealEdGlobals.h"
#include "Editor/UnrealEdEngine.h"

#include "Runtime/Narra.h"

NGraphDebugger::NGraphDebugger()
{
	DebuggerContainsBlockHandle = FNarra::GetInstance()->OnDebuggerContainsBlock.AddRaw(this, &NGraphDebugger::OnContainsBlock);
	BreakpointHitHandle = FNarra::GetInstance()->OnBreakpointHit.AddRaw(this, &NGraphDebugger::OnBreakpointHit);

	FEditorDelegates::ResumePIE.AddRaw(this, &NGraphDebugger::OnBreakpointResume);
	FEditorDelegates::EndPIE.AddRaw(this, &NGraphDebugger::OnEndPIE);
}

NGraphDebugger::~NGraphDebugger()
{
	FNarra::GetInstance()->OnDebuggerContainsBlock.Remove(DebuggerContainsBlockHandle);
	FNarra::GetInstance()->OnBreakpointHit.Remove(BreakpointHitHandle);
	
	FEditorDelegates::ResumePIE.RemoveAll(this);
	FEditorDelegates::EndPIE.RemoveAll(this);

}

void NGraphDebugger::Setup(TSharedRef<class FNStoryEditor> InEditorOwner)
{
	EditorOwner = InEditorOwner;
	
	if (IsPIESimulating())
	{
		OnBeginPIE(GEditor->bIsSimulatingInEditor);
		//Refresh();
	}
}
void NGraphDebugger::OnBeginPIE(const bool bIsSimulating)
{
	bIsPIEActive = true;
	ActiveBreakpoints.Reset();
}

//---------------------------------------------------------------------

void NGraphDebugger::StepForwardOver()
{

}

bool NGraphDebugger::CanStepForwardOver() const
{
	return false;// GUnrealEd->PlayWorld && GUnrealEd->PlayWorld->bDebugPauseExecution && (StepForwardOverIdx != INDEX_NONE);
}

//---------------------------------------------------------------------

void NGraphDebugger::StopPlaySession()
{
	if (GUnrealEd->PlayWorld)
	{
		GEditor->RequestEndPlayMap();
	}
}

void NGraphDebugger::PausePlaySession()
{
	if (GUnrealEd->PlayWorld && !GUnrealEd->PlayWorld->bDebugPauseExecution)
	{
		GUnrealEd->PlayWorld->bDebugPauseExecution = true;
		GUnrealEd->PlaySessionPaused();
	}
}

void NGraphDebugger::ResumePlaySession()
{
	if (GUnrealEd->PlayWorld && GUnrealEd->PlayWorld->bDebugPauseExecution)
	{
		GUnrealEd->PlayWorld->bDebugPauseExecution = false;
		GUnrealEd->PlaySessionResumed();
	}
}

bool NGraphDebugger::IsPlaySessionPaused()
{
	return GUnrealEd->PlayWorld && GUnrealEd->PlayWorld->bDebugPauseExecution;
}


bool NGraphDebugger::IsPlaySessionRunning()
{
	return GUnrealEd->PlayWorld && !GUnrealEd->PlayWorld->bDebugPauseExecution;
}

bool NGraphDebugger::IsPIESimulating()
{
	return GEditor->bIsSimulatingInEditor || GEditor->PlayWorld;
}

bool NGraphDebugger::IsPIENotSimulating()
{
	return !GEditor->bIsSimulatingInEditor && (GEditor->PlayWorld == NULL);
}


void NGraphDebugger::StopOnNextBlock()
{
	if (!BreakpointBlockQueue.IsEmpty())
	{
        const UNStoryBlock* block;
		BreakpointBlockQueue.Peek(block);
		BreakpointBlockQueue.Pop();
		StopOnBlock(block);
	}
	else
	{
		if (DebugBlock)
			DebugBlock->SetCurrentDebugBlock(false);
		DebugBlock = NULL;
	}
}

void NGraphDebugger::CacheEditorGraphs()
{
	TArray<UNStory*> StoryGraphs = EditorOwner.Pin()->GetStoriesBeingEdited();

	UNStoryGraph* graph;
	for (auto story : StoryGraphs)
	{
		graph = CastChecked<UNStoryGraph>(EditorOwner.Pin()->GetGraphOfStory(story));
		if (graph)
			SourceStoryGraphs.Add(graph);
	}
}

void NGraphDebugger::OnBreakpointHit(const UNStoryBlock* Block)
{
	if (!Block)
		return;

	if (!EditorOwner.IsValid())
		return;
	
	CacheEditorGraphs();
    
	if (SourceStoryGraphs.Contains( EditorOwner.Pin()->GetGraphOfStory(Block->GetStory()) ))
	{
		//if (GUnrealEd->PlayWorld && !GUnrealEd->PlayWorld->bDebugPauseExecution)
		if (!DebugBlock)
			StopOnBlock(Block);
		else
			BreakpointBlockQueue.Enqueue(Block);
			//StopOnNextBlock();

		/*BreakpointBlockQueue.Enqueue(Block);
		if (!DebugBlock)
			StopOnNextBlock();*/
	}
}

void NGraphDebugger::StopOnBlock(const UNStoryBlock* Block)
{
	DebugBlock = Block;
	if (DebugBlock)
		DebugBlock->SetCurrentDebugBlock(true);

	//TODO this is temporary, move to refresh on editor active tabs change
	PausePlaySession();

	EditorOwner.Pin()->EditStory(Block->GetStory(), false);
}

void NGraphDebugger::OnBreakpointResume(const bool bIsSimulating)
{
	const UNStoryBlock* lastDebugBlock(DebugBlock);
	if (DebugBlock)
		DebugBlock->SetCurrentDebugBlock(false);
	DebugBlock = NULL;

	if (lastDebugBlock)
	{
		if (!lastDebugBlock->IsBlocking())
		{
			TQueue<const UNStoryBlock*> tempBreakpointBlockQueue;

			while (!BreakpointBlockQueue.IsEmpty())
			{
                const UNStoryBlock* block = NULL;
				BreakpointBlockQueue.Peek(block);
				BreakpointBlockQueue.Pop();
				tempBreakpointBlockQueue.Enqueue(block);
			}
			lastDebugBlock->Complete();

			while (!tempBreakpointBlockQueue.IsEmpty())
			{
                const UNStoryBlock* block = NULL;
				tempBreakpointBlockQueue.Peek(block);
				tempBreakpointBlockQueue.Pop();
				BreakpointBlockQueue.Enqueue(block);
			}
		}
	}

	if(!DebugBlock)
		StopOnNextBlock();
}
void NGraphDebugger::OnEndPIE(const bool bIsSimulating)
{
	if (DebugBlock)
		DebugBlock->SetCurrentDebugBlock(false);
	DebugBlock = NULL;
	BreakpointBlockQueue.Empty();
}

void NGraphDebugger::OnContainsBlock(const UNStoryBlock* Block, bool& contains)
{
	CacheEditorGraphs();

    if ( SourceStoryGraphs.Contains(EditorOwner.Pin()->GetGraphOfStory(Block->GetStory())))
    {
		contains = true;
	}
}