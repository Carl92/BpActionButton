#include "AnimationBlueprintToolbar.h"
#include "IAnimationBlueprintEditorModule.h"
#include "IPersonaToolkit.h"

void FAnimationBlueprintToolbar::Initialize()
{
	FActionButtonEditorToolbar::Initialize();

	auto& AnimationBlueprintEditorModule = FModuleManager::LoadModuleChecked<IAnimationBlueprintEditorModule>("AnimationBlueprintEditor");
	auto& ToolbarExtenders = AnimationBlueprintEditorModule.GetAllAnimationBlueprintEditorToolbarExtenders();
	ToolbarExtenders.Add(IAnimationBlueprintEditorModule::FAnimationBlueprintEditorToolbarExtender::CreateLambda(
		[&](const TSharedRef<FUICommandList>, const TSharedRef<IAnimationBlueprintEditor> Editor)
		{
			const auto TargetObject = Editor->GetPersonaToolkit()->GetAnimBlueprint();
			return GetExtender(TargetObject);
		}));
}
