#include "MainMenuToolbar.h"

#include "CoreMinimal.h"
#include "ActionButtonUtility.h"
#include "Editor/Blutility/Classes/EditorUtilityBlueprint.h"

#define LOCTEXT_NAMESPACE "FActionButtonEditorModule"

void FMainMenuToolbar::Initialize()
{
	FActionButtonEditorToolbar::Initialize();

	// 扩展关卡编辑器用户工具栏区域
	UToolMenu* ToolbarMenu = UToolMenus::Get()->ExtendMenu("LevelEditor.LevelEditorToolBar.User");
	FToolMenuSection& Section = ToolbarMenu->AddSection("ActionButton");
	Section.AddEntry(FToolMenuEntry::InitComboButton(
		"ActionButton",
		FUIAction(),
		FOnGetContent::CreateRaw(this, &FMainMenuToolbar::GenerateSettingsMenu),
		FText::GetEmpty(),
		FText::GetEmpty(),
		FSlateIcon("ActionButtonStyle", "ActionButton.PluginAction")));
}

TSharedRef<SWidget> FMainMenuToolbar::GenerateSettingsMenu()
{
	FMenuBuilder MenuBuilder(true, CommandList);
	MenuBuilder.BeginSection(NAME_None, LOCTEXT("Section_Action", "Action"));

	if (UWorld* EditorWorld = GEditor->GetEditorWorldContext().World())
	{
		TArray<FAssetData> AssetList;
		GetBlutilityClasses(AssetList, UActionButtonUtility::StaticClass()->GetClassPathName());
		for (auto AssetData : AssetList)
		{
			const static FName NAME_CallInEditor(TEXT("CallInEditor"));

			const UEditorUtilityBlueprint* UtilityBlueprint = Cast<UEditorUtilityBlueprint>(AssetData.GetAsset());
			const UClass* BPClass = UtilityBlueprint->GeneratedClass.Get();

			UActionButtonUtility* Utility = Cast<UActionButtonUtility>(BPClass->GetDefaultObject());
			const TArray<TSoftClassPtr<UObject>>& classes = Utility->GetSupportedClasses();
			// 主菜单工具栏仅显示支持 UWorld 的 Utility
			if (classes.Contains(UWorld::StaticClass()))
			{
				for (TFieldIterator<UFunction> FunctionIt(BPClass, EFieldIterationFlags::IncludeSuper); FunctionIt; ++FunctionIt)
				{
					if (UFunction* Func = *FunctionIt)
					{
						if (Func->HasMetaData(NAME_CallInEditor) && Func->GetReturnProperty() == nullptr)
						{
							FUIAction FUIAction(
								FExecuteAction::CreateLambda([=, this]()
								{
									struct FRef
									{
										UObject* InObject;
									} FuncParams;

									FuncParams.InObject = EditorWorld;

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
	}
	MenuBuilder.EndSection();
	return MenuBuilder.MakeWidget();
}

#undef LOCTEXT_NAMESPACE
