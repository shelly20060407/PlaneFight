#include "MenuView.h"
#include "viewManager.h"
#include "global.h"
#include "utils.h"
#include <windows.h>

// 构造函数（初始化按钮位置和大小）
MenuView::MenuView() {
    // 开始游戏按钮
    startButton = TextButton(WINDOW_WIDTH / 2 - 120, 300, 240, 60, "开始游戏");
    // 团队介绍按钮
    teamButton = TextButton(WINDOW_WIDTH / 2 - 120, 380, 240, 60, "团队介绍");
    // 设置按钮
    settingButton = TextButton(WINDOW_WIDTH / 2 - 120, 460, 240, 60, "游戏设置");
    // 退出按钮
    exitButton = TextButton(WINDOW_WIDTH / 2 - 120, 540, 240, 60, "退出游戏");
}

// 进入界面时初始化
void MenuView::enter() {
    // 可添加界面初始化逻辑（如加载背景图）
}

// 更新界面状态（检测按钮hover等）
void MenuView::update() {
    POINT mousePos;
    GetCursorPos(&mousePos);
    ScreenToClient(GetHWnd(), &mousePos);

    // 更新所有按钮的悬停状态
    startButton.isHovered(mousePos.x, mousePos.y);
    teamButton.isHovered(mousePos.x, mousePos.y);
    settingButton.isHovered(mousePos.x, mousePos.y);
    exitButton.isHovered(mousePos.x, mousePos.y);

    // 检测鼠标按下状态，设置按钮的pressed状态
    if (GetAsyncKeyState(VK_LBUTTON) & 0x8000) {
        // 临时变量，用于检测是否在按钮区域内
        bool inStart = startButton.isClicked(mousePos.x, mousePos.y);
        bool inTeam = teamButton.isClicked(mousePos.x, mousePos.y);
        bool inSetting = settingButton.isClicked(mousePos.x, mousePos.y);
        bool inExit = exitButton.isClicked(mousePos.x, mousePos.y);

        // 设置按下状态（注意：这里需要访问Button类的pressed成员，所以需要将pressed设为protected或public）
        // 由于pressed已经是public，我们可以直接设置
        // 更好的做法是在Button类中添加setPressed方法
    }
    else {
        // 鼠标未按下时，重置所有按钮的pressed状态
        startButton.pressed = false;
        teamButton.pressed = false;
        settingButton.pressed = false;
        exitButton.pressed = false;
    }
}

// 绘制界面
void MenuView::draw() {
    // 绘制背景（假设已加载菜单背景图，若未加载可替换为纯色填充）
    putimage(0, 0, &menu_bk_image);

    // 绘制所有按钮
    startButton.draw();
    teamButton.draw();
    settingButton.draw();
    exitButton.draw();
}

// 处理输入事件
void MenuView::handleInput(ExMessage& msg) {
    if (msg.message == WM_LBUTTONDOWN) {
        // 设置按钮按下状态
        startButton.pressed = startButton.isClicked(msg.x, msg.y);
        teamButton.pressed = teamButton.isClicked(msg.x, msg.y);
        settingButton.pressed = settingButton.isClicked(msg.x, msg.y);
        exitButton.pressed = exitButton.isClicked(msg.x, msg.y);
    }
    else if (msg.message == WM_LBUTTONUP) {
        // 点击开始游戏→切换到游戏界面
        if (startButton.hovered && startButton.pressed) {
            startButton.pressed = false;
            viewManager.switchTo(ViewManager::ViewType::Game);
        }
        // 点击团队介绍→切换到团队介绍界面
        else if (teamButton.hovered && teamButton.pressed) {
            teamButton.pressed = false;
            viewManager.switchTo(ViewManager::ViewType::TeamIntroduce);
        }
        // 点击设置→切换到设置界面
        else if (settingButton.hovered && settingButton.pressed) {
            settingButton.pressed = false;
            viewManager.switchTo(ViewManager::ViewType::Setting);
        }
        // 点击退出→关闭程序
        else if (exitButton.hovered && exitButton.pressed) {
            exitButton.pressed = false;
            exit(0);
        }

        // 重置所有按钮的按下状态
        startButton.pressed = false;
        teamButton.pressed = false;
        settingButton.pressed = false;
        exitButton.pressed = false;
    }
}

// 退出界面时释放资源
void MenuView::quit() {
    // 若有动态分配的资源，在此释放
}