#include "StoryGraphHelper.h"
#include "NarraEditorPCH.h"
#include "Layout/SlateRect.h"
#include "GraphEditorSettings.h"
#include "Kismet2/Kismet2NameValidators.h"
#include "Editor/Story/StoryGraph.h"
#include "Editor/Story/StoryEditor.h"

#define LOCTEXT_NAMESPACE "EdGraph"

UNStoryGraphHelper::UNStoryGraphHelper(const FObjectInitializer& ObjectInitializer)
    : Super(ObjectInitializer)
{
    bCanResizeNode = true;
    bCanRenameNode = true;
}

FText UNStoryGraphHelper::GetTooltipText() const
{
    return FText::FromString(const_cast<UNStoryGraphHelper*>(this)->GetDesc());
}

FText UNStoryGraphHelper::GetNodeTitle(ENodeTitleType::Type TitleType) const
{
    if (TitleType == ENodeTitleType::EditableTitle)
    {
        return FText::FromString(GetHelper()->GetLabel());
    }
    else
    {
        FString ClassName = GetClass()->GetName().Mid(strlen("NStoryGraphHelper_"));

        // Insert spaces.
        for (int32 i = 0; i < ClassName.Len() - 1; ++i)
            if (TChar<WIDECHAR>::IsLower(ClassName[i]) && TChar<WIDECHAR>::IsUpper(ClassName[i + 1]))
                ClassName.InsertAt((i++) + 1, TEXT(" "));

        return FText::FromString(ClassName);
    }
}

void UNStoryGraphHelper::ResizeNode(const FVector2D& NewSize)
{
    NodeHeight = NewSize.Y;
    NodeWidth = NewSize.X;

    Helper->SetSize({ NodeWidth, NodeHeight });
    Helper->SetPosition({ NodePosX, NodePosY });

    OnGraphHelperChanged.ExecuteIfBound();
}

void UNStoryGraphHelper::OnRenameNode(const FString& NewName)
{
    Helper->SetLabel(NewName);
    CachedTooltip.MarkDirty();
}

void UNStoryGraphHelper::SetPosition(const FVector2D& InPosition)
{
    NodePosX = InPosition.X;
    NodePosY = InPosition.Y;
    Helper->SetPosition({ NodePosX, NodePosY });
}

void UNStoryGraphHelper::SetHelper(UNStoryHelper* InHelper)
{
    Helper = InHelper;
    Helper->SetFlags(RF_Transactional);

    if (Helper->GetLabel().IsEmpty())
    {
        Helper->SetLabel(GetNodeTitle(ENodeTitleType::FullTitle).ToString());
    }

    NodeComment = Helper->GetLabel();
    NodeWidth = Helper->GetSize().X;
    NodeHeight = Helper->GetSize().Y;
}

void UNStoryGraphHelper::SaveToJSON(UNStoryHelper* HelperToSave, class FJsonObject& JSONObj)
{
    JSONObj.SetStringField(NSID::Node::TYPE, HelperToSave->GetClass()->GetName().Mid(strlen("NStoryHelper_")));
    JSONObj.SetStringField(NSID::Comment::NAME, Helper->GetLabel());
    JSONObj.SetNumberField(NSID::Comment::POSX, Helper->GetPosition().X);
    JSONObj.SetNumberField(NSID::Comment::POSY, Helper->GetPosition().Y);
    JSONObj.SetNumberField(NSID::Comment::SIZEX, Helper->GetSize().X);
    JSONObj.SetNumberField(NSID::Comment::SIZEY, Helper->GetSize().Y);

    TSharedPtr<FJsonObject> JSONMeta = MakeShareable(new FJsonObject);
    SaveToJSONMeta(HelperToSave, *JSONMeta);
    JSONObj.SetObjectField(NSID::Node::META, JSONMeta);
}

void UNStoryGraphHelper::LoadHelperContentFromJSON(UNStoryHelper* HelperToLoad, TSharedPtr<FJsonObject> NodeJSON) const
{
    HelperToLoad->SetLabel(NodeJSON->GetStringField(NSID::Comment::NAME));
    HelperToLoad->SetPosition({ (int32)NodeJSON->GetNumberField(NSID::Comment::POSX), (int32)NodeJSON->GetNumberField(NSID::Comment::POSY) });
    HelperToLoad->SetSize({ (int32)NodeJSON->GetNumberField(NSID::Comment::SIZEX), (int32)NodeJSON->GetNumberField(NSID::Comment::SIZEY) });
    LoadHelperMetadataFromJSON(HelperToLoad, NodeJSON->GetObjectField(NSID::Node::META));
}

UClass* UNStoryGraphHelper::LoadGraphHelperClassFromJSON(TSharedPtr<FJsonObject> NodeJSON) const
{
    FString TypeName = NodeJSON->GetStringField("Type");
    UClass* GraphHelperClass = nullptr;
    auto** GraphHelperClassIt = FNStoryEditor::GraphHelperClasses.FindByPredicate([&TypeName](auto* GraphHelperClass) { return GraphHelperClass->GetName().Mid(strlen("NStoryGraphHelper_")) == TypeName; });
    if (!GraphHelperClassIt)
    {
        UE_LOG(LogNarra, Error, TEXT("Unable to load block: %s"), *TypeName);
    }
    else
    {
        GraphHelperClass = *GraphHelperClassIt;
    }

    return GraphHelperClass;
}

#undef LOCTEXT_NAMESPACE