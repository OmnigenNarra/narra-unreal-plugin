
#include "StoryErrors.h"

FStoryError FStoryErrors::Valid									    = { ENValidationState::Valid, TEXT(""), TEXT("") };

FStoryError FStoryErrors::Val_Custom							    = { ENValidationState::Valid, TEXT(""), TEXT("") };
FStoryError FStoryErrors::Err_Custom							    = { ENValidationState::Error, TEXT(""), TEXT("") };

/// Errors
FStoryError FStoryErrors::Err_Parallel_MoreThanOneDirectEnd		    = { ENValidationState::Error, TEXT("More than one parallel path has direct access to finish."), TEXT("More than one parallel path has direct access to finish.") };
FStoryError FStoryErrors::Err_Parallel_DirectEndNotAlone		    = { ENValidationState::Error, TEXT("Direct access to finish can't exist with other parallel paths."), TEXT("Direct access to finish can't exist with other parallel paths.") };
FStoryError FStoryErrors::Err_End_BranchDoNotHaveAllPinsEnd		    = { ENValidationState::Error, TEXT(""), TEXT("") };
FStoryError FStoryErrors::Err_End_LastNodeOnPathWithoutEnd		    = { ENValidationState::Error, TEXT("This path doesn't have correct end."), TEXT("This path doesn't have correct end.") };
FStoryError FStoryErrors::Err_Content_CantFindObject			    = { ENValidationState::Error, TEXT("Can't find object in field"), TEXT("Can't find object in field") };
FStoryError FStoryErrors::Err_Content_NotNumeric				    = { ENValidationState::Error, TEXT("Only numeric value can be in field"), TEXT("Only numeric value can be in field") };
FStoryError FStoryErrors::Err_Content_NumericMustBeHigherThanZero   = { ENValidationState::Error, TEXT("Numeric value must be higher than zero."), TEXT("Numeric value must be higher than zero.") };
FStoryError FStoryErrors::Err_Content_CannotBeEmpty				    = { ENValidationState::Error, TEXT("Value cannot be empty in field"), TEXT("Value cannot be empty in field") };

/// Warnings
FStoryError FStoryErrors::War_BranchSomePinsWithoutEnd			    = { ENValidationState::Warning, TEXT(""), TEXT("") };
FStoryError FStoryErrors::War_BranchUndeterminedAndDirectParallel	= { ENValidationState::Warning, TEXT("Undetermined Node - its part of directly parallel path and one of the output paths has direct connection to the end of story, so other parallel paths will never launch."), TEXT("Undetermined Node - its part of directly parallel path and one of the output paths has direct connection to the end of story, so other parallel paths will never launch.") };
FStoryError FStoryErrors::War_Content_CantFindObject_NotMandatory   = { ENValidationState::Warning, TEXT("Can't find not mandatory object in field"), TEXT("Can't find not mandatory object in field") };
FStoryError FStoryErrors::War_Content_NotNumeric_NotMandatory       = { ENValidationState::Warning, TEXT("Only numeric value can be in field"), TEXT("Only numeric value can be in field") };
FStoryError FStoryErrors::War_Content_CannotBeEmpty_NotMandatory    = { ENValidationState::Warning, TEXT("Not mandatory value is empty in field"), TEXT("Not mandatory value is empty in field") };


/// End Unreachable
FStoryError FStoryErrors::Unreach_LastNodeOnPathWithoutEnd		    = { ENValidationState::EndUnreachable, TEXT("This path doesn't have correct end, but alternative path has."), TEXT("This path doesn't have correct end, but alternative path has.") };

/// Valids
FStoryError FStoryErrors::Val_Content_FoundObject				    = { ENValidationState::Valid, TEXT("Field contain object"), TEXT("Field contain object") };
FStoryError FStoryErrors::Val_Content_CorrectValue				    = { ENValidationState::Valid, TEXT("Correct value found in field"), TEXT("Correct value found in field") };
