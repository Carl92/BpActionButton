// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Editor/Blutility/Classes/EditorUtilityObject.h"
#include "Editor/Blutility/Public/IEditorUtilityExtension.h"
#include "ActionButtonUtility.generated.h"

/**
 * ActionButton 工具蓝图基类。
 * 继承此类的 Editor Utility Blueprint 可在 SupportedClasses 中声明支持的资产类型，
 * 其带 CallInEditor 元数据的函数会出现在对应编辑器工具栏的下拉菜单中。
 */
UCLASS(Abstract, hideCategories=(Object), Blueprintable)
class UActionButtonUtility : public UEditorUtilityObject, public IEditorUtilityExtension
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category = "Assets")
	const TArray<TSoftClassPtr<UObject>>& GetSupportedClasses() const { return SupportedClasses; }

protected:
	/** 查找引用指定对象且类型匹配 ClassToFilter 的资产 */
	UFUNCTION(BlueprintCallable)
	TArray<FAssetData> GetReferencers(UObject* Object, TSoftClassPtr<UObject> ClassToFilter);

	/** 获取资产当前正在编辑器中编辑的对象（如 AnimSequence 编辑器中的实际资产） */
	UFUNCTION(BlueprintPure, Category = "Assets")
	UObject* GetEditedObject(UObject* Object);

private:
	/** 声明此 Utility 支持哪些类型，用于工具栏菜单过滤 */
	UPROPERTY(EditDefaultsOnly, Category="Assets", meta=(AllowAbstract))
	TArray<TSoftClassPtr<UObject>> SupportedClasses;
};
