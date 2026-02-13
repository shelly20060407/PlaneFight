#include "TeamIntroduceView.h"
#include "viewManager.h"
#include "global.h"
#include "utils.h"
#include <windows.h>

// 构造函数：初始化返回按钮
TeamIntroduceView::TeamIntroduceView() {
    backButton = TextButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT - 100, 200, 50, "返回菜单");
}

// 进入界面：初始化逻辑
void TeamIntroduceView::enter() {
    // 可选：加载团队介绍背景图
}

// 更新界面：检测按钮状态
void TeamIntroduceView::update() {
    POINT mousePos;
    GetCursorPos(&mousePos);
    ScreenToClient(GetHWnd(), &mousePos);
    backButton.isClicked(mousePos.x, mousePos.y); // 更新按钮hover/点击状态
}

// 绘制界面：绘制团队信息和按钮
void TeamIntroduceView::draw() {
    // 绘制背景（纯色填充，避免依赖未加载的图片）
    setfillcolor(RGB(30, 30, 60));
    solidrectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    // 绘制标题
    settextcolor(WHITE);
    settextstyle(40, 0, ("黑体"));
    TCHAR title[] = ("团队介绍");
    int titleWidth = textwidth(title);
    outtextxy(WINDOW_WIDTH / 2 - titleWidth / 2, 80, title);

    // 绘制团队信息
    settextstyle(24, 0, _T("宋体"));
    TCHAR teamInfo[][60] = {
        ("团队名称：不知道叫什么小组"),
        ("团队成员：XXX、XXX、XXX"),
        ("项目名称：飞机大战"),
        ("开发工具：Visual Studio + EasyX"),
        ("开发时间：2025年"),
        ("游戏说明：WASD/方向键移动，空格键发射子弹")
    };

    int yPos = 200;
    for (int i = 0; i < 6; i++) {
        int infoWidth = textwidth(teamInfo[i]);
        outtextxy(WINDOW_WIDTH / 2 - infoWidth / 2, yPos, teamInfo[i]);
        yPos += 60; // 每行间距60像素
    }

    // 绘制返回按钮
    backButton.draw();
}

// 处理输入：点击返回按钮或者按下ESC按键切换到菜单
void TeamIntroduceView::handleInput(ExMessage& msg) {
    if (msg.message == WM_LBUTTONDOWN) {
        if (backButton.isClicked(msg.x, msg.y)) {
            viewManager.switchTo(ViewManager::ViewType::Menu);
        }
    }
    else if (msg.message == WM_KEYDOWN) {
        if (msg.wParam == VK_ESCAPE) {
            viewManager.switchTo(ViewManager::ViewType::Menu);
        }
    }
}

// 退出界面：释放资源（若有）
void TeamIntroduceView::quit() {
    // 无动态分配资源，留空即可
}