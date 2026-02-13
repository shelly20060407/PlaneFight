/*
 * 文件名: Entity.cpp
 * 负责人: 馅儿饼
 * 创建时间: 2025-12-14
 * 描述: 实现"Entity..h"
 */

#include "Entity.h"

// 初始化属性
Entity::Entity() : m_x(0), m_y(0), m_width(0), m_height(0) {}

// 析构函数空实现
Entity::~Entity() {}

//getter坐标及大小
int Entity::getX() const { return m_x; } // 返回X坐标
int Entity::getY() const { return m_y; } // 返回Y坐标
int Entity::getWidth() const { return m_width; } // 返回宽度
int Entity::getHeight() const { return m_height; } // 返回高度

//setter坐标及大小
void Entity::setPosition(int x, int y) { m_x = x; m_y = y; } // 设置X、Y坐标
void Entity::setSize(int width, int height) { m_width = width; m_height = height; } // 设置宽、高
