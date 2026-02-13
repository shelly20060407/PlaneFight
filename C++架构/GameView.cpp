//GameView
/*
 * public部分负责人：shelly
 */
//GameView
#include<iostream>
#include <random>
#include <cstdlib>
#include <ctime>
#include"GameView.h"
#include"viewManager.h"

GameView::GameView()
    : currentRound(1)          // 初始回合1
    , roundEnemyCount(0)       // 本回合已生成敌机数0
    , roundMaxEnemies(5)       // 初始最大敌机数5
    , roundClearCondition(5)   // 回合结束条件：消灭5架敌机
    , gameOver(false)          // 游戏未结束
    , isPause(false)           // 未暂停
    , lastEnemySpawnTime(std::chrono::steady_clock::now())    // 初始生成时间0
    , enemySpawnInterval(1000) // 敌机生成间隔1秒（1000毫秒）
    , lastSkillTime(std::chrono::steady_clock::now())         // 技能冷却初始0
    , skillCoolTime(5000)      // 技能冷却5秒（5000毫秒）
    // 初始化按钮（位置居中，默认隐藏，ESC后显示）
    , backButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 - 60, 200, 50, "返回主菜单")
    , restartButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 + 20, 200, 50, "重新开始")
{
    // 使用更好的随机数种子
    std::random_device rd;
    std::mt19937::result_type seed = rd() ^ (
        static_cast<std::mt19937::result_type>(
            std::chrono::duration_cast<std::chrono::seconds>(
                std::chrono::system_clock::now().time_since_epoch()
            ).count() +
            reinterpret_cast<std::uintptr_t>(this)
            )
        );
    srand(static_cast<unsigned int>(seed));
}

// 进入游戏（初始化玩家、敌机等）
void GameView::enter() {
    //重置游戏数据，防止上一局残留
    score= 0;
    gameOver = false;
    isPause = false;
    currentRound = 1;  // 重置回合
    roundEnemyCount = 0;
    roundMaxEnemies = 7;  // 重置回合配置
    roundClearCondition = 5;

    //清理旧对象(飞机和子弹)
    for (auto* enemy : enemies) {
        delete enemy;
    }
    enemies.clear();

    // 重置时间戳
    lastEnemySpawnTime = std::chrono::steady_clock::now();
    lastSkillTime = std::chrono::steady_clock::now();
}



// 更新游戏逻辑（移动、碰撞等）
void GameView::update() {
   // 1. 玩家移动逻辑 直接调用已有函数
    player.move();

    // 创建子弹并添加到容器
    player.shoot();

    // 调用碰撞检测
    checkCollisions();

    //函数调用补充功能完整性
    // 新增：更新玩家和敌机的状态（比如敌机移动）
    updateGameObjects();

    // 刷敌机
    spawnEnemy();

    // 新增：清理死敌机/出界敌机
    removeDeadObjects();

    //玩家死亡游戏结束
    if(player.getHealth() <= 0)
    {
        viewManager.switchTo(ViewManager::ViewType:: End);
    }
}

