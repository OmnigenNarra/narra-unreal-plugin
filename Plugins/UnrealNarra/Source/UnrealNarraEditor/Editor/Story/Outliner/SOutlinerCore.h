#pragma once
#include "Widgets/SCompoundWidget.h"
//#include "Widgets/Views/STreeView.h"
#include "GraphEditor/Private/GraphActionNode.h"
#include "Editor/Common/SNGraphHierarchy.h"
#include "Runtime/Entity/NarraEntityType.h"
#include "Runtime/Story/NarraStory.h"


class SNOutlinerCore : public SCompoundWidget 
{
public:
    SLATE_BEGIN_ARGS(SNOutlinerCore) {}
    SLATE_END_ARGS()

    SNOutlinerCore();
    void Construct(const FArguments& Args);
    
private:
    TSharedPtr < SWidgetSwitcher > MainWidgetSwitcher;
   
    TSharedPtr<STextBlock> TabNameText;
};