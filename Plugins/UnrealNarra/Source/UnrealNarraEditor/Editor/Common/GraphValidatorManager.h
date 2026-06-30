#pragma once

#include "GraphValidator.h"

class UNStory;
class FNStoryEditor;
//class NGraphValidator;
enum class WidgetType;


class NGraphValidatorManager
{

public:
    NGraphValidatorManager();
    NGraphValidatorManager(FNStoryEditor* SEditor);
    ~NGraphValidatorManager();

    /// Validate Story - main validation function
    void ValidateStory (UNStory * story, FCompilerResultsLog * logResults);

private:
    FNStoryEditor *         StoryEditor;

    WidgetType                      GetWidgetType (UClass * CheckClass);
    NGraphValidator::NodeRun        GetNodeRun (UClass * CheckClass);
    void                            FulfillCleanWidget (UNStory * story, NGraphValidator & GraphValidator);
};

