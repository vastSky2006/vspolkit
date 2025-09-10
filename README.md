# VSPolkit
一个基于 Qt6 和 Polkit 的图形化身份验证代理程序。

## 功能特性
- 提供图形化界面进行权限认证
- 支持显示认证动作详情（Action ID、图标、附加信息等）
- 支持密码输入与回显控制
- 支持错误提示与信息展示
- 支持多用户身份选择（预留接口）

## 依赖
- Qt6
- polkit-qt6-1
- C++23 兼容编译器（GCC 或 Clang）

## 构建
本项目使用 CMake 构建，支持多种编译预设（Presets）。

### 使用 GCC 编译（Debug）
```bash
cmake --preset=gcc-debug
cmake --build --preset=build-gcc-debug
```

### 使用 Clang 编译（Debug）
```bash
cmake --preset=clang-debug
cmake --build --preset=build-clang-debug
```

### 使用 GCC 编译（Release）
```bash
cmake --preset=gcc-debug
cmake --build --preset=build-gcc-debug
```

### 使用 Clang 编译（Release）
```bash
cmake --preset=clang-debug
cmake --build --preset=build-clang-debug
```

## 安装
构建完成后，可执行文件位于`build/{preset-name}/bin/main`。
也可使用`make install`（或`ninja install`）安装到系统目录（需配置`CMAKE_INSTALL_PREFIX`）。
对于Arch用户，AUR上有现成软件包“vspolkit-bin”，可以直接使用yay等AUR助手安装

## 使用
运行编译后的`main`程序即可启动认证代理。当系统中有权限请求时，会自动弹出认证窗口。

## 许可证
本项目采用 LGPL-3.0 许可证。详细信息请查看 LICENSE 文件。

## 参与贡献
欢迎提交 Issue 和 Pull Request。