
#include <Windows.h>
#include <iostream>
#include "global.h"
#include "utils.h"
using namespace std;

// 视图相关头文件
#include "viewbase.h"
#include "ViewManager.h"

int score = 0;
ExMessage msg;
ViewManager viewManager;

int main() {

    // 初始化图形界面
    initgraph(WINDOW_WIDTH, WINDOW_HEIGHT);
    setbkcolor(WHITE);
    cleardevice();

    // 加载所有资源
    loadAllResources();
    putimage(0, 0, &team_bk_image);

    // 设置中文字体
    settextstyle(20, 0, ("微软雅黑"));

    // 直接通过ViewManager切换到菜单视图
    viewManager.switchTo(ViewManager::ViewType::Menu);

    // 游戏主循环
    while (true) {
        BeginBatchDraw();
        DWORD start_time = GetTickCount();

        // 接受并处理消息
        while (peekmessage(&msg, -1, true)) {
            viewManager.handleInput(msg);
        }
        // 更新游戏状态
        viewManager.update();

        // 绘制游戏
        //cleardevice();    //清屏→空白→绘制”的短暂间隙 会卡，所以直接draw绘制覆盖
        viewManager.draw();
        FlushBatchDraw();

        // 控制帧率
        DWORD end_time = GetTickCount();
        DWORD delta_time = end_time - start_time;
        if (delta_time < 1000 / 60) {  // 60 FPS
            Sleep(1000 / 60 - delta_time);
        }
    }


    EndBatchDraw();
    closegraph();
    return 0;
}