// 绘制游戏元素（玩家、敌机、子弹等）
void GameView::draw() {
    cleardevice();
    // 贴游戏的背景图片
    putimage(0, 0, &Game_bk_image);

    // 绘制所有敌机以及敌机血条
    for (EnemyPlane* enemy : enemies) {
        enemy->draw();
        //敌机血条位置相关参数
        int enemyX = enemy->getX();
        int enemyY = enemy->getY();
        int barWidth = 50;
        int barHeight = 10;
        int barX = enemyX + enemy->getWidth() / 2 - barWidth / 2;
        int barY = enemyY - barHeight;
        int currentHp = enemy->getHealth();
        int maxHp = enemy->getMaxHealth();
        float ratio = (float)currentHp / maxHp;
        //绘制敌机血条边框
        setlinecolor(BLACK);
        setfillcolor(RGB(50, 50, 50));
        fillrectangle(barX, barY, barX + barWidth, barY + barHeight);
        //填充敌机血条
        setfillcolor(RED);
        fillrectangle(barX + 2, barY + 2, barX + barWidth * ratio - 2, barY + barHeight - 2);
        
           
    }


    // 绘制玩家飞机
    player.draw();

    // 绘制玩家血条
    int barX = 20;   // 血条 X 坐标
    int barY = 20;   // 血条 Y 坐标
    int barW = 200;  // 血条总宽度
    int barH = 20;   // 血条高度

    // 获取玩家当前血量
    int currentHp = player.getHealth();
    int maxHp = player.getMaxHealth();
    float ratio = (float)currentHp / maxHp;

    // 绘制血条背景 (黑色边框)
    setlinecolor(BLACK);
    setfillcolor(RGB(50, 50, 50));
    fillrectangle(barX, barY, barX + barW, barY + barH);

    // 绘制血量 (红色 -> 绿色)
    setfillcolor(currentHp < maxHp * 0.3f ? RED : GREEN);
    fillrectangle(barX + 2, barY + 2, barX + barW * ratio - 2, barY + barH - 2);

    // 绘制文字 "HP: 当前/最大"
    std::string hpText = "HP: " + std::to_string(currentHp) + " / " + std::to_string(maxHp);
    settextcolor(WHITE);
    outtextxy(barX + (barW - textwidth(hpText.c_str())) / 2,
        barY + (barH - textheight(hpText.c_str())) / 2,
        hpText.c_str());

    // 绘制分数和回合信息
    settextcolor(WHITE);
    outtextxy(10, 70, ("分数: " + std::to_string(score)).c_str());
    outtextxy(10, 140, ("当前回合: " + std::to_string(currentRound)).c_str());

    // 新增：绘制回合进度
    std::string roundProgress = "进度: " + std::to_string(enemies.size()) +
        " / " + std::to_string(roundMaxEnemies);
    outtextxy(10, 105, roundProgress.c_str());

    // --- 新增：如果游戏暂停，绘制暂停界面 ---
    if (isPause) {
        // 1. 绘制半透明黑色覆盖层（使游戏背景变暗）
        // 注意：EasyX 的 setfillcolor 不支持直接设置透明度。
        // 这里使用一个简单的模拟半透明的方法：绘制一个黑色矩形，然后设置一个较高的透明度（通过多次绘制细线）
        setfillcolor(RGB(0, 0, 0));
        setlinecolor(RGB(0, 0, 0));
        for (int i = 0; i < 128; ++i) { // 通过多次绘制一个很细的矩形来模拟半透明
            solidrectangle(0, i * 8, WINDOW_WIDTH, i * 8 + 1);
        }

        // 2. 绘制"游戏暂停"文字
        settextcolor(WHITE);
        settextstyle(48, 0, _T("微软雅黑"));
        const TCHAR* pauseText = _T("游戏暂停");
        int textWidth = textwidth(pauseText);
        outtextxy((WINDOW_WIDTH - textWidth) / 2, 150, pauseText);

        // 3. 绘制按钮（调用按钮自己的 draw 方法）
        backButton.draw();
        restartButton.draw();

        // 恢复默认的UI文字样式，以免影响其他地方的绘制
        settextstyle(20, 0, _T("微软雅黑"));
    }
}




// 处理游戏输入（键盘/鼠标）
//添加了按下ESC后出现按键的检测，可以进行处理
void GameView::handleInput(ExMessage& msg) {
    // 只处理 ESC 退出这种特殊逻辑
    if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE) {
        isPause = 1;
        int btnWidth = 200;
        int btnHeight = 50;
        int centerX = (800 - btnWidth) / 2;

        // 初始化按钮 (x, y, width, height, text)
        backButton = TextButton(centerX, 250, btnWidth, btnHeight, "返回主菜单");
        restartButton = TextButton(centerX, 320, btnWidth, btnHeight, "重新开始");
    }
    
    if (msg.message == WM_LBUTTONDOWN) {
        if (backButton.isClicked(msg.x, msg.y)) {
        viewManager.switchTo(ViewManager::ViewType::Menu); // 切回主菜单（需要viewManager支持）
        }
        if (restartButton.isClicked(msg.x, msg.y)) {
            this->enter(); // 重新开局
        }
    }
}


// 退出游戏（释放资源）
void GameView::quit() {
    //打印日志（用于调试）
    std::cout << "正在退出游戏，释放资源..." << std::endl;

    // 释放动态分配的图片资源 (IMAGE 对象)
    // 如果你有背景图、飞机图、子弹图等全局/成员图片变量，在这里清除
    cleardevice(); // 清除屏幕内容

    // 4. 清理敌人
    for (auto* pEnemy : enemies) {
        delete pEnemy;
    }
    enemies.clear();

    // 其他动态对象（如特效、UI元素），在这里清理

 // 执行最终的窗口关闭
    closegraph();

    // 打印完成日志
    std::cout << "资源释放完毕，程序退出。" << std::endl;
}







/*
  private部分负责人：泡沫
*/

