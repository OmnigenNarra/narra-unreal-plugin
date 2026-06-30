#pragma once
#include "ScopedTransaction.h"
#include "NarraEditorPCH.h"
#include "Editor/Common/NarraStyle.h"
#include "Story/Nodes/StoryGraphNode.h"
#include <type_traits>

template<typename T>
inline FText NToText(const T& Var)
{
    return FText::FromString(FString(TEXT("Specialize NToText and NFromText for ")) + FString(typeid(T).name()));
}

template<> inline FText NToText(const int32& Var) { return FText::FromString(FString::FromInt(Var)); }
template<> inline FText NToText(const float& Var) { return FText::FromString(FString::SanitizeFloat(Var)); }
template<> inline FText NToText(const FString& Var) { return FText::FromString(Var); }
template<> inline FText NToText(const FText& Var) { return Var; }
template<> inline FText NToText(const bool& Var) { return FText::FromString(Var ? TEXT("True") : TEXT("False")); }
template<> inline FText NToText(UClass* const& Var) { return FText::FromString(Var->GetName()); }

template<typename T>
inline T NFromText(const FText& Text)
{
    return T();
}

template<> inline int32 NFromText(const FText& Text) { return FCString::Atoi(*Text.ToString()); }
template<> inline float NFromText(const FText& Text) { return FCString::Atof(*Text.ToString()); }
template<> inline FString NFromText(const FText& Text) { return Text.ToString(); }
template<> inline FText NFromText(const FText& Text) { return Text; }
template<> inline bool NFromText(const FText& Text) { return (Text.ToString().ToLower() == TEXT("true")) || (Text.ToString().ToLower() == TEXT("yes")) || (Text.ToString() == TEXT("1")); }
template<> inline UClass* NFromText(const FText& Text) { return UObject::StaticClass(); }

#define IMPLEMENT_UENUM_TEXT_CONVERSION(EnumType) \
template<> inline FText NToText(const EnumType& E) \
{ \
    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT(#EnumType)); \
    return Enum->GetDisplayNameTextByValue(static_cast<int64>(E)); \
} \
template<> inline EnumType NFromText(const FText& Text) \
{ \
    static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, TEXT(#EnumType)); \
    return static_cast<EnumType>(Enum->GetValueByNameString(Text.ToString())); \
}

// Field interface
struct FNFieldBase
{
    virtual ~FNFieldBase() = default;
    virtual const FString& GetLabel() const = 0;
    virtual bool IsNumericInput() const { return false; }
    TSharedRef<SWidget> GetCompleteFieldWidget();
    virtual TSharedRef<SWidget> CreateFieldWidget() = 0;

protected:
    TSharedPtr<SBorder> ValueBorder;
    TSharedPtr<SWidget> ValueWidget;
};

// Field implementation
// Types other than int32, float, bool and FString require specializing of NToText and NFromText.
template<typename T, bool Multiline = false>
struct TNFieldGS : FNFieldBase
{
    using Getter = TBaseDelegate<T>;
    using Setter = TBaseDelegate<void, T>;

    TNFieldGS(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, const FString& InLabel, const Getter& InGetter, const Setter& InSetter)
        : Node(InNode)
        , Block(InBlock)
        , Label(InLabel)
        , Get(InGetter)
        , Set(InSetter)
    {}

    virtual const FString& GetLabel() const override { return Label; }
    virtual bool IsNumericInput() const override { return std::is_arithmetic_v<T>; }

    virtual TSharedRef<SWidget> CreateFieldWidget() override
    {
        return SNew(SVerticalBox) 
            + SVerticalBox::Slot()
            .HAlign(IsNumericInput() ? HAlign_Right : HAlign_Fill)
            .AutoHeight()
            [
                SNew(SMultiLineEditableTextBox)
                .BackgroundColor(FSlateColor(FLinearColor::Transparent))
                .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                .ForegroundColor(FNarraStyle::Get()->C_DialogueRecordValue)
                .SelectAllTextWhenFocused(true)
                .WrapTextAt(400.0f)
                .AllowMultiLine(Multiline)
                .ModiferKeyForNewLine(EModifierKey::Shift)
                .Text_Lambda([this]()
                {
                    return NToText(Get.Execute());
                })
                .OnTextCommitted_Lambda([this](const FText& NewTextValue, ETextCommit::Type CommitInfo)
                {
                    T NewValue = NFromText<T>(NewTextValue);
                    if (Get.Execute() == NewValue)
                        return;
                
                    FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("%s changed"), *Label)));
                    Node->Modify();

                    Set.Execute(NewValue);
                })
            ]
            + SVerticalBox::Slot()
            .AutoHeight()
            [
                SNew(SBox)
                .Visibility(Multiline ? EVisibility::Collapsed : EVisibility::Visible)
                [
                    SNew(SSeparator)
                    .Orientation(Orient_Horizontal)
                ]
            ];
    };

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    FString Label;
    Getter Get;
    Setter Set;
};

