#include "AnimationToolbar.h"
#include "IAnimationEditorModule.h"
#include "IPersonaToolkit.h"

void FAnimationToolbar::Initialize()
{
	FActionButtonEditorToolbar::Initialize();

	auto& AnimationEditorModule = FModuleManager::LoadModuleChecked<IAnimationEditorModule>("AnimationEditor");

	AnimationEditorModule.GetAllAnimationEditorToolbarExtenders().Add(IAnimationEditorModule::FAnimationEditorToolbarExtender::CreateLambda(
		[&](const TSharedRef<FUICommandList>, TSharedRef<IAnimationEditor> Editor)
		{
			TSharedRef<FExtender> ToolbarExtender(new FExtender());
			const auto TargetObject = Editor->GetPersonaToolkit()->GetAnimationAsset();
			ToolbarExtender->AddToolBarExtension("MakeStaticMesh", EExtensionHook::Before, CommandList,
				FToolBarExtensionDelegate::CreateLambda([this, TargetObject](FToolBarBuilder& ToolbarBuilder)
				{
					BuildToolbar(ToolbarBuilder, TargetObject);
				}));
			return ToolbarExtender;
		}));
}