// 私有函数实现
// 生成敌机（定时创建敌机）
void GameView::spawnEnemy() {
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>
        (currentTime - lastEnemySpawnTime).count();
    if (elapsed >= enemySpawnInterval) {
        if (roundEnemyCount < roundMaxEnemies) {
            EnemyPlane* enemy = new EnemyPlane();

            // 根据回合调整敌机类型概率
            int typeRand = rand() % 100;
            EnemyType type;

            // 随着回合增加，高级敌机概率增加
            if (typeRand < 70 - currentRound * 5) {  // 第一轮 65%，第二轮 60%...
                type = EnemyType::NORMAL;
            }
            else if (typeRand < 95 - currentRound * 3) {
                type = EnemyType::FAST;
            }
            else {
                type = EnemyType::BOSS;
            }

            // 设置敌机类型（这会初始化敌机的属性）
            enemy->setEnemyType(type);

            // 设置位置（从屏幕上方随机位置出现）
            int x = rand() % (WINDOW_WIDTH - enemy->getWidth());
            int y = -enemy->getHeight();
            enemy->setPosition(x, y);

            // 添加到敌机列表
            enemies.push_back(enemy);
            ++roundEnemyCount;
            lastEnemySpawnTime = currentTime;

            // 调试输出
            // std::cout << "生成敌机: 类型=" << static_cast<int>(type) 
            //           << ", 位置=(" << x << "," << y 
            //           << "), 方向=" << direction << std::endl;
        }
    }
}

// 检测碰撞（玩家-敌机、子弹-飞机等）
void GameView::checkCollisions() {
    // 辅助函数：矩形碰撞检测
    auto isColliding = [](Entity* a, Entity* b) -> bool {
        if (!a || !b) return false;

        // 获取实体a的碰撞矩形
        int aX = a->getX(), aY = a->getY(), aW = a->getWidth(), aH = a->getHeight();

        // 获取实体b的碰撞矩形
        int bX = b->getX(), bY = b->getY(), bW = b->getWidth(), bH = b->getHeight();

        // 如果b是敌机，使用碰撞矩形
        if (EnemyPlane* enemy = dynamic_cast<EnemyPlane*>(b)) {
            bX = enemy->getCollisionX();
            bY = enemy->getCollisionY();
            bW = enemy->getCollisionWidth();
            bH = enemy->getCollisionHeight();
        }

        // 如果a是敌机，使用碰撞矩形
        if (EnemyPlane* enemy = dynamic_cast<EnemyPlane*>(a)) {
            aX = enemy->getCollisionX();
            aY = enemy->getCollisionY();
            aW = enemy->getCollisionWidth();
            aH = enemy->getCollisionHeight();
        }

        return (aX < bX + bW &&
            aX + aW > bX &&
            aY < bY + bH &&
            aY + aH > bY);
        };

    // 1. 玩家与敌机碰撞（飞机相撞）
    for (auto* enemyPlane : enemies) {
        EnemyPlane* enemy = static_cast<EnemyPlane*>(enemyPlane);

        if (isColliding(&player, enemy)) {
            // 玩家受到伤害（敌机造成固定伤害）
            int collisionDamage = enemy->getCollisionDamage();
            player.isDead(collisionDamage);

            // 敌机受到反弹伤害（根据敌机类型不同）
            int enemyCollisionDamage;
            switch (enemy->getEnemyType()) {
            case EnemyType::NORMAL:
                enemyCollisionDamage = 50;  // 普通敌机
                break;
            case EnemyType::FAST:
                enemyCollisionDamage = 30;  // 快速敌机
                break;
            case EnemyType::BOSS:
                enemyCollisionDamage = 100; // BOSS敌机
                break;
            default:
                enemyCollisionDamage = 40;
            }
            enemy->isDead(enemyCollisionDamage);

            // 如果玩家死亡，游戏结束
            if (player.getHealth() <= 0) {
                gameOver = true;
                return;
            }
        }
    }

    // 2. 玩家子弹与敌机碰撞
    auto& playerBullets = player.getBullets();
    for (auto bulletIt = playerBullets.begin(); bulletIt != playerBullets.end();) {
        Bullet* bullet = *bulletIt;
        bool bulletHit = false;

        if (bullet && bullet->isValid()) {
            for (auto enemyIt = enemies.begin(); enemyIt != enemies.end(); ++enemyIt) {
                EnemyPlane* enemy = static_cast<EnemyPlane*>(*enemyIt);

                if (enemy && enemy->getHealth() > 0 && isColliding(bullet, enemy)) {
                    // 子弹命中敌机
                    int bulletDamage = bullet->getDamage();
                    enemy->isDead(bulletDamage);

                    // 标记子弹命中
                    bulletHit = true;

                    // 检查敌机是否被摧毁
                    if (enemy->getHealth() <= 0) {
                        // 分数会在 removeDeadObjects 中增加
                    }
                    break; // 一颗子弹只能打中一个敌机
                }
            }

            // 如果子弹命中，从容器中移除并删除
            if (bulletHit) {
                delete bullet;
                bulletIt = playerBullets.erase(bulletIt);
            }
            else {
                ++bulletIt;
            }
        }
        else {
            ++bulletIt;
        }
    }

    // 3. 敌机子弹与玩家碰撞
    for (auto* enemyPlane : enemies) {
        EnemyPlane* enemy = static_cast<EnemyPlane*>(enemyPlane);
        auto& enemyBullets = enemy->getBullets();

        for (auto bulletIt = enemyBullets.begin(); bulletIt != enemyBullets.end();) {
            Bullet* bullet = *bulletIt;

            if (bullet && bullet->isValid() && isColliding(bullet, &player)) {
                // 子弹命中玩家
                int bulletDamage = bullet->getDamage();
                player.isDead(bulletDamage);

                // 移除子弹
                delete bullet;
                bulletIt = enemyBullets.erase(bulletIt);

                // 检查玩家是否死亡
                if (player.getHealth() <= 0) {
                    gameOver = true;
                    return;
                }
            }
            else {
                ++bulletIt;
            }
        }
    }
}

