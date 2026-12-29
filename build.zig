const std = @import("std");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{
        .default_target = .{
            .cpu_arch = .x86_64,
            .os_tag = .windows,
            .abi = .gnu,
        },
    });

    // 默认构建正式版（ReleaseSmall，不定义 _DEBUG）；
    // 使用 `zig build -Doptimize=Debug` 得到调试版。
    const optimize = b.option(
        std.builtin.Optimize,
        "optimize",
        "Optimization mode: Debug, ReleaseSafe, ReleaseFast, ReleaseSmall (default: ReleaseSmall)",
    ) orelse .small;

    const mod = b.createModule(.{
        .target = target,
        .optimize = optimize,
        .link_libc = true,
        .link_libcpp = true,
    });

    mod.addIncludePath(b.path("."));
    mod.addCMacro("UNICODE", "1");
    mod.addCMacro("_UNICODE", "1");
    if (optimize == .debug) {
        mod.addCMacro("_DEBUG", "1");
    }

    mod.addCSourceFiles(.{
        .files = &.{
            "date.cpp",
            "digital_font.cpp",
            "main.cpp",
            "setting_window.cpp",
            "test_window.cpp",
            "time_window.cpp",
            "tray.cpp",
            "window_animation.cpp",
        },
        .flags = &.{ "-std=c++17", "-Wall", "-Wextra", "-Wimplicit-fallthrough" },
    });

    mod.addWin32ResourceFile(.{
        .file = b.path("timer.rc"),
        .include_paths = &.{b.path(".")},
    });

    mod.linkSystemLibrary("shlwapi", .{ .needed = true });
    mod.linkSystemLibrary("gdi32", .{});

    const exe = b.addExecutable(.{
        .name = "time-devourer",
        .root_module = mod,
    });
    // zig cc 会忽略 -mwindows，需通过 Zig 自身的 subsystem 设置 GUI 子系统。
    exe.subsystem = .windows;

    // 保持原有输出位置：仓库根目录 bin/time-devourer.exe
    const update = b.addUpdateSourceFiles();
    update.addCopyFileToSource(exe.getEmittedBin(), "bin/time-devourer.exe");
    b.getInstallStep().dependOn(&update.step);
}
