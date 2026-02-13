// SettingView.cpp
#include "SettingView.h"
#include "viewManager.h"
#include "global.h"
#include "utils.h"

// 构造函数初始化返回按钮
Setting::Setting() {
    backButton = TextButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT - 100, 200, 50, "返回菜单");
}

void Setting::enter() {
    // 初始化设置选项（如音量滑块、难度选择等）
    // 保持按钮在enter中可重新初始化，确保状态正确
    backButton = TextButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT - 100, 200, 50, "返回菜单");
}

void Setting::update() {
    POINT mousePos;
    GetCursorPos(&mousePos);
    ScreenToClient(GetHWnd(), &mousePos);
    // 更新按钮状态（ hover 效果等）
    backButton.isClicked(mousePos.x, mousePos.y);
}

void Setting::draw() {
    // 绘制设置界面背景
    putimage(0, 0, &setting_bk_image);

    // 绘制标题
    settextcolor(WHITE);
    settextstyle(40, 0, ("黑体"));
    TCHAR title[] = ("游戏设置");
    int titleWidth = textwidth(title);
    outtextxy(WINDOW_WIDTH / 2 - titleWidth / 2, 100, title);

    // 可以添加其他设置项的绘制代码
    // 例如音量设置文本：
    settextstyle(24, 0, ("黑体"));
    TCHAR volumeText[] = ("音量设置");
    outtextxy(WINDOW_WIDTH / 2 - textwidth(volumeText) / 2, 200, volumeText);

    // 绘制返回按钮
    backButton.draw();
}

void Setting::handleInput(ExMessage& msg) {
    if (msg.message == WM_LBUTTONDOWN) {
        // 检查返回按钮点击
        if (backButton.isClicked(msg.x, msg.y)) {
            viewManager.switchTo(ViewManager::ViewType::Menu);
        }
        // 可以添加其他设置项的输入处理
    }
}

void Setting::quit() {
    // 退出时释放设置界面相关资源（如果有动态分配的资源）
}