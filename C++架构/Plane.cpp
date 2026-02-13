/*
 * 文件名: Entity.h
 * 负责人: 馅儿饼
 */

#include"global.h"
#include "Plane.h"
#include "Bullet.h"
#include "utils.h"

 // Plane基类构造函数：初始化所有成员变量的默认值
Plane::Plane()
    : m_health(0), m_maxHealth(0), m_speed(0),
    m_shootCooldown(0.0f), m_currentCooldown(0.0f),
    bulletType("") {
}

// Plane基类析构函数：释放所有子弹资源，避免内存泄漏
Plane::~Plane() {
    // 遍历子弹容器，删除每个动态分配的Bullet对象
    for (Bullet* bullet : bullets) {
        if (bullet != nullptr) {
            delete bullet;
            bullet = nullptr; // 避免野指针
        }
    }
    bullets.clear(); // 清空容器
}

// 受击处理：减少生命值，返回是否被摧毁（生命值<=0）
bool Plane::isDead(int damage) {
    if (m_health > 0)
    {
        m_health -= damage;
        return false;
    }
    return true;
}

// Getter系列：返回对应成员变量值
int Plane::getHealth() const {
    return m_health;
}

int Plane::getMaxHealth() const {
    return m_maxHealth;
}

int Plane::getSpeed() const {
    return m_speed;
}

float Plane::getShootCooldown() const {
    return m_shootCooldown;
}

// Setter系列：设置对应成员变量值
void Plane::setHealth(int health) {
    if (health >= 0 && health <= m_maxHealth) { // 限制生命值在合理范围
        m_health = health;
    }
}

void Plane::setMaxHealth(int maxHealth) {
    if (maxHealth > 0) {
        m_maxHealth = maxHealth;
        // 确保当前生命值不超过最大生命值
        if (m_health > m_maxHealth) {
            m_health = m_maxHealth;
        }
    }
}

void Plane::setSpeed(int speed) {
    if (speed >= 0) { // 速度非负
        m_speed = speed;
    }
}

// 设置射击冷却时间（基类默认实现）
void Plane::setShootCooldown(float cooldown) {
    if (cooldown >= 0.0f) { // 冷却时间非负
        m_shootCooldown = cooldown;
    }
}





// PlayerPlane类实现
PlayerPlane::PlayerPlane()
    : m_(0), m_currentBulletType(BulletType::PLAYER_BULLET1),
    m_shootTimer(0.0f), lastSwitchTime(std::chrono::steady_clock::now()) {
    // 初始化飞机基础属性
    m_maxHealth = 1000;
    m_health = m_maxHealth;
    m_speed = 8;
    m_shootCooldown = 0.2f; // 射击冷却时间0.2秒
    m_currentCooldown = 0.0f;

    // 设置初始位置（窗口底部中间）
    int planeWidth = PlayerPlane_image.getwidth();
    int planeHeight = PlayerPlane_image.getheight();
    m_x = (WINDOW_WIDTH - planeWidth) / 2;
    m_y = WINDOW_HEIGHT - planeHeight - 50; // 距离底部50像素
    setSize(planeWidth, planeHeight);
    setCollisionOffset(20,20);
}

// 玩家飞机析构函数：基类已释放子弹，此处无需额外操作
PlayerPlane::~PlayerPlane() {}

// 更新玩家状态：处理射击冷却、子弹更新和边界检查
void PlayerPlane::update() {
    // 减少射击冷却时间
    if (m_currentCooldown > 0) {
        m_currentCooldown -= 0.016f; // 假设每帧约16ms
    }

    // 更新所有子弹状态并移除无效子弹
    for (auto it = bullets.begin(); it != bullets.end();) {
        Bullet* bullet = *it;
        bullet->update();
        if (!bullet->isValid()) {
            delete bullet;
            it = bullets.erase(it);
        }
        else {
            ++it;
        }
    }

    // 确保飞机不超出窗口边界
    if (m_x < 0) m_x = 0;
    if (m_x + m_width > WINDOW_WIDTH) m_x = WINDOW_WIDTH - m_width;
    if (m_y < 0) m_y = 0;
    if (m_y + m_height > WINDOW_HEIGHT) m_y = WINDOW_HEIGHT - m_height;
}

