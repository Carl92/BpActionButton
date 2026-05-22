// Copyright Epic Games, Inc. All Rights Reserved.

#include "ActionButtonUtility.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "AssetRegistry/IAssetRegistry.h"

#define LOCTEXT_NAMESPACE "ActionButtonUtility"

TArray<FAssetData> UActionButtonUtility::GetReferencers(UObject* Object, TSoftClassPtr<UObject> ClassToFilter)
{
	TArray<FAssetData> AssetDatas;
	FAssetRegistryModule& AssetRegistryModule = FModuleManager::LoadModuleChecked<FAssetRegistryModule>(FName("AssetRegistry"));
	IAssetRegistry& AssetRegistry = AssetRegistryModule.Get();

	TArray<FAssetIdentifier> Referencers;
	AssetRegistry.GetReferencers(Object->GetOuter()->GetFName(), Referencers);
	for (auto Referencer : Referencers)
	{
		TArray<FAssetData> ReferencerAssets;
		AssetRegistry.GetAssetsByPackageName(Referencer.PackageName, ReferencerAssets);

		for (const FAssetData& AssetData : ReferencerAssets)
		{
			if (AssetData.GetAsset()->IsA(ClassToFilter.Get()))
			{
				AssetDatas.Add(AssetData);
			}
		}
	}
	return AssetDatas;
}

UObject* UActionButtonUtility::GetEditedObject(UObject* Object)
{
	IAssetEditorInstance* AssetEditor = GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->FindEditorForAsset(Object, false);
	if (AssetEditor)
	{
		FAssetEditorToolkit* AssetEditorToolkit = static_cast<FAssetEditorToolkit*>(AssetEditor);
		if (AssetEditorToolkit)
		{
			const TArray<UObject*>* Objects = AssetEditorToolkit->GetObjectsCurrentlyBeingEdited();
			if (Objects->Num() > 0)
			{
				return (*Objects)[0];
			}
		}
	}
	return Object;
}

#undef LOCTEXT_NAMESPACE
