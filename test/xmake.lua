add_rules("mode.debug", "mode.release")

-- 指定为c++17
set_languages("c++17")

-- 添加远程依赖包
add_requires("rttr", "cereal", "glfw", "glm", "glad", "spdlog", "fmt")

target("rmEngineTest")
    set_kind("binary")
    add_files("*.cpp")
    add_headerfiles("*.hpp")
    add_packages("rttr", "cereal", "glfw", "glm", "glad", "spdlog", "fmt")
    
    -- 包含engine的头文件
    add_includedirs("$(projectdir)/src/runtime")