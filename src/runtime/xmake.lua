-- /rmEngine/src/runtime/xmake.lua

add_rules("mode.debug", "mode.release")

-- 设置c++标准为c++17
set_languages("c++17")

-- 添加远程依赖包
local public_packages = {
    "glfw",
    "glad",
    "glm",
    "spdlog",
    "stb",
    "assimp",
    "rttr",
    "cereal",
    "entt",
    "fmt"
}
for _, pkg in ipairs(public_packages) do
    add_requires(pkg, {public = true})
end

-- mono链接的相关变量
local mode = is_mode("debug") and "debug" or "release"
local mono_include_path = "$(projectdir)/include/3rdparty/Mono/include/"
local mono_lib_path = "$(projectdir)/include/3rdparty/Mono/lib/" .. mode .. "/"
local mono_dll_path = "$(projectdir)/include/3rdparty/Mono/bin/" .. mode .. "/"

target("rmEngine")
    set_default(true)
-- FIXME: 暂时先编译为可执行文件，后续会改为静态库给到Editor
    -- set_kind("binary")
    set_kind("static")

    add_includedirs("$(projectdir)/src/runtime", {public = true})

    add_headerfiles("**.hpp")

    add_files("**.cpp")
    
    add_packages(
        "glfw", 
        "glad", 
        "glm", 
        "spdlog", 
        "stb", 
        "assimp", 
        "entt", 
        "fmt", 
        "cereal")

    add_syslinks("comdlg32")
    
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

--
-- If you want to known more usage about xmake, please see https://xmake.io
--
-- ## FAQ
--
-- You can enter the project directory firstly before building project.
--
--   $ cd projectdir
--
-- 1. How to build project?
--
--   $ xmake
--
-- 2. How to configure project?
--
--   $ xmake f -p [macosx|linux|iphoneos ..] -a [x86_64|i386|arm64 ..] -m [debug|release]
--
-- 3. Where is the build output directory?
--
--   The default output directory is `./build` and you can configure the output directory.
--
--   $ xmake f -o outputdir
--   $ xmake
--
-- 4. How to run and debug target after building project?
--
--   $ xmake run [targetname]
--   $ xmake run -d [targetname]
--
-- 5. How to install target to the system directory or other output directory?
--
--   $ xmake install
--   $ xmake install -o installdir
--
-- 6. Add some frequently-used compilation flags in xmake.lua
--
-- @code
--    -- add debug and release modes
--    add_rules("mode.debug", "mode.release")
--
--    -- add macro definition
--    add_defines("NDEBUG", "_GNU_SOURCE=1")
--
--    -- set warning all as error
--    set_warnings("all", "error")
--
--    -- set language: c99, c++11
--    set_languages("c99", "c++11")
--
--    -- set optimization: none, faster, fastest, smallest
--    set_optimize("fastest")
--
--    -- add include search directories
--    add_includedirs("/usr/include", "/usr/local/include")
--
--    -- add link libraries and search directories
--    add_links("tbox")
--    add_linkdirs("/usr/local/lib", "/usr/lib")
--
--    -- add system link libraries
--    add_syslinks("z", "pthread")
--
--    -- add compilation and link flags
--    add_cxflags("-stdnolib", "-fno-strict-aliasing")
--    add_ldflags("-L/usr/local/lib", "-lpthread", {force = true})
--
-- @endcode
--

