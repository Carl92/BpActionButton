// Copyright Epic Games, Inc. All Rights Reserved.

#include "BlueprintActionButtonLibrary.h"
#include "EdGraphSchema_K2.h"

#define LOCTEXT_NAMESPACE "BlueprintActionButtonLibrary"

// --- 通用构造 ---

FEdGraphPinType UBlueprintActionButtonLibrary::MakePinType(FName PinCategory)
{
	FEdGraphPinType PinType;
	PinType.PinCategory = PinCategory;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakePinTypeWithSubObject(FName PinCategory, TSubclassOf<UObject> SubCategoryObject)
{
	FEdGraphPinType PinType;
	PinType.PinCategory = PinCategory;
	PinType.PinSubCategoryObject = SubCategoryObject;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeContainerPinType(FName PinCategory, EPinContainerType ContainerType)
{
	FEdGraphPinType PinType;
	PinType.PinCategory = PinCategory;
	PinType.ContainerType = ContainerType;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeObjectPinType(TSubclassOf<UObject> ObjectClass)
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Object;
	PinType.PinSubCategoryObject = ObjectClass;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakePinTypeByRef(FName PinCategory, bool bIsReference)
{
	FEdGraphPinType PinType;
	PinType.PinCategory = PinCategory;
	PinType.bIsReference = bIsReference;
	return PinType;
}

// --- 常用类型快捷构造 ---

FEdGraphPinType UBlueprintActionButtonLibrary::MakeBoolPinType()
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Boolean;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeIntPinType()
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Int;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeFloatPinType()
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Real;
	PinType.PinSubCategory = UEdGraphSchema_K2::PC_Double;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeStringPinType()
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_String;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeTextPinType()
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Text;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeNamePinType()
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Name;
	return PinType;
}

FEdGraphPinType UBlueprintActionButtonLibrary::MakeEnumPinType(UEnum* Enum)
{
	FEdGraphPinType PinType;
	PinType.PinCategory = UEdGraphSchema_K2::PC_Byte;
	PinType.PinSubCategoryObject = Enum;
	return PinType;
}

#undef LOCTEXT_NAMESPACE
