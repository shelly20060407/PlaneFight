#ifndef VIEW_H
#define VIEW_H

#include <easyx.h>
#include <iostream>

// 视图基类，定义视图通用接口
class View {
public:
    virtual ~View() = default; // 虚析构函数

    virtual void enter() = 0; // 进入视图（初始化资源）
    virtual void update() = 0; // 更新视图逻辑
    virtual void draw() = 0; // 绘制视图
    virtual void handleInput(ExMessage& msg) = 0; // 处理输入
    virtual void quit() = 0; // 退出视图（释放资源）
};

#endif // VIEW_H