// 绘制玩家飞机和所有子弹
void PlayerPlane::draw() {
    // 绘制飞机本体
    putimageAlpha(m_x, m_y, &PlayerPlane_image);

    // 绘制所有有效子弹
    for (Bullet* bullet : bullets) {
        if (bullet->isValid()) {
            bullet->draw();
        }
    }
}

// 玩家移动控制：响应键盘输入
void PlayerPlane::move() {
    // W键（'W'）和上方向键（VK_UP）都能上移
    if ((GetAsyncKeyState('W') & 0x8000 || GetAsyncKeyState(VK_UP) & 0x8000)) {
        m_y -= m_speed;
    }
    // S键 + 下方向键 下移
    if ((GetAsyncKeyState('S') & 0x8000 || GetAsyncKeyState(VK_DOWN) & 0x8000)) {
        m_y += m_speed;
    }
    // A键 + 左方向键 左移
    if ((GetAsyncKeyState('A') & 0x8000 || GetAsyncKeyState(VK_LEFT) & 0x8000)) {
        m_x -= m_speed;
    }
    // D键 + 右方向键 右移
    if ((GetAsyncKeyState('D') & 0x8000 || GetAsyncKeyState(VK_RIGHT) & 0x8000)) {
        m_x += m_speed;
    }

    // 切换子弹类型（R键）
    if ((GetAsyncKeyState('R') & 0x8000)) {
        switchBullet();
    }
}

// 射击逻辑：冷却结束时生成子弹
Bullet* PlayerPlane::shoot() {
    // 冷却未结束则不射击
    if (m_currentCooldown > 0) return nullptr;

    // 从子弹属性映射表中获取当前子弹类型的属性
    auto it = bulletPropsMap.find(m_currentBulletType);
    if (it == bulletPropsMap.end()) {
        return nullptr; // 无效子弹类型，不生成子弹
    }
    const BulletProps& props = it->second;

    // 初始化子弹属性
    Bullet* bullet = new Bullet();
    bullet->setType(m_currentBulletType);
    bullet->setSpeed(props.speed);
    bullet->setDamage(props.damage);
    bullet->setDirection(props.defaultDir);

    // 计算子弹初始位置（飞机顶部中间）
    int bulletX = m_x + (m_width - props.image->getwidth()) / 2;
    int bulletY = m_y - props.image->getheight();
    bullet->setPosition(bulletX, bulletY);
    bullet->setSize(props.image->getwidth(), props.image->getheight());

    // 添加到子弹列表并重置冷却
    bullets.push_back(bullet);
    m_currentCooldown = m_shootCooldown;
    return bullet;
}

// 玩家受击处理：可扩展无敌时间等逻辑
bool PlayerPlane::isDead(int damage) {
    return Plane::isDead(damage);
}

// 获取当前分数
int PlayerPlane::get() const {
    return m_;
}

// 增加分数（处理分数累加逻辑）
void PlayerPlane::add(int points) {
    if (points > 0) { // 只处理正分数（避免误减分）
        m_ += points;
    }
}

// 切换子弹类型
void PlayerPlane::switchBullet() {
    // 获取当前时间（毫秒）
    auto currentTime = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>
        (currentTime - lastSwitchTime).count();    // 检查是否超过冷却时间（当前时间 - 上次切换时间 >= 冷却时间）
    // 检查是否超过冷却时间（500毫秒）
    if (elapsed < SWITCH_COOLDOWN) {
        return; // 未到冷却时间，不执行切换
    }

    // 执行子弹切换逻辑
    m_currentBulletType = (m_currentBulletType == BulletType::PLAYER_BULLET1)
        ? BulletType::PLAYER_BULLET2
        : BulletType::PLAYER_BULLET1;
    m_shootCooldown = (m_currentBulletType == BulletType::PLAYER_BULLET1) ? 0.2f : 0.3f;

    // 更新上次切换时间为当前时间
    lastSwitchTime = currentTime;
}











