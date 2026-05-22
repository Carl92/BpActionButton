#pragma once

#include "ActionButtonEditorToolbar.h"

/** 关卡编辑器主工具栏上的 ActionButton 下拉按钮（上下文为 UWorld） */
class FMainMenuToolbar : FActionButtonEditorToolbar
{
public:
	virtual void Initialize() override;

	TSharedRef<SWidget> GenerateSettingsMenu();
};
