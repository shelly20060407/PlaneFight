#pragma once
#include "viewbase.h"
#include "Plane.h"
#include "Bullet.h"
#include "button.h"
#include "global.h"
#include "Entity.h"
#include <vector>
#include <chrono>

// 游戏场景视图类，继承视图基类
class GameView : public View {
public:
    GameView();                 // 构造函数，初始化游戏状态
    ~GameView()=default;        // 析构函数，释放资源

    void enter() override;                  // 进入游戏（初始化玩家、敌机等）
    void update() override;                 // 更新游戏逻辑（移动、碰撞等）
    void draw() override;                // 绘制游戏元素（玩家、敌机、子弹等）
    void handleInput(ExMessage& msg) override; // 处理游戏输入（键盘/鼠标）
    void quit() override; // 退出游戏（释放资源）

private:
    void spawnEnemy(); // 生成敌机（定时创建敌机）
    void checkCollisions(); // 检测碰撞（玩家-敌机、子弹-飞机等）
    void removeDeadObjects(); // 移除已销毁的对象（爆炸的飞机、出界的子弹）
    void nextRound();//切换回合
    void updateGameObjects(); // 更新所有游戏对象（调用各自的update）
    void skill(); // 玩家技能（特殊攻击等）


    int currentRound; // 当前回合数（从1开始）
    int roundEnemyCount; // 本回合已生成的敌人数量
    int roundMaxEnemies; // 本回合最大敌人数量（随回合递增）
    int roundClearCondition; // 回合结束条件（经过10s或消灭完当前回合所有敌机）
    bool gameOver; // 游戏结束标志
    bool isPause; // 暂停标志

    // 使用 chrono 替代 GetTickCount
    std::chrono::steady_clock::time_point lastEnemySpawnTime;
    int enemySpawnInterval;
    std::chrono::steady_clock::time_point lastSkillTime;
    int skillCoolTime;

    TextButton backButton; // 返回菜单按钮
    TextButton restartButton; // 重新开始按钮

    PlayerPlane player; // 玩家飞机
    std::vector<EnemyPlane*> enemies; // 敌机列表
};