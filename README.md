
☢️该项目是基于`Win32API(非MFC)`编写(学习目的),不可能避免会导致以下情况：
 - 内存泄漏
 - 致命错误
 - UI错误
 - 进程装死

### 工具链

- [mise](https://mise.jdx.dev/) 管理 Zig 0.17.0（见 `mise.toml`，`zig build` 完成编译、链接与资源编译）

### 构建

```sh
mise install                              # 按 mise.toml 安装 Zig 0.17.0
mise exec -- zig build                    # 正式版（ReleaseSmall），输出 bin/time-devourer.exe
mise exec -- zig build -Doptimize=Debug   # 调试版（定义 _DEBUG）
```

本机已通过 mise 安装 Zig 时，也可直接运行 `zig build`（`mise exec -- zig version` 应为 `0.17.0`）。

### Shotsnap
<img width="513" height="184" alt="圖片" src="https://github.com/user-attachments/assets/cb252d64-d6b8-45e0-9171-055de8e261a9" />
