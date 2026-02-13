#pragma once
#include "viewbase.h"
#include "button.h"
#include "global.h"

// 游戏结束视图类，继承视图基类
class EndView : public View {
public:
    void enter() override; // 进入结束界面（初始化分数等）
    void update() override; // 更新视图逻辑
    void draw() override; // 绘制结束界面（分数、按钮等）
    void handleInput(ExMessage& msg) override; // 处理输入（返回菜单/重玩）
    void quit() override; // 退出视图（释放资源）

private:
    TextButton backButton; // 返回菜单按钮
    TextButton restartButton; // 重新开始按钮
};