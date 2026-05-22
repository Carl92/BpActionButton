
#include "ActionButtonEditorToolbar.h"
#include "Animation/AnimInstance.h"
#include "ActionButtonUtility.h"
#include "Layout/Children.h"
#include "ToolMenus.h"
#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"
#include "Editor/Blutility/Classes/EditorUtilityBlueprint.h"

#define LOCTEXT_NAMESPACE "FActionButtonEditorModule"

FActionButtonEditorToolbar::~FActionButtonEditorToolbar()
{
	GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OnAssetOpenedInEditor().RemoveAll(this);
}

FActionButtonEditorToolbar::FActionButtonEditorToolbar()
	: CommandList(new FUICommandList),
	  ContextObject(nullptr)
{
}

void FActionButtonEditorToolbar::Initialize()
{
	BindCommands();
}

void FActionButtonEditorToolbar::BindCommands()
{
}

void FActionButtonEditorToolbar::BuildToolbar(FToolBarBuilder& ToolbarBuilder, UObject* InContextObject)
{
	if (!InContextObject)
	{
		return;
	}

	ToolbarBuilder.EndSection();
	ToolbarBuilder.BeginSection(NAME_None);

	// 动画资产编辑器传入的不是 UBlueprint，需监听 OnAssetOpenedInEditor 获取实际资产
	if (!Cast<UBlueprint>(InContextObject))
	{
		AnimAssetObject = InContextObject;
		GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OnAssetOpenedInEditor().AddRaw(this, &FActionButtonEditorToolbar::OnAssetOpened);
	}

	ToolbarBuilder.AddComboButton(
		FUIAction(),
		FOnGetContent::CreateLambda([this, InContextObject]()
		{
			FMenuBuilder MenuBuilder(true, CommandList);
			TArray<FAssetData> AssetList;
			GetBlutilityClasses(AssetList, UActionButtonUtility::StaticClass()->GetClassPathName());

			for (auto AssetData : AssetList)
			{
				const static FName NAME_CallInEditor(TEXT("CallInEditor"));

				const UEditorUtilityBlueprint* UtilityBlueprint = Cast<UEditorUtilityBlueprint>(AssetData.GetAsset());
				const UClass* BPClass = UtilityBlueprint->GeneratedClass.Get();

				UActionButtonUtility* Utility = Cast<UActionButtonUtility>(BPClass->GetDefaultObject());
				const TArray<TSoftClassPtr<UObject>>& classes = Utility->GetSupportedClasses();
				if (CheckClass(classes, InContextObject))
				{
					for (TFieldIterator<UFunction> FunctionIt(BPClass, EFieldIterationFlags::IncludeSuper); FunctionIt; ++FunctionIt)
					{
						if (UFunction* Func = *FunctionIt)
						{
							// 仅收集无返回值且标记 CallInEditor 的函数
							if (Func->HasMetaData(NAME_CallInEditor) && Func->GetReturnProperty() == nullptr)
							{
								FUIAction FUIAction(
									FExecuteAction::CreateLambda([this, InContextObject, Func, Utility]()
									{
										struct FRef
										{
											UObject* InObject;
										} FuncParams;

										FuncParams.InObject = GetContextObject(InContextObject);

										if (Func->IsNative())
										{
											FFrame Stack(Utility, Func, nullptr, nullptr, Func->ChildProperties);
											Func->Invoke(Utility, Stack, &FuncParams);
										}
										else
										{
											Utility->ProcessEvent(Func, &FuncParams);
										}
									}),
									FCanExecuteAction(),
									FIsActionChecked::CreateLambda([]() -> bool
									{
										return true;
									})
								);
								MenuBuilder.AddMenuEntry(FText::FromString(*Func->GetName()), FText::FromString(Func->GetDesc()), FSlateIcon(), FUIAction);
							}
						}
					}
				}
			}

			return MenuBuilder.MakeWidget();
		}),
		LOCTEXT("ActionButton_Label", "ActionButton"),
		LOCTEXT("ActionButton_ToolTip", "ActionButton"),
		TAttribute<FSlateIcon>::Create([]
		{
			return FSlateIcon("ActionButtonStyle", "ActionButton.PluginAction");
		})
	);

	ToolbarBuilder.EndSection();
}

