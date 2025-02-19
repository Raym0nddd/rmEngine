-- /rmEngine/xmake.lua


-- 项目名
set_project("rmEngine")

set_version("0.1.0")

-- 添加子工程
includes("src")

-- 增加本地第三方库
includes("include")

-- 添加测试工程
includes("test")

-- 启动插件的自动更新
add_rules("plugin.compile_commands.autoupdate", {outputdir = ".vscode"})

add_rules("mode.debug", "mode.release")