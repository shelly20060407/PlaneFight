#ifndef BUTTON_H
#define BUTTON_H

#include <easyx.h>
#include <string>

// 按钮基类
class Button {
public:
    Button() : hovered(false), pressed(false) {} // 构造函数
    Button(int x, int y, int w, int h) : x(x), y(y), w(w), h(h), hovered(false), pressed(false) {} // 构造函数（指定位置和大小）

    virtual void draw() = 0; // 绘制按钮（纯虚函数）
    bool isClicked(int mouseX, int mouseY); // 判断按钮是否被点击（基于鼠标坐标）
    bool isHovered(int mouseX, int mouseY); // 判断鼠标是否悬停在按钮上
    void resetState(); // 重置按钮状态

    int x; // 左上角X坐标
    int y; // 左上角Y坐标
    int w; // 宽度
    int h; // 高度
    bool hovered; // 鼠标悬停状态
    bool pressed; // 按钮按下状态
};

// 图片按钮类，继承按钮基类
class ImageButton : public Button {
public:
    ImageButton() : Button() {} // 构造函数
    ImageButton(int x, int y, int w, int h, const char* imagePath)
        : Button(x, y, w, h) { // 构造函数（指定图片路径）
        loadimage(&image, imagePath, w, h);
    }

    void draw() override; // 绘制图片按钮（重写）

private:
    IMAGE image; // 按钮图片
};

// 文字按钮类，继承按钮基类
class TextButton : public Button {
public:
    TextButton() : Button() {} // 构造函数
    TextButton(int x, int y, int w, int h, const std::string& text)
        : Button(x, y, w, h), text(text) {
    } // 构造函数（指定文字）

    void draw() override; // 绘制文字按钮（重写）

private:
    std::string text; // 按钮文字
};

#endif // BUTTON_H