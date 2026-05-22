// Copyright Epic Games, Inc. All Rights Reserved.

#include "BlueprintActionButtonStyle.h"
#include "Styling/SlateStyleRegistry.h"
#include "Interfaces/IPluginManager.h"
#include "Brushes/SlateImageBrush.h"
#include "Framework/Application/SlateApplication.h"

TSharedPtr<FSlateStyleSet> FBlueprintActionButtonStyle::StyleInstance = nullptr;

void FBlueprintActionButtonStyle::Initialize()
{
	if (StyleInstance.IsValid())
	{
		return;
	}

	StyleInstance = MakeShareable(new FSlateStyleSet(GetStyleSetName()));

	const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT("BlueprintActionButton"));
	if (!Plugin.IsValid())
	{
		return;
	}

	StyleInstance->SetContentRoot(Plugin->GetBaseDir() / TEXT("Resources"));

	const FVector2D Icon20x20(20.0f, 20.0f);
	const FVector2D Icon40x40(40.0f, 40.0f);

	// 工具栏图标：PNG 兼容性最好
	StyleInstance->Set(
		"ActionButton.PluginAction",
		new FSlateImageBrush(
			StyleInstance->RootToContentDir(TEXT("ButtonIcon"), TEXT(".png")),
			Icon20x20));

	StyleInstance->Set(
		"ActionButton.ToolbarIcon",
		new FSlateImageBrush(
			StyleInstance->RootToContentDir(TEXT("ButtonIcon"), TEXT(".png")),
			Icon40x40));

	// SVG 需使用 FSlateVectorImageBrush，不能用 FSlateImageBrush
	StyleInstance->Set(
		"ActionButton.PluginAction.SVG",
		new FSlateVectorImageBrush(
			StyleInstance->RootToContentDir(TEXT("ButtonIcon"), TEXT(".svg")),
			Icon20x20));

	FSlateStyleRegistry::RegisterSlateStyle(*StyleInstance);
}

void FBlueprintActionButtonStyle::Shutdown()
{
	if (StyleInstance.IsValid())
	{
		FSlateStyleRegistry::UnRegisterSlateStyle(*StyleInstance);
		StyleInstance.Reset();
	}
}

void FBlueprintActionButtonStyle::ReloadTextures()
{
	if (FSlateApplication::IsInitialized())
	{
		FSlateApplication::Get().GetRenderer()->ReloadTextureResources();
	}
}

const ISlateStyle& FBlueprintActionButtonStyle::Get()
{
	return *StyleInstance;
}

FName FBlueprintActionButtonStyle::GetStyleSetName()
{
	static const FName StyleSetName(TEXT("ActionButtonStyle"));
	return StyleSetName;
}