template<> UNREALNARRAEDITOR_API TSharedRef<SWidget> TNFieldGS<bool>::CreateFieldWidget();

// Simple Field implementation
// Types other than int32, float, bool and FString require specializing of NToText and NFromText.
template<typename T, bool Multiline = false>
struct TNFieldRef : FNFieldBase
{
    // Wrapper with implicit conversions to / from T
    struct RefWrapper
    {
        RefWrapper(T& InData) : Data(InData) {}

        T& Data;

        operator T&() { return Data; }
        T& operator *() { return Data; }
    };

    TNFieldRef(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, const FString& InLabel, T& InRef)
        : Node(InNode)
        , Block(InBlock)
        , Label(InLabel)
        , Ref(InRef)
    {}

    virtual const FString& GetLabel() const override { return Label; }
    virtual bool IsNumericInput() const override { return std::is_arithmetic_v<T>; }

    virtual TSharedRef<SWidget> CreateFieldWidget() override 
    {
        return SNew(SVerticalBox)
            + SVerticalBox::Slot()
            .HAlign(IsNumericInput() ? HAlign_Right : HAlign_Fill)
            .AutoHeight()
            [
                SNew(SMultiLineEditableTextBox)
                .BackgroundColor(FSlateColor(FLinearColor::Transparent))
                .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                .ForegroundColor(FNarraStyle::Get()->C_DialogueRecordValue)
                .SelectAllTextWhenFocused(true)
                .WrapTextAt(400.0f)
                .AllowMultiLine(Multiline)
                .ModiferKeyForNewLine(EModifierKey::Shift)
                .Text_Lambda([this]()
                {
                    return NToText(*Ref);
                })
                .OnTextCommitted_Lambda([this](const FText& NewTextValue, ETextCommit::Type CommitInfo)
                {
                    T NewValue = NFromText<T>(NewTextValue);
                    if (*Ref == NewValue)
                        return;
                
                    FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("%s changed"), *Label)));
                    Node->Modify();

                    *Ref = NewValue;
                })
            ]
            + SVerticalBox::Slot()
            .AutoHeight()
            [
                SNew(SBox)
                .Visibility(Multiline ? EVisibility::Collapsed : EVisibility::Visible)
                [
                    SNew(SSeparator)
                    .Orientation(Orient_Horizontal)
                ]
            ];
    };

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    FString Label;
    RefWrapper Ref;
};

template<> UNREALNARRAEDITOR_API TSharedRef<SWidget> TNFieldRef<bool>::CreateFieldWidget();

// Combo field implementation
template<typename T> 
struct TNFieldComboGS : FNFieldBase
{
    using EType = TSharedPtr<T>;
    using Getter = TBaseDelegate<T>;
    using Setter = TBaseDelegate<void, T>;

    TNFieldComboGS(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, const FString& InLabel, const TArray<EType>& InOptions, const Getter& InGetter, const Setter& InSetter)
        : Node(InNode)
        , Block(InBlock)
        , Label(InLabel)
        , Get(InGetter)
        , Set(InSetter)
        , Options(InOptions)
    {}

    virtual const FString& GetLabel() const override { return Label; }

    virtual TSharedRef<SWidget> CreateFieldWidget() override
    {
        return SNew(SComboBox<EType>)
            .ForegroundColor(FNarraStyle::Get()->GetSlateColor("Color.ComboBoxArrow"))
            .ComboBoxStyle(FNarraStyle::Get(), "ComboBox")
            .OptionsSource(&Options)
            .OnSelectionChanged_Lambda([this](EType NewValue, ESelectInfo::Type SelectInfo)
            {
                if (Get.Execute() == *NewValue)
                    return;

                FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("%s changed"), *Label)));
                Node->Modify();
    
