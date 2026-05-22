#pragma once

#include "BlueprintEditor.h"

class FAnimationEditor;

/**
 * 编辑器工具栏扩展基类。
 * 扫描项目中继承 UActionButtonUtility 的蓝图，将其 CallInEditor 函数
 * 动态填充到下拉菜单，并在点击时以当前编辑上下文对象作为参数调用。
 */
class FActionButtonEditorToolbar
{
public:
	virtual ~FActionButtonEditorToolbar();

	FActionButtonEditorToolbar();

	TSharedRef<FUICommandList> GetCommandList() const
	{
		return CommandList;
	}

	virtual void Initialize();

	/** 动画资产编辑器打开时更新上下文对象 */
	void OnAssetOpened(UObject* Object, IAssetEditorInstance* Instance);

protected:
	virtual void BindCommands();

	/** 构建 ActionButton 下拉组合按钮及其动态菜单 */
	void BuildToolbar(FToolBarBuilder& ToolbarBuilder, UObject* InContextObject);

	/** 收集项目中所有继承指定基类的 Editor Utility Blueprint 资产 */
	void GetBlutilityClasses(TArray<FAssetData>& OutAssets, FTopLevelAssetPath InClassName);

	/** 判断 Utility 的 SupportedClasses 是否匹配当前编辑对象 */
	bool CheckClass(TArray<TSoftClassPtr<UObject>> Classes, UObject* Object);

	/** 创建工具栏扩展器，插入到 "Debugging" 区域之后 */
	TSharedRef<FExtender> GetExtender(UObject* InContextObject);

	void PluginAction_Executed();

	/** 蓝图编辑器用 InContextObject；动画编辑器用 AnimAssetObject */
	UObject* GetContextObject(UObject* InContextObject);

	const TSharedRef<FUICommandList> CommandList;

	UObject* ContextObject;
	/** 动画资产编辑器的当前上下文（非 UBlueprint 时使用） */
	TWeakObjectPtr<UObject> AnimAssetObject;
};
