# BpActionButton

基于 Unreal Engine 的示例项目，集成了 **BlueprintActionButton** 编辑器插件。

## 简介

BlueprintActionButton 允许通过 Editor Utility Blueprint 向指定类型的编辑器工具栏动态添加下拉操作按钮。在 Utility 蓝图中编写带 `CallInEditor` 标记的函数，即可在对应编辑器（蓝图、动画蓝图、动画资产、关卡编辑器等）的工具栏中看到并执行这些操作。

## 项目结构

```
BpActionButton/
├── BpActionButton.uproject          # 项目文件
├── Source/                          # 游戏模块源码
└── Plugins/
    └── BlueprintActionButton/       # 插件目录（详见插件 README）
```

## 快速开始

1. 用 Unreal Engine 打开 `BpActionButton.uproject`
2. 编译编辑器（首次打开会提示编译）
3. 在编辑器中创建继承 `ActionButtonUtility` 的 Editor Utility Blueprint
4. 在 Class Defaults 中配置 `Supported Classes`，并添加带 `CallInEditor` 的函数
5. 打开对应类型的资产编辑器，在工具栏找到 **ActionButton** 下拉按钮

## 支持的编辑器上下文

| 编辑器 | 上下文对象 |
|--------|-----------|
| 关卡编辑器主工具栏 | `UWorld` |
| 蓝图编辑器 | 当前 `UBlueprint` |
| 动画蓝图编辑器 | 当前 AnimBlueprint |
| 动画资产编辑器 | 当前 AnimationAsset |

## 插件文档

详细使用说明、API 与自定义图标配置请参阅：

[Plugins/BlueprintActionButton/README.md](Plugins/BlueprintActionButton/README.md)

## 作者

carl
