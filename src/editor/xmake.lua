add_requires("imgui v1.91.8-docking", {configs = {glfw = true, opengl3 = true, wchar32 = true}})
add_requires("imguizmo")

-- 设置语言标准
set_languages("c++17")

target("rmEngineEditor")
    set_kind("binary")

    -- 添加项目目录到include路径
    add_includedirs("$(projectdir)/src/runtime", {public = true})
    add_headerfiles("**.hpp")

    add_files("**.cpp")

    -- 设置依赖
    add_deps("rmEngine")

    add_packages("imgui", { public = true })
    add_packages("imguizmo", { public = true })
    add_packages("spdlog")
    add_packages("fmt")
    add_packages("glad")
    add_packages("glm")
    add_packages("cereal")
    add_packages("entt")
    add_packages("spdlog")

    -- Debug宏定义添加
    -- if is_mode("debug") then
    --     add_defines("_DEBUG")
    -- else
    --     add_defines("NDEBUG")
    -- end

    -- add_deps("rmEngine")