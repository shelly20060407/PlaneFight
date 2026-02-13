#ifndef TEAMINTRODUCEVIEW_H
#define TEAMINTRODUCEVIEW_H

#include "viewbase.h"
#include "button.h"
#include "global.h"

class TeamIntroduceView : public View {
public:
    TeamIntroduceView(); // 构造函数声明
    ~TeamIntroduceView() override = default; // 析构函数

    void enter() override; // 进入界面
    void update() override; // 更新界面
    void draw() override; // 绘制界面
    void handleInput(ExMessage& msg) override; // 处理输入
    void quit() override; // 退出界面

private:
    TextButton backButton; // 返回菜单按钮
};

#endif // TEAMINTRODUCEVIEW_H