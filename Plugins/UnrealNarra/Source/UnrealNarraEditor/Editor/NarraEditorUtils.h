#pragma once
#include "EdGraph/EdGraphPin.h"
#include "Json/Public/Dom/JsonObject.h"
#include "Json/Public/Dom/JsonValue.h"
#include "Json/Public/Serialization/JsonWriter.h"
#include "Json/Public/Serialization/JsonSerializer.h"

namespace Pins
{
    static const FString InPhantom = TEXT("IN_PHANTOM");
	static const FString OutDefault = TEXT("OUT_DEFAULT");
    static const FString OutPhantom = TEXT("OUT_PHANTOM");
	static const FString BranchFalse = TEXT("OUT_BranchFalse");
	static const FString StoryFail = TEXT("OUT_StoryFail");
}

int32 GetPinIndex(const class UEdGraphPin* TargetPin);
int32 GetPinIndexInDirection(const class UEdGraphPin* TargetPin, enum EEdGraphPinDirection Dir);
UEdGraphPin* GetPinFromDirIndex(UEdGraphNode* Node, int32 DirIdx, EEdGraphPinDirection Dir);
UObject* CreateNewAsset(UClass* AssetClass, const FString& Name = "", const FString& Path = "");

template<typename T>
void SaveAssetMeta(T* Asset, TSharedPtr<FJsonObject> MetaObj)
{
}

template<typename T>
void SerializeDataAssets(TArray<TSharedPtr<FJsonValue>>& JSONObj)
{
    // Load all existing assets of class
    FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>("AssetRegistry");
    TArray<FAssetData> AssetData;

    AssetRegistryModule.Get().GetAssetsByClass(T::StaticClass()->GetFName(), AssetData);

    TArray<TSharedPtr<FJsonValue>> AssetArrayJSON;
    for (auto&& ObjData : AssetData)
    {
        TSharedPtr<FJsonObject> JSON = MakeShareable(new FJsonObject);
        JSON->SetStringField(TEXT("Class"), T::StaticClass()->GetName());
        JSON->SetStringField(TEXT("Uri"), FSoftObjectPath(ObjData.GetAsset()).ToString());

        TSharedPtr<FJsonObject> JSONMeta = MakeShareable(new FJsonObject);
        SaveAssetMeta(Cast<T>(ObjData.GetAsset()), JSONMeta);
        JSON->SetObjectField("Meta", JSONMeta);

        JSONObj.Push(MakeShareable(new FJsonValueObject(JSON)));
    }
}

template<typename T>
static const TArray<TSharedPtr<T>>& GetEnumsForComboBox(const TCHAR* Name)
{
	static UEnum* const Enum = FindObjectChecked<UEnum>(ANY_PACKAGE, Name);
	static TArray<TSharedPtr<T>> Result;

	if (!Result.Num())
		for (int32 i = 0; i < Enum->NumEnums() - 1; ++i)
			Result.Add(MakeShareable(new T(static_cast<T>(i))));

	return Result;
}

#define GET_ENUMS_FOR_COMBO_BOX(Enum) GetEnumsForComboBox<Enum>(TEXT(#Enum))

UENUM()
// WARNING! Values sorted by correctness!
enum class ENValidationState
{
	Valid = 0,
	EndUnreachable = 1,
	Warning = 2,
	Error = 3,
};

UENUM()
enum class ENNodeTraction
{
	Hidden,
	Unknown,
	Passthrough,
	Blocking
};