                Set.Execute(*NewValue);
            })
            .OnGenerateWidget_Lambda([](EType Value)
            {
                return SNew(STextBlock)
                    .Text(NToText(*Value))
                    .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                    .ColorAndOpacity(FNarraStyle::Get()->C_RecordValue);
            })
            .InitiallySelectedItem(Options.FindByPredicate([this](const EType& E) { return *E == Get.Execute(); }) 
                ? *Options.FindByPredicate([this](const EType& E) { return *E == Get.Execute(); }) 
                : nullptr)
            .Content()
            [
                SNew(STextBlock)
                .ColorAndOpacity(FNarraStyle::Get()->C_RecordValue)
                .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                .Text_Lambda([this]()
                {
                     return NToText(Get.Execute());
                })
            ];
    };

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    FString Label;
    Getter Get;
    Setter Set;
    TArray<EType> Options;
};

// Simple Combo field implementation
template<typename T> 
struct TNFieldComboRef : FNFieldBase
{
    using EType = TSharedPtr<T>;

    // Wrapper with implicit conversions to / from T
    struct RefWrapper
    {
        RefWrapper(T& InData) : Data(InData) {}

        T& Data;

        operator T&() { return Data; }
        T& operator *() { return Data; }
    };

    TNFieldComboRef(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, const FString& InLabel, const TArray<EType>& InOptions, T& InRef)
        : Node(InNode)
        , Block(InBlock)
        , Label(InLabel)
        , Ref(InRef)
        , Options(InOptions)
    {}

    virtual const FString& GetLabel() const override { return Label; }

    virtual TSharedRef<SWidget> CreateFieldWidget() override
    {
        return SNew(SComboBox<EType>)
            .ForegroundColor(FNarraStyle::Get()->GetSlateColor("Color.ComboBoxArrow"))
            .ComboBoxStyle(FNarraStyle::Get(), "ComboBox")
            .OptionsSource(&Options)
            .OnSelectionChanged_Lambda([this](EType NewValue, ESelectInfo::Type SelectInfo)
            {
                if (*Ref == *NewValue)
                    return;

                FScopedTransaction const Transaction(FText::FromString(FString::Printf(TEXT("%s changed"), *Label)));
                Node->Modify();
    
                *Ref = *NewValue;
            })
            .OnGenerateWidget_Lambda([](EType Value)
            {
                return SNew(STextBlock)
                    .Text(NToText(*Value))
                    .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                    .ColorAndOpacity(FNarraStyle::Get()->C_RecordValue);
            })
            .InitiallySelectedItem(*Options.FindByPredicate([this](const EType& E) { return *E == *Ref; }))
            .Content()
            [
                SNew(STextBlock)
                .ColorAndOpacity(FNarraStyle::Get()->C_RecordValue)
                .Font(FNarraStyle::Get()->GetFontStyle(FNarraStyle::Get()->F_NodeContent))
                .Text_Lambda([this]()
                {
                     return NToText(*Ref);
                })
            ];
    };

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    FString Label;
    RefWrapper Ref;
    TArray<EType> Options;
};

// Combo field implementation
struct UNREALNARRAEDITOR_API FNFieldAsset : FNFieldBase
{
    using Filter = TBaseDelegate<bool, UObject*>;
    using OnSetAsset = TBaseDelegate<void, UObject*>;
    static const Filter AcceptAll;
    static const OnSetAsset OnSetDoNothing;

    FNFieldAsset(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, const FString& InLabel, UClass* InAssetClass, int32 InIdx = 0, const Filter& InFilter = AcceptAll, const OnSetAsset& InOnSet = OnSetDoNothing)
        : Node(InNode)
        , Block(InBlock)
        , Label(InLabel)
        , AssetClass(InAssetClass)
        , Idx(InIdx)
        , FilterFunc(InFilter)
        , OnSetFunc(InOnSet)
    {}

