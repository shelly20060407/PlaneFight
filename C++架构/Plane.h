#ifndef PLANE_H
#define PLANE_H

#include <string>
#include <unordered_map>
#include <chrono>
#include "Entity.h"
#include "global.h"

// 飞机基类，继承实体类
class Plane : public Entity {
public:
    Plane();                            // 构造函数，初始化生命值、速度等
    ~Plane() override;                  // 析构函数

    virtual Bullet* shoot() = 0;        // 发射子弹（纯虚函数，返回子弹指针）
    virtual bool isDead(int damage);    // 承受伤害，返回是否被摧毁

    int getHealth() const;              // 获取当前生命值
    int getMaxHealth() const;           // 获取最大生命值
    int getSpeed() const;               // 获取移动速度
    float getShootCooldown() const;     // 获取射击冷却时间
    std::vector<Bullet*>& getBullets() { return bullets; }
    const std::vector<Bullet*>& getBullets() const { return bullets; }
    void setHealth(int health);                     // 设置当前生命值
    void setMaxHealth(int maxHealth);               // 设置最大生命值
    void setSpeed(int speed);                       // 设置移动速度
    virtual void setShootCooldown(float cooldown);  // 设置射击冷却时间

    // 获取碰撞矩形相关方法（虚函数，子类可重写）
    virtual int getCollisionX() const { return getX() + m_collisionOffsetX; }
    virtual int getCollisionY() const { return getY() + m_collisionOffsetY; }
    virtual int getCollisionWidth() const { return getWidth() - 2 * m_collisionOffsetX; }
    virtual int getCollisionHeight() const { return getHeight() - 2 * m_collisionOffsetY; }

    // 设置碰撞偏移
    virtual void setCollisionOffset(int offsetX, int offsetY) {
        m_collisionOffsetX = offsetX;
        m_collisionOffsetY = offsetY;
    }

protected:
    int m_health;                   // 当前生命值
    int m_maxHealth;                // 最大生命值
    int m_speed;                    // 移动速度
    float m_shootCooldown;          // 射击冷却时间
    float m_currentCooldown;        // 当前剩余冷却时间
    std::string bulletType;         // 子弹类型标识
    std::vector<Bullet*> bullets;   // 持有子弹

    int m_collisionOffsetX = 0;   // 碰撞矩形X偏移（用于去除透明边界）
    int m_collisionOffsetY = 0;   // 碰撞矩形Y偏移（用于去除透明边界）
};

// 玩家飞机类，继承飞机基类
class PlayerPlane : public Plane {
public:
    PlayerPlane();                  // 构造函数，初始化玩家属性
    ~PlayerPlane() override;        // 析构函数

    void update() override;                         // 更新玩家状态(飞机和子弹）
    void draw() override;                           // 绘制玩家飞机
    void move();                           // 移动玩家飞机（响应键盘）
    Bullet* shoot() override;                       // 玩家发射子弹
    void switchBullet();                            // 切换子弹类型（R键触发）

    bool isDead(int damage) override;               // 玩家承受伤害
    int get() const;                           // 获取当前分数
    void add(int points);                      // 增加分数

private:
    int m_;                        // 玩家分数
    BulletType m_currentBulletType;     // 当前使用的子弹类型
    float m_shootTimer;                 // 自动发射计时器（0.2s一次）
    std::chrono::steady_clock::time_point lastSwitchTime;           // 记录上次切换子弹的时间（毫秒）
    const int SWITCH_COOLDOWN = 500;    // 切换冷却时间（0.5秒）
};

// 敌人飞机类，继承飞机基类
class EnemyPlane : public Plane {
public:
    EnemyPlane();                       // 构造函数，初始化敌人属性
    ~EnemyPlane() override;             // 析构函数

    void update() override;                          // 更新敌人状态(飞机和子弹）
    void draw() override;                            // 绘制敌人飞机
    void move() ;                            // 移动敌人飞机（AI逻辑）
    Bullet* shoot() override;                        // 敌人发射子弹

    bool isDead(int damage) override;                // 敌人承受伤害
    EnemyType getEnemyType() const;                  // 获取敌人类型
    int getValue() const;                       // 获取击毁得分
    int getMoveDirection() const;                    // 获取移动方向
    void setEnemyType(EnemyType type);               // 设置敌人类型（初始化属性）
    void setValue(int Value);              // 设置击毁得分
    void setMoveDirection(int direction);            // 设置移动方向
    int getCollisionDamage() const;                 // 获取碰撞伤害值

    void drawDebugCollision();

private:
    // 敌人属性结构（不同类型敌人的基础属性）
    struct EnemyProps {
        int maxHealth;              // 最大生命值
        int speed;                  // 移动速度
        int Value;             // 击毁得分
        BulletType bulletType;      // 该敌机发射的子弹类型
        float shootCooldown;        // 射击冷却时间（秒）
    };
    static const std::unordered_map<EnemyType, EnemyProps> propsMap; // 类型-属性映射表

    int m_moveDirection; // 移动方向
    EnemyType m_enemyType; // 敌人类型（NORMAL/FAST/BOSS）
    int m_Value; // 击毁该敌人的得分

};

#endif // PLANE_H