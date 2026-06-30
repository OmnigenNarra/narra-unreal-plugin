#pragma once

#include "CoreMinimal.h"
#include "SlateFwd.h"
#include "Layout/Visibility.h"
#include "Widgets/DeclarativeSyntaxSupport.h"
#include "Widgets/SCompoundWidget.h"
#include "BlueprintUtilities.h"
#include "Editor/Story/StoryEditor.h"

class FBlueprintEditor;
class UEdGraph;
struct FSlateBrush;

class SNStoryGraphTitleBar : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SNStoryGraphTitleBar)
		: _EdGraphObj(NULL)
		, _StoryEditor()
	{}

	SLATE_ARGUMENT(UNStoryGraph*, EdGraphObj)
	SLATE_ARGUMENT(TWeakPtr<FNStoryEditor>, StoryEditor)
	SLATE_END_ARGS()

	~SNStoryGraphTitleBar();

	void Construct(const FArguments& InArgs);

	FReply LockButtonClicked();

protected:

	TWeakPtr<FNStoryEditor> StoryEditor;
	UEdGraph* EdGraphObj;

	TSharedPtr<SButton> LockButton;

	TSharedRef<SToolTip> MakeComingSoonToolTip();
protected:

	const FSlateBrush* GetTypeGlyph() const;
	const FSlateBrush* GetLockGlyph() const;

	FText GetTitle() const;
	bool IsStoryLocked() const;

};
