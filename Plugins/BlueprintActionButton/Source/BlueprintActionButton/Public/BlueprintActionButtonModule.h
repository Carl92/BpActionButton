// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

class FToolBarBuilder;
class FMenuBuilder;
class FBlueprintToolbar;
class FAnimationBlueprintToolbar;
class FMainMenuToolbar;
class FAnimationToolbar;

/**
 * BlueprintActionButton 插件主模块。
 * 负责注册 Slate 样式，并在引擎初始化完成后挂载各编辑器工具栏扩展。
 */
class FBlueprintActionButtonModule : public IModuleInterface
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;

	void PluginButtonClicked();

private:
	/** 引擎完全初始化后注册各工具栏（此时 GEditor 可用） */
	void OnPostEngineInit();

	void RegisterMenus();
	void AddToolbarExtension(FToolBarBuilder& Builder);

private:
	TSharedPtr<class FUICommandList> PluginCommands;

	/** 各编辑器上下文对应的工具栏扩展 */
	TSharedPtr<FBlueprintToolbar> BlueprintToolbar;
	TSharedPtr<FAnimationBlueprintToolbar> AnimationBlueprintToolbar;
	TSharedPtr<FAnimationToolbar> AnimationToolbar;
	TSharedPtr<FMainMenuToolbar> MainMenuToolbar;
};
