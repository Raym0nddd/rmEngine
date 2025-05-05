add_rules("mode.debug", "mode.release")

-- 指定为c++17
set_languages("c++17")

-- 链接mono的相关变量
local mode = is_mode("debug") and "debug" or "release"
local mono_include_path = "$(projectdir)/include/3rdparty/Mono/include/"
local mono_lib_path = "$(projectdir)/include/3rdparty/Mono/lib/" .. mode .. "/"
local mono_dll_path = "$(projectdir)/include/3rdparty/Mono/bin/" .. mode .. "/"

-- 添加远程依赖包
add_requires("rttr", "cereal", "glfw", "glm", "glad", "spdlog", "fmt")
add_requires("imgui v1.91.8-docking", {configs = {glfw = true, opengl3 = true, wchar32 = true}})

target("rmEngineTest")
    set_kind("binary")
    add_files("*.cpp")
    add_headerfiles("*.hpp")
    add_packages("rttr", "cereal", "glfw", "glm", "glad", "spdlog", "fmt", "imgui", "imguizmo")
    add_deps("ImGuizmo")

    -- 包含engine的头文件
    add_includedirs("$(projectdir)/src/runtime")

    -- 包含mono的头文件和库文件，并链接mono的库
    add_includedirs(mono_include_path)
    add_linkdirs(mono_lib_path)
    add_links("mono-2.0-sgen")

    -- 构建完成后，复制mono的dll文件到输出目录
    after_build(function (target)
        -- 复制dll文件到输出目录
        os.cp(mono_dll_path .. "mono-2.0-sgen.dll", path.join(target:targetdir(), "mono-2.0-sgen.dll"))
        os.cp(mono_dll_path .. "MonoPosixHelper.dll", path.join(target:targetdir(), "MonoPosixHelper.dll"))
    end)