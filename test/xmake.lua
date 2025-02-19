add_rules("mode.debug", "mode.release")

-- 添加远程依赖包
add_requires("rttr", "cereal")

target("rmEngineTest")
    set_kind("binary")
    add_files("*.cpp")
    add_headerfiles("*.hpp")
    add_packages("rttr", "cereal")