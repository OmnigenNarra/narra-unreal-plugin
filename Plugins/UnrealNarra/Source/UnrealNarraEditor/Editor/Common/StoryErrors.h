#pragma once

#include "CoreTypes.h"
#include "Editor/NarraEditorUtils.h"


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct FStoryError
{
	ENValidationState	State;
	FString				Log;
	FString				Tip;
};


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct FStoryErrorExtended
{
	FStoryError *		Error;
	FString				LogExt;		/// extended text to append to Log message
	FString				TipExt;		/// extended text to append to Tip message
};


/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
struct FStoryErrors
{
	static FStoryError Valid;

	static FStoryError Val_Custom;
	static FStoryError Err_Custom;

	/// Errors
	static FStoryError Err_Parallel_MoreThanOneDirectEnd;
	static FStoryError Err_Parallel_DirectEndNotAlone;
	static FStoryError Err_End_BranchDoNotHaveAllPinsEnd;
	static FStoryError Err_End_LastNodeOnPathWithoutEnd;
	static FStoryError Err_Content_CantFindObject;
	static FStoryError Err_Content_NotNumeric;
    static FStoryError Err_Content_NumericMustBeHigherThanZero;
	static FStoryError Err_Content_CannotBeEmpty;

	/// Warnings
	static FStoryError War_BranchSomePinsWithoutEnd;
    static FStoryError War_BranchUndeterminedAndDirectParallel;
    static FStoryError War_Content_CantFindObject_NotMandatory;
    static FStoryError War_Content_NotNumeric_NotMandatory;
    static FStoryError War_Content_CannotBeEmpty_NotMandatory;

	/// End Unreachables
	static FStoryError Unreach_LastNodeOnPathWithoutEnd;

	/// Valids
	static FStoryError Val_Content_FoundObject;
	static FStoryError Val_Content_CorrectValue;



};