// EnemyPlane类实现
const std::unordered_map<EnemyType, EnemyPlane::EnemyProps> EnemyPlane::propsMap = {
    {EnemyType::NORMAL, {100, 2, 10, BulletType::NORMAL_ENEMY_BULLET, 2.0f}}, // 普通敌机2秒1射
    {EnemyType::FAST, {50, 4, 20, BulletType::FAST_ENEMY_BULLET, 3.0f}},      // 快速敌机3秒1射
    {EnemyType::BOSS, {1000, 1, 100, BulletType::BOSS_BULLET, 1.0f}}          // BOSS 1秒1射（更密集）
};
EnemyPlane::EnemyPlane()
    : m_moveDirection(1), m_enemyType(EnemyType::NORMAL), m_Value(0) {
    // 初始化碰撞偏移（会在setEnemyType中重新设置）
    setCollisionOffset(0, 0);
}
EnemyPlane::~EnemyPlane() {}

void EnemyPlane::update() {
    move(); // 更新位置

    // 处理射击冷却（60帧/秒，每帧减0.016f）
    if (m_currentCooldown > 0) {
        m_currentCooldown -= 0.016f;
    }
    else {
        // 冷却结束，发射子弹
        shoot();
        m_currentCooldown = m_shootCooldown; // 重置冷却
    }

    // 管理子弹：更新状态并删除无效子弹
    for (auto it = bullets.begin(); it != bullets.end();) {
        Bullet* bullet = *it;
        bullet->update();
        if (!bullet->isValid()) {
            delete bullet;
            it = bullets.erase(it);
        }
        else {
            ++it;
        }
    }

    // 敌机出界后标记为无效（需在游戏管理器中处理删除）
    if (m_y > WINDOW_HEIGHT) {
        m_health = 0; // 出界视为死亡
    }
}

void EnemyPlane::draw() {
    // 根据敌机类型绘制对应图片
    switch (m_enemyType) {
    case EnemyType::NORMAL:
        putimageAlpha(m_x, m_y, &NormalEnemyPlane_image);
        break;
    case EnemyType::FAST:
        putimageAlpha(m_x, m_y, &FastEnemyPlane_image);
        break;
    case EnemyType::BOSS:
        putimageAlpha(m_x, m_y, &BossEnemyPlane_image);
        break;
    }

    // 绘制敌机子弹
    for (Bullet* bullet : bullets) {
        if (bullet->isValid()) {
            bullet->draw();
        }
    }
}

void EnemyPlane::move() {
    switch (m_enemyType) {
    case EnemyType::NORMAL:
        if (m_y + m_height <= (WINDOW_HEIGHT / 10 * 6))
        {
            m_y += m_speed;
            m_x += (rand() % 3) - 1; // 随机±1像素偏移，移动更自然
        }
        else
        {
            if (m_x <= 50) {
                m_moveDirection = 1; // 右移
            }
            else if (m_x + m_width >= WINDOW_WIDTH - 50) {
                m_moveDirection = -1; // 左移
            }
            m_x += m_moveDirection * m_speed;
        }
        break;

    case EnemyType::FAST:
        // 向下移动+X轴左右摆动，碰边界反转方向
        m_y += m_speed;
        m_x += m_moveDirection * 2; // 左右移动速度为2（可调整）
        // 碰左右边界反转方向（留10像素边距）
        if (m_x <= 10) m_moveDirection = 1;
        if (m_x + m_width >= WINDOW_WIDTH - 10) m_moveDirection = -1;
        break;

    case EnemyType::BOSS:
        // X轴50~WINDOW_WIDTH-50巡逻，Y轴缓慢但可见的下降
        static int bossYStep = 0; // 改为成员变量更佳

        // 先确保BOSS在可见区域内下降
        if (m_y < 100) { // 如果BOSS还在屏幕上方不可见区域
            m_y += 3; // 快速下降到可见区域
        }
        else {
            // 正常的X轴巡逻
            m_x += m_moveDirection;
            if (m_x <= 50) m_moveDirection = 1;
            if (m_x + m_width >= WINDOW_WIDTH - 50) m_moveDirection = -1;

            // 缓慢的Y轴下降（每10帧下降1像素）
            if (bossYStep++ >= 10) {
                m_y += 1;
                bossYStep = 0;
            }
        }
        break;
    }
}

