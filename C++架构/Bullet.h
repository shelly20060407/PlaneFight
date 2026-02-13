/*
 * 文件名: Entity.h
 * 负责人: 馅儿饼
 * 创建时间: 2025-12-14
 * 描述: 所有游戏实体的基类定义，提供位置、尺寸等基础属性,并实现碰撞检测
 * 依赖: 无
 * 被依赖: Plane.h, Bullet.h
 */

#ifndef BULLET_H
#define BULLET_H

#include "Entity.h"
#include "global.h"

 // 子弹属性结构体
struct BulletProps {
    int speed;           // 移动速度
    int damage;          // 伤害值
    IMAGE* image;        // 对应图像
    Direction defaultDir; // 默认方向
};

// 初始化Bullet类的静态属性映射表
const std::unordered_map<BulletType, BulletProps> bulletPropsMap = {
    {BulletType::PLAYER_BULLET1, {15, 20, &Player_bullet1_image, Direction::UP}},
    {BulletType::PLAYER_BULLET2, {20, 15, &Player_bullet2_image, Direction::UP}},
    {BulletType::NORMAL_ENEMY_BULLET, {8, 10, &NormalEnemy_bullet_image, Direction::DOWN}},
    {BulletType::FAST_ENEMY_BULLET, {12, 8, &FastEnemy_bullet_image, Direction::DOWN}},
    {BulletType::BOSS_BULLET, {10, 30, &BossEnemy_bullet_image, Direction::DOWN}}
};


// 子弹类，继承实体类
class Bullet : public Entity {
public:
    Bullet();                               // 构造函数，初始化速度、伤害和方向
    ~Bullet() override;                     // 析构函数

    void update() override;                 // 更新子弹状态
    void draw() override;                   // 绘制子弹
    void move();                            // 移动子弹（根据速度和方向）
    bool isValid() const;                   // 判断是否有效（未超出窗口）

    Direction getDirection() const;         // 获取移动方向
    int getSpeed() const;                   // 获取移动速度
    BulletType getType() const;             // 获取子弹类型
    int getDamage() const;                  // 获取伤害值

    void setDirection(Direction dir);       // 设置移动方向
    void setSpeed(int s);                   // 设置移动速度
    void setType(BulletType type);          // 设置子弹类型
    void setDamage(int d);                  // 设置伤害值

private:
    int speed;              // 移动速度
    int damage;             // 伤害值
    Direction direction;    // 移动方向（UP/DOWN等）
    bool m_isValid;         // 有效性标记（用于标记超出窗口的子弹）
    BulletType m_type;      // 子弹类型

};

#endif // BULLET_H