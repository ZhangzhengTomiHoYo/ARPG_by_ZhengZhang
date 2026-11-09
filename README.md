# ARPG_by_ZhengZhang

Unreal Engine 5.3 C++ ARPG 学习项目。

## 环境

- Unreal Engine 5.3
- Visual Studio 2022，安装“使用 C++ 的游戏开发”、MSVC 和 Windows SDK
- Git

## 首次使用

```powershell
git clone https://github.com/ZhangzhengTomiHoYo/ARPG_by_ZhengZhang.git
cd ARPG_by_ZhengZhang
```

右键 `Warrior.uproject`，选择 Generate Visual Studio project files。
打开生成的 `Warrior.sln`，使用 Development Editor / Win64 编译 Warrior，随后打开 `Warrior.uproject`。
默认地图为 `/Game/Maps/FeatureDevMap`，首次打开需要等待着色器编译。
若提示引擎版本不匹配，请先安装 UE 5.3，避免直接转换到其他版本。

## 版本管理

提交 Source、Config、Content 和项目描述文件。代码和 UE 素材均由普通 Git 管理。
Binaries、Intermediate、Saved、DerivedDataCache 和本机 IDE 缓存由本机重新生成。
修改素材后正常执行 git add / git commit / git push。


