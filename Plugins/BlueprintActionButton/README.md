# BlueprintActionButton

> 通过 Editor Utility Blueprint，向指定类型的编辑器工具栏添加下拉操作按钮。

## 功能

- 扫描项目中继承 `UActionButtonUtility` 的 Editor Utility Blueprint
- 根据 `SupportedClasses` 过滤，仅在匹配的编辑器中显示按钮
- 将 Utility 中带 `CallInEditor` 且无返回值的函数动态填充为菜单项
- 点击菜单项时，以当前编辑上下文对象作为 `InObject` 参数调用函数
- 提供 `UBlueprintActionButtonLibrary`，用于在蓝图中构造 `FEdGraphPinType`

## 安装

### 作为项目插件（当前方式）

插件位于 `Plugins/BlueprintActionButton/`，随项目一起编译即可。

### 迁移到其他项目

1. 复制整个 `BlueprintActionButton` 文件夹到目标项目的 `Plugins/` 目录
2. 重新生成 Visual Studio 项目文件并编译
3. 在 **Edit → Plugins** 中确认插件已启用

## 使用方法

### 1. 创建 Utility 蓝图

1. 在 Content Browser 中右键 → **Editor Utilities → Editor Utility Blueprint**
2. 选择父类 **ActionButtonUtility**
3. 在 **Class Defaults** 中配置 **Supported Classes**（声明此 Utility 支持哪些资产类型）

### 2. 添加可执行函数

在 Utility 蓝图中创建函数，需满足：

- 勾选 **Call In Editor**
- 无返回值
- 接受一个 `UObject*` 参数（运行时传入当前编辑上下文对象）

示例：在蓝图编辑器中，`InObject` 为当前打开的 `UBlueprint`；在关卡编辑器中，`InObject` 为 `UWorld`。

### 3. 使用 ActionButton

打开对应类型的资产编辑器，在工具栏 **Debugging** 区域之后（或关卡编辑器用户工具栏）找到 **ActionButton** 下拉按钮，点击即可看到匹配的 Utility 函数列表。

## 支持的编辑器

| 类 | 挂载位置 |
|----|---------|
| `FMainMenuToolbar` | 关卡编辑器主工具栏（`LevelEditor.LevelEditorToolBar.User`） |
| `FBlueprintToolbar` | 蓝图编辑器工具栏 |
| `FAnimationBlueprintToolbar` | 动画蓝图编辑器工具栏 |
| `FAnimationToolbar` | 动画序列/资产编辑器工具栏 |

## 蓝图 API

`UBlueprintActionButtonLibrary` 提供以下函数（分类：`BlueprintActionButton | PinType`）：

| 函数 | 说明 |
|------|------|
| `MakePinType` | 按 PinCategory 创建 Pin 类型 |
| `MakePinTypeWithSubObject` | 带子类对象的 Pin 类型 |
| `MakeContainerPinType` | Array / Set / Map 容器类型 |
| `MakeObjectPinType` | 指定类的 Object 引用 |
| `MakePinTypeByRef` | 引用传递的 Pin 类型 |
| `MakeBoolPinType` 等 | 常用类型的快捷构造 |

## 自定义图标

图标资源位于 `Resources/` 目录：

```
Resources/
├── ButtonIcon.png    # 工具栏图标（推荐，兼容性最好）
├── ButtonIcon.svg    # 矢量图标（需使用 FSlateVectorImageBrush）
└── Icon128.png       # 备用
```

替换 `ButtonIcon.png` 后重新编译即可。Style 注册见 `BlueprintActionButtonStyle.cpp`，图标键名：

- `ActionButton.PluginAction` — 20×20，工具栏组合按钮
- `ActionButton.ToolbarIcon` — 40×40
- `ActionButton.PluginAction.SVG` — SVG 版本

## 源码结构

```
Source/BlueprintActionButton/
├── Public/
│   ├── BlueprintActionButtonModule.h      # 插件主模块
│   ├── BlueprintActionButtonStyle.h       # Slate 图标样式
│   ├── BlueprintActionButtonLibrary.h     # 蓝图函数库
│   ├── ActionButtonUtility.h              # Utility 基类
│   └── Toolbars/
│       ├── ActionButtonEditorToolbar.h    # 工具栏扩展基类
│       ├── MainMenuToolbar.h              # 关卡编辑器
│       ├── BlueprintToolbar.h             # 蓝图编辑器
│       ├── AnimationBlueprintToolbar.h    # 动画蓝图编辑器
│       └── AnimationToolbar.h             # 动画资产编辑器
└── Private/
    └── （对应 .cpp 实现）
```

## 依赖模块

- Core / CoreUObject / Engine
- Slate / SlateCore / EditorStyle
- UnrealEd / LevelEditor / ToolMenus
- BlueprintGraph / Blutility / Projects
- AnimationBlueprintEditor

## 注意事项

- 仅 **Editor** 模块，不会打包到 Shipping 构建
- `Developers/` 目录下的 Utility 仅加载当前用户文件夹内的资产，避免加载他人私有扩展
- Utility 函数必须无返回值且带 `CallInEditor` 元数据才会出现在菜单中

## 版本

- **Version**: 1.0
- **Author**: carl