Bullet* EnemyPlane::shoot() {
    // 冷却未结束则不射击（实际冷却控制在update中）
    if (m_currentCooldown > 0) return nullptr;

    // 获取当前敌机类型对应的子弹类型
    auto planeIt = propsMap.find(m_enemyType);
    if (planeIt == propsMap.end()) {
        return nullptr; // 无效敌机类型，不生成子弹
    }
    BulletType bulletType = planeIt->second.bulletType;

    // 从子弹属性映射表中获取子弹属性
    auto bulletIt = bulletPropsMap.find(bulletType);
    if (bulletIt == bulletPropsMap.end()) {
        return nullptr; // 无效子弹类型，不生成子弹
    }
    const BulletProps& props = bulletIt->second;

    // 初始化子弹属性
    Bullet* bullet = new Bullet();
    bullet->setType(bulletType);
    bullet->setSpeed(props.speed);
    bullet->setDamage(props.damage);
    bullet->setDirection(props.defaultDir);

    // 计算子弹初始位置（敌机底部中间）
    int bulletX = m_x + (m_width - props.image->getwidth()) / 2;
    int bulletY = m_y + m_height;
    bullet->setPosition(bulletX, bulletY);
    bullet->setSize(props.image->getwidth(), props.image->getheight());

    // 添加到子弹列表
    bullets.push_back(bullet);
    return bullet;
}

bool EnemyPlane::isDead(int damage) {
    return Plane::isDead(damage);
}

// 获取敌人类型
EnemyType EnemyPlane::getEnemyType() const {
    return m_enemyType;
}

// 获取击毁该敌人的得分
int EnemyPlane::getValue() const {
    return m_Value;
}

int EnemyPlane::getMoveDirection() const { return m_moveDirection; }


//属性表的修正bug 434行
inline std::string bulletTypeToString(BulletType type) {
    switch (type) {
    case BulletType::PLAYER_BULLET1: return "PLAYER_BULLET1";
    case BulletType::PLAYER_BULLET2: return "PLAYER_BULLET2";
    case BulletType::NORMAL_ENEMY_BULLET: return "NORMAL_ENEMY_BULLET";
    case BulletType::FAST_ENEMY_BULLET: return "FAST_ENEMY_BULLET";
    case BulletType::BOSS_BULLET: return "BOSS_BULLET";
    default: return ""; // 默认值
    }
}

void EnemyPlane::setEnemyType(EnemyType type) {
    m_enemyType = type;
    // 从propsMap获取对应类型的属性并初始化
    auto it = propsMap.find(type);
    if (it != propsMap.end()) {
        const auto& props = it->second;
        m_maxHealth = props.maxHealth;
        m_health = m_maxHealth; // 初始生命值为最大值
        m_speed = props.speed;
        m_shootCooldown = props.shootCooldown;
        bulletType = bulletTypeToString(props.bulletType);  // 关联子弹类型
        m_Value = props.Value; // 初始化分数
    }

    // 2. 根据敌机类型设置正确的图像尺寸
    int width = 0, height = 0;
    switch (type) {
    case EnemyType::NORMAL:
        width = NormalEnemyPlane_image.getwidth();
        height = NormalEnemyPlane_image.getheight();
        break;
    case EnemyType::FAST:
        width = FastEnemyPlane_image.getwidth();
        height = FastEnemyPlane_image.getheight();
        break;
    case EnemyType::BOSS:
        width = BossEnemyPlane_image.getwidth();
        height = BossEnemyPlane_image.getheight();
        break;
    }

    // 3. 设置实体尺寸
    setSize(width, height);

    // 根据敌机类型设置碰撞偏移（去除透明边界）
    switch (type) {
    case EnemyType::NORMAL:
        setCollisionOffset(8, 8);   // 普通敌机去除8像素透明边界
        break;
    case EnemyType::FAST:
        setCollisionOffset(5, 5);   // 快速敌机去除5像素透明边界
        break;
    case EnemyType::BOSS:
        setCollisionOffset(30,30); // BOSS去除15像素透明边界
        break;
    }
}


void EnemyPlane::setValue(int Value) { m_Value = Value; }
void EnemyPlane::setMoveDirection(int direction) { m_moveDirection = direction; }
int EnemyPlane::getCollisionDamage() const {
    switch (m_enemyType) {
    case EnemyType::NORMAL:
        return 20;  // 普通敌机碰撞伤害
    case EnemyType::FAST:
        return 15;  // 快速敌机碰撞伤害（速度快但伤害低）
    case EnemyType::BOSS:
        return 50;  // BOSS敌机碰撞伤害高
    default:
        return 10;
    }
}
