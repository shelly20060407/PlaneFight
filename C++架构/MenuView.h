#ifndef MENUVIEW_H
#define MENUVIEW_H 

#include "viewbase.h"
#include "button.h"
#include "global.h"

// 菜单视图类，继承视图基类
class MenuView : public View {
public:
    MenuView();
    ~MenuView() override = default; // 析构函数

    void enter() override; // 进入菜单（初始化按钮等）
    void update() override; // 更新菜单逻辑
    void draw() override; // 绘制菜单（背景、按钮等）
    void handleInput(ExMessage& msg) override; // 处理菜单输入（点击按钮）
    void quit() override; // 退出菜单（释放资源）

private:
    TextButton startButton; // 开始游戏按钮
    TextButton teamButton; // 团队介绍按钮
    TextButton settingButton; // 设置按钮
    TextButton exitButton; // 退出游戏按钮
};

#endif // MENUVIEW_H