// 移除已销毁的对象（爆炸的飞机、出界的子弹）
void GameView::removeDeadObjects() {

    static int totalKilledThisRound = 0;  // 本回合累计消灭数（改为静态）

    // 使用迭代器遍历
    auto it = enemies.begin();
    while (it != enemies.end()) {
        // 解引用迭代器得到 Plane*，然后转换
        Plane* enemyPlane = *it;
        EnemyPlane* enemy = static_cast<EnemyPlane*>(enemyPlane);

        // 检查是否需要移除
        bool isDead = enemy->getHealth() <= 0;
        bool isOutOfScreen = enemy->getY() > WINDOW_HEIGHT ||
            enemy->getX() < -enemy->getWidth() ||
            enemy->getX() > WINDOW_WIDTH;

        if (isDead || isOutOfScreen) {
            ++totalKilledThisRound;
            // 如果是被玩家摧毁的，增加分数
            if (isDead && enemy->getY() < WINDOW_HEIGHT) {
                 score+= enemy->getValue();
            }

            delete enemy;  // 释放内存
            it = enemies.erase(it);  // 移除元素，it 指向下一个
        }
        else {
            ++it;  // 继续下一个
        }
    }

    // 检查是否满足进入下一回合的条件
    if (totalKilledThisRound >= roundClearCondition) {
        nextRound();
        totalKilledThisRound = 0;  // 重置
    }
}

void GameView::nextRound() {
    ++currentRound;
    roundEnemyCount = 0;

    // 每回合增加最大敌机数和清除条件
    roundMaxEnemies += 2;  // 每回合增加2架
    ++roundClearCondition;  // 每回合需要多消灭2架

    // 每3回合增加敌机生成频率
    if (currentRound % 3 == 0 && enemySpawnInterval > 300) {
        enemySpawnInterval -= 100;  // 增加生成频率，最低300ms
    }

    // 恢复玩家血量（每回合回血50点）
    int newHealth = player.getHealth() + 50;
    if (newHealth > player.getMaxHealth()) {
        newHealth = player.getMaxHealth();
    }
    player.setHealth(newHealth);

    // 重置生成计时器
    lastEnemySpawnTime = std::chrono::steady_clock::now();

    // 输出回合信息（调试用）
    std::cout << "进入第 " << currentRound << " 回合！" << std::endl;
    std::cout << "最大敌机数: " << roundMaxEnemies
        << ", 清除条件: " << roundClearCondition
        << ", 生成间隔: " << enemySpawnInterval << "ms" << std::endl;
}


// 更新所有游戏对象（调用各自的update）
void GameView::updateGameObjects() {

    // 更新玩家
    player.update();

    // 更新所有敌机
    for (auto* enemy : enemies) {enemy->update();}
}

// 玩家技能（特殊攻击等）
void GameView::skill() {
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        currentTime - lastSkillTime
    ).count();
    if (elapsed >= skillCoolTime) {
        // 技能效果：清除屏幕内所有敌机
        int count = enemies.size();
        for (auto* enemy : enemies) {
            delete enemy;
        }
        enemies.clear();

        // 增加分数
         score+= count * 50;

        // 重置冷却计时
        lastSkillTime = currentTime;

        // 可以在这里添加技能特效
        std::cout << "使用技能！清除了 " << count << " 架敌机" << std::endl;
    }
}
