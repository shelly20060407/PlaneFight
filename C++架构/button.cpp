#include "button.h"

// ==================== Button 类的实现 ====================

// 判断鼠标是否悬停在按钮上
bool Button::isHovered(int mouseX, int mouseY) {
    hovered = (mouseX >= x && mouseX <= x + w &&
        mouseY >= y && mouseY <= y + h);
    return hovered;
}

// 判断按钮是否被点击（基于鼠标坐标）
bool Button::isClicked(int mouseX, int mouseY) {
    // 首先检测是否悬停
    isHovered(mouseX, mouseY);

    // 如果悬停且鼠标左键按下，则认为是点击
    if (hovered) {
        // 这里可以添加获取鼠标状态的方法
        // 对于简单的实现，我们假设外部会调用resetState来重置pressed状态
        return true;
    }
    return false;
}

// 重置按钮状态
void Button::resetState() {
    hovered = false;
    pressed = false;
}

// ==================== ImageButton 类的实现 ====================

// 绘制图片按钮
void ImageButton::draw() {
    // 使用 EasyX 的 putimage 函数绘制图片
    // 参数说明：
    // x, y: 图片左上角坐标
    // &image: 要绘制的图片对象
    // SRCCOPY: 复制模式，直接绘制图片
    putimage(x, y, &image, SRCCOPY);

    // 根据悬停状态添加不同的边框效果
    if (pressed) {
        setlinecolor(RGB(100, 100, 255));  // 按下状态 - 深蓝色边框
        setlinestyle(PS_SOLID, 3);
        rectangle(x, y, x + w, y + h);
    }
    else if (hovered) {
        setlinecolor(RGB(150, 200, 255));  // 悬停状态 - 浅蓝色边框
        setlinestyle(PS_SOLID, 2);
        rectangle(x, y, x + w, y + h);
    }
}

// ==================== TextButton 类的实现 ====================

// 绘制文字按钮
void TextButton::draw() {
    // 根据按钮状态选择不同的颜色
    COLORREF bgColor, textColor, borderColor;
    int borderWidth;

    if (pressed) {
        // 按下状态
        bgColor = RGB(50, 50, 150);
        textColor = RGB(255, 255, 255);
        borderColor = RGB(30, 30, 100);
        borderWidth = 3;
    }
    else if (hovered) {
        // 悬停状态 - 高亮
        bgColor = RGB(80, 80, 200);
        textColor = RGB(255, 255, 255);
        borderColor = RGB(100, 100, 255);
        borderWidth = 2;
    }
    else {
        // 普通状态
        bgColor = RGB(60, 60, 160);
        textColor = RGB(255, 255, 255);
        borderColor = RGB(40, 40, 120);
        borderWidth = 1;
    }

    // 1. 绘制按钮背景（一个填充矩形）
    setfillcolor(bgColor);
    setlinecolor(borderColor);
    setlinestyle(PS_SOLID, borderWidth);
    fillrectangle(x, y, x + w, y + h);

    // 2. 绘制按钮边框
    rectangle(x, y, x + w, y + h);

    // 3. 居中绘制文字
    settextcolor(textColor);
    setbkmode(TRANSPARENT);
    settextstyle(24, 0, "微软雅黑"); // 可以调整字体样式

    // 计算文字居中位置
    int textWidth = textwidth(text.c_str());  // 获取文字宽度
    int textHeight = textheight(text.c_str()); // 获取文字高度
    int textX = x + (w - textWidth) / 2;      // 水平居中
    int textY = y + (h - textHeight) / 2;     // 垂直居中

    // 绘制文字
    outtextxy(textX, textY, text.c_str());
}