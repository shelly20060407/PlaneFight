/*
 * 文件名: Entity.h
 * 负责人: 馅儿饼
 * 创建时间: 2025-12-14
 * 描述: 所有游戏实体的基类定义，提供位置、尺寸等基础属性,并实现碰撞检测
 * 依赖: 无
 * 被依赖: Plane.h, Bullet.h
 */

#ifndef ENTITY_H
#define ENTITY_H

// 游戏实体基类，提供位置、尺寸等基础属性和接口
class Entity {
public:
    Entity(); // 构造函数，初始化位置和尺寸
    virtual ~Entity(); // 虚析构函数，确保子类资源正确释放

    virtual void update() = 0; // 更新实体状态（纯虚函数）
    virtual void draw() = 0; // 绘制实体（纯虚函数）

    int getX() const; // 获取X坐标
    int getY() const; // 获取Y坐标
    int getWidth() const; // 获取宽度
    int getHeight() const; // 获取高度

    void setPosition(int x, int y); // 设置位置（x,y为左上角坐标）
    void setSize(int width, int height); // 设置尺寸

protected:
    int m_x; // 左上角X坐标
    int m_y; // 左上角Y坐标
    int m_width; // 宽度
    int m_height; // 高度
};

#endif // ENTITY_H