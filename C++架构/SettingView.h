// SettingView.h
#ifndef SETTING_H
#define SETTING_H

#include "viewbase.h"
#include "button.h"

// 设置界面类，继承自视图基类
class Setting : public View {
public:
    Setting(); // 新增构造函数
    void enter() override; // 进入设置界面（初始化选项）
    void update() override; // 更新界面逻辑
    void draw() override; // 绘制设置选项
    void handleInput(ExMessage& msg) override; // 处理输入（修改设置/返回）
    void quit() override; // 退出设置界面，释放资源

private:
    TextButton backButton; // 返回菜单按钮
    // 可以添加音量、难度等设置选项
};

#endif