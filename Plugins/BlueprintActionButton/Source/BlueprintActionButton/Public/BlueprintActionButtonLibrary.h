// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "EdGraph/EdGraphPin.h"
#include "BlueprintActionButtonLibrary.generated.h"

/**
 * 编辑器蓝图函数库。
 * 提供在蓝图中构造 FEdGraphPinType 的辅助函数，用于动态创建/修改蓝图节点引脚类型。
 */
UCLASS()
class UBlueprintActionButtonLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
	/**
	 * Create a simple pin type by category name (e.g. "bool", "int", "float", "object", "class", "string", "text", "name", etc.)
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakePinType(FName PinCategory);

	/**
	 * Create a pin type with a sub-category object (e.g. for object references to a specific class).
	 * @param PinCategory		The pin category (e.g. "object", "class")
	 * @param SubCategoryObject	The sub-category object (e.g. a UClass for object/class types)
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakePinTypeWithSubObject(FName PinCategory, TSubclassOf<UObject> SubCategoryObject);

	/**
	 * Create a pin type for a container (Array / Set / Map).
	 * @param PinCategory		The pin category (e.g. "int", "float", "object", etc.)
	 * @param ContainerType		The container type (None, Array, Set, Map)
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeContainerPinType(FName PinCategory, EPinContainerType ContainerType);

	/**
	 * Create a pin type for an object reference to a specific class.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeObjectPinType(TSubclassOf<UObject> ObjectClass);

	/**
	 * Create a pin type that is passed by reference.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakePinTypeByRef(FName PinCategory, bool bIsReference);

	/**
	 * Create a boolean pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeBoolPinType();

	/**
	 * Create an integer pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeIntPinType();

	/**
	 * Create a float (real) pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeFloatPinType();

	/**
	 * Create a string pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeStringPinType();

	/**
	 * Create a text pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeTextPinType();

	/**
	 * Create a name pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeNamePinType();

	/**
	 * Create an enum pin type.
	 */
	UFUNCTION(BlueprintPure, Category = "BlueprintActionButton|PinType")
	static FEdGraphPinType MakeEnumPinType(UEnum* Enum);
};
