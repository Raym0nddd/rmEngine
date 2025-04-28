/*
一些Editor的注意清单放在这里
    1. Editor的UI和Input系统都会基于 ImGui 进行实现
    2. Input会需要转发到Imgui，因此注意在不同Mode下，WindowSystem要处理Input，并转发到Engine的Input系统，以及Imgui的Input系统
    3. Editor的UI会使用ImGui的DockSpace来实现多窗口的布局
    4. 未来可能会有多原生窗口（multi-viewport），需要在WindowSystem的配合下实现逻辑
*/

#include "editor.hpp"

#include <memory>

const unsigned int SCREEN_WIDTH = 1920;
const unsigned int SCREEN_HEIGHT = 1080;

int main()
{
    using namespace RMEngine;

    // 创建引擎实例
    auto engine = std::make_shared<Engine>();
    engine->init(SCREEN_WIDTH, SCREEN_HEIGHT);
    // 创建编辑器实例
    Editor editor;
    editor.init(engine);
    editor.run();
    editor.shutdown();

    return 0;
}