    virtual const FString& GetLabel() const override { return Label; }
    virtual TSharedRef<SWidget> CreateFieldWidget() override;
    void CreateAssetPicker();
    void FillAssetPickerBox();
    virtual void InsertAssetIntoBlock(const FAssetData& Asset);
    virtual UObject* GetAsset();

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    FString Label;
    UClass* AssetClass;
    int32 Idx;
    Filter FilterFunc;
    OnSetAsset OnSetFunc;

    TSharedPtr<IMenu> Menu;
    TSharedPtr<SVerticalBox> AssetBox;
    TMap<int32, TSharedPtr<SBorder>> Borders;
    TArray<FAssetData> AllAssetData;
    FString NameFilter;
};

struct UNREALNARRAEDITOR_API FNFieldCustom : FNFieldBase
{
    FNFieldCustom(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, const FString& InLabel, TSharedRef<SWidget> InWidget)
        : Node(InNode)
        , Block(InBlock)
        , Label(InLabel)
        , CustomWidget(InWidget)
    {}

    virtual const FString& GetLabel() const override { return Label; }
    virtual TSharedRef<SWidget> CreateFieldWidget() override { return CustomWidget; }

    UNStoryGraphNode* Node;
    UNStoryBlock* Block;
    FString Label;
    TSharedRef<SWidget> CustomWidget;
};

// Internal helpers
template<typename T>
static auto _InternalCreateNFieldGS(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, FString InLabel, const TBaseDelegate<T>& InGetter, const TBaseDelegate<void, T>& InSetter) -> TSharedPtr<TNFieldGS<T>>
{
    return MakeShareable(new TNFieldGS<T>(InNode, InBlock, InLabel, InGetter, InSetter));
}

template<typename T>
static auto _InternalCreateNBodyFieldGS(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, FString InLabel, const TBaseDelegate<T>& InGetter, const TBaseDelegate<void, T>& InSetter) -> TSharedPtr<TNFieldGS<T, true>>
{
    return MakeShareable(new TNFieldGS<T, true>(InNode, InBlock, InLabel, InGetter, InSetter));
}

template<typename T>
static auto _InternalCreateNComboFieldGS(UNStoryGraphNode* InNode, UNStoryBlock* InBlock, FString InLabel, const TArray<TSharedPtr<T>>& InOptions, const TBaseDelegate<T>& InGetter, const TBaseDelegate<void, T>& InSetter) -> TSharedPtr<TNFieldComboGS<T>>
{
    return MakeShareable(new TNFieldComboGS<T>(InNode, InBlock, InLabel, InOptions, InGetter, InSetter));
}

// Macros
#define NFIELD_GS(InLabel, InGetter, InSetter) Fields.Add(_InternalCreateNFieldGS(GetStoryNode(), GetBlock(), InLabel, InGetter, InSetter))
#define NFIELD_Ref(InLabel, InVar) Fields.Add(MakeShareable(new TNFieldRef<decltype(InVar)>(GetStoryNode(), GetBlock(), InLabel, InVar)))
#define NFIELD_Combo_GS(InLabel, InOptions, InGetter, InSetter) Fields.Add(_InternalCreateNComboFieldGS(GetStoryNode(), GetBlock(), InLabel, InOptions, InGetter, InSetter))
#define NFIELD_Combo_Ref(InLabel, InOptions, InVar) Fields.Add(MakeShareable(new TNFieldComboRef<decltype(InVar)>(GetStoryNode(), GetBlock(), InLabel, InOptions, InVar)))
#define NFIELD_Asset(InLabel, InClass, ...) Fields.Add(MakeShareable(new FNFieldAsset(GetStoryNode(), GetBlock(), InLabel, InClass, __VA_ARGS__)))
#define NFIELD_Custom(InLabel, InWidget) Fields.Add(MakeShareable(new FNFieldCustom(GetStoryNode(), GetBlock(), InLabel, InWidget)))

#define NBODY_FIELD_GS(InLabel, InGetter, InSetter) BodyFields.Add(_InternalCreateNBodyFieldGS(GetStoryNode(), GetBlock(), InLabel, InGetter, InSetter))
#define NBODY_FIELD_Ref(InLabel, InVar) BodyFields.Add(MakeShareable(new TNFieldRef<decltype(InVar), true>(GetStoryNode(), GetBlock(), InLabel, InVar)))
    
inline bool operator==(const FText& A, const FText& B)
{
    return A.EqualTo(B);
}