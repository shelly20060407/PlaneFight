/*
 * 文件名: Entity.h
 * 负责人: 馅儿饼
 * 创建时间: 2025-12-14
 * 描述: 全局常量如窗口尺寸，资源图片，方向类型，敌机类型，子弹类型
 * 依赖: 无
 * 被依赖: All
 */

#ifndef GLOBAL_H
#define GLOBAL_H

#include <easyx.h>
#include <unordered_map>

// 前向声明
class PlayerPlane;
class EnemyPlane;
class Bullet;

// 窗口尺寸常量
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 1000

//消息变量
extern ExMessage msg;
extern int score;
// 全局资源图片声明（外部定义）
extern IMAGE menu_bk_image;       // 菜单背景
extern IMAGE team_bk_image;       // 团队介绍背景
extern IMAGE setting_bk_image;    // 设置界面背景
extern IMAGE end_bk_image;        // 结束界面背景
extern IMAGE Game_bk_image;       // 游戏场景背景
extern IMAGE pause_bk_image;      // 暂停界面背景

extern IMAGE PlayerPlane_image;   // 玩家飞机图片
extern IMAGE NormalEnemyPlane_image;    // 普通敌机图片
extern IMAGE FastEnemyPlane_image;   // 快速敌机图片
extern IMAGE BossEnemyPlane_image;   // BOSS敌机图片

extern IMAGE Player_bullet1_image; // 玩家子弹1图片
extern IMAGE Player_bullet2_image; // 玩家子弹2图片
extern IMAGE NormalEnemy_bullet_image;  // 普通敌机子弹图片
extern IMAGE FastEnemy_bullet_image;  // 快速敌机子弹图片
extern IMAGE BossEnemy_bullet_image;  // Boss敌机子弹图片

// 方向枚举
enum class Direction {
    UP = 1,    // 上
    DOWN = 2,  // 下
    LEFT = 3,  // 左
    RIGHT = 4  // 右
};

enum class BulletType {
    PLAYER_BULLET1,    // 玩家子弹1
    PLAYER_BULLET2,    // 玩家子弹2
    NORMAL_ENEMY_BULLET, // 普通敌机子弹
    FAST_ENEMY_BULLET,   // 快速敌机子弹
    BOSS_BULLET         // BOSS子弹
};

// 敌机类型枚举
enum class EnemyType {
    NORMAL,  // 普通敌机
    FAST,    // 快速敌机
    BOSS     // BOSS敌机
};

#endif // GLOBAL_H