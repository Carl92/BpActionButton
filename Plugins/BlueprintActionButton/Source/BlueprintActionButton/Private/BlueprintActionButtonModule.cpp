// Copyright Epic Games, Inc. All Rights Reserved.

#include "BlueprintActionButtonModule.h"

#include "BlueprintActionButtonStyle.h"
#include "Misc/MessageDialog.h"
#include "ToolMenus.h"
#include "Toolbars/BlueprintToolbar.h"
#include "Toolbars/MainMenuToolbar.h"
#include "Toolbars/AnimationBlueprintToolbar.h"
#include "Toolbars/AnimationToolbar.h"

#define LOCTEXT_NAMESPACE "FBlueprintActionButtonModule"

void FBlueprintActionButtonModule::StartupModule()
{
	// 注册 Slate 图标样式；具体工具栏挂载延迟到 OnPostEngineInit
	FBlueprintActionButtonStyle::Initialize();

	FCoreDelegates::OnPostEngineInit.AddRaw(this, &FBlueprintActionButtonModule::OnPostEngineInit);

	// 预创建各编辑器上下文的工具栏扩展实例
	MainMenuToolbar = MakeShareable(new FMainMenuToolbar);
	BlueprintToolbar = MakeShareable(new FBlueprintToolbar);
	AnimationBlueprintToolbar = MakeShareable(new FAnimationBlueprintToolbar);
	AnimationToolbar = MakeShareable(new FAnimationToolbar);
}

void FBlueprintActionButtonModule::OnPostEngineInit()
{
	if (!GEditor)
	{
		// -game 模式下无编辑器，跳过工具栏注册
		return;
	}

	// Slate 就绪后刷新纹理，确保自定义图标正确显示
	FBlueprintActionButtonStyle::ReloadTextures();

	MainMenuToolbar->Initialize();
	BlueprintToolbar->Initialize();
	AnimationBlueprintToolbar->Initialize();
	AnimationToolbar->Initialize();
}

void FBlueprintActionButtonModule::ShutdownModule()
{
	UToolMenus::UnRegisterStartupCallback(this);
	UToolMenus::UnregisterOwner(this);

	FBlueprintActionButtonStyle::Shutdown();
}

void FBlueprintActionButtonModule::PluginButtonClicked()
{
	FText DialogText = FText::Format(
		LOCTEXT("PluginButtonDialogText", "Add code to {0} in {1} to override this button's actions"),
		FText::FromString(TEXT("FBlueprintActionButtonModule::PluginButtonClicked()")),
		FText::FromString(TEXT("ActionButton.cpp"))
	);
	FMessageDialog::Open(EAppMsgType::Ok, DialogText);
}

void FBlueprintActionButtonModule::RegisterMenus()
{
}

void FBlueprintActionButtonModule::AddToolbarExtension(FToolBarBuilder& Builder)
{
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FBlueprintActionButtonModule, BlueprintActionButton)