void FActionButtonEditorToolbar::GetBlutilityClasses(TArray<FAssetData>& OutAssets, FTopLevelAssetPath InClassName)
{
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(TEXT("AssetRegistry"));
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

	TArray<FTopLevelAssetPath> BaseNames;
	BaseNames.Add(InClassName);
	TSet<FTopLevelAssetPath> DerivedClasses;
	AssetRegistry.GetDerivedClassNames(BaseNames, TSet<FTopLevelAssetPath>(), DerivedClasses);

	FARFilter Filter;
	Filter.ClassPaths.Add(UEditorUtilityBlueprint::StaticClass()->GetClassPathName());
	Filter.bRecursiveClasses = true;
	Filter.bRecursivePaths = true;

	TArray<FAssetData> AssetList;
	AssetRegistry.GetAssets(Filter, AssetList);

	for (const FAssetData& Asset : AssetList)
	{
		const EClassFlags BPFlags = static_cast<EClassFlags>(Asset.GetTagValueRef<uint32>(FBlueprintTags::ClassFlags));
		if (EnumHasAnyFlags(BPFlags, CLASS_Abstract | CLASS_Deprecated))
		{
			continue;
		}

		FAssetDataTagMapSharedView::FFindTagResult Result = Asset.TagsAndValues.FindTag(FBlueprintTags::GeneratedClassPath);
		if (Result.IsSet())
		{
			// Developers 目录下只加载当前用户的 Utility，避免加载他人私有扩展
			if (FPaths::IsUnderDirectory(Asset.PackagePath.ToString(), FPaths::GameDevelopersDir()))
			{
				if (!FPaths::IsUnderDirectory(Asset.PackagePath.ToString(), FPaths::GameUserDeveloperFolderName()))
				{
					continue;
				}
			}

			const FTopLevelAssetPath ClassObjectPath(FPackageName::ExportTextPathToObjectPath(Result.GetValue()));

			if (DerivedClasses.Contains(ClassObjectPath))
			{
				OutAssets.Add(Asset);
			}
		}
	}
}

bool FActionButtonEditorToolbar::CheckClass(TArray<TSoftClassPtr<UObject>> Classes, UObject* Object)
{
	const auto Blueprint = Cast<UBlueprint>(Object);
	if (Blueprint)
	{
		for (auto ClassPtr : Classes)
		{
			if (Blueprint->GeneratedClass->IsChildOf(ClassPtr.Get()))
			{
				return true;
			}
		}
	}
	else
	{
		if (AnimAssetObject.IsValid())
		{
			Object = AnimAssetObject.Get();
		}
		for (auto ClassPtr : Classes)
		{
			if (Object->IsA(ClassPtr.Get()))
			{
				return true;
			}
		}
	}
	return false;
}

void FActionButtonEditorToolbar::OnAssetOpened(UObject* Object, IAssetEditorInstance* Instance)
{
	if (!Cast<UBlueprint>(Object))
	{
		AnimAssetObject = Object;
	}
}

TSharedRef<FExtender> FActionButtonEditorToolbar::GetExtender(UObject* InContextObject)
{
	TSharedRef<FExtender> ToolbarExtender(new FExtender());
	const auto ExtensionDelegate = FToolBarExtensionDelegate::CreateLambda([this, InContextObject](FToolBarBuilder& ToolbarBuilder)
	{
		BuildToolbar(ToolbarBuilder, InContextObject);
	});
	ToolbarExtender->AddToolBarExtension("Debugging", EExtensionHook::After, CommandList, ExtensionDelegate);
	return ToolbarExtender;
}

void FActionButtonEditorToolbar::PluginAction_Executed()
{
	FText DialogText = FText::Format(
		LOCTEXT("1111111 PluginButtonDialogText", "Add code to {0} in {1} to override this button's actions"),
		FText::FromString(TEXT("FActionButtonModule::PluginButtonClicked()")),
		FText::FromString(TEXT("ActionButton.cpp"))
	);
	FMessageDialog::Open(EAppMsgType::Ok, DialogText);
}

UObject* FActionButtonEditorToolbar::GetContextObject(UObject* InContextObject)
{
	if (Cast<UBlueprint>(InContextObject))
	{
		return InContextObject;
	}

	return AnimAssetObject.Get();
}

#undef LOCTEXT_NAMESPACE
