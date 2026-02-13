#include "Bullet.h"
#include "utils.h"

// 构造函数：初始化所有成员变量
Bullet::Bullet()
    : speed(0), damage(0), direction(Direction::UP),
    m_isValid(true), m_type(BulletType::PLAYER_BULLET1) {
    // 初始化尺寸为0（等待后续设置）
    setSize(0, 0);
}
// 析构函数：默认实现（无动态资源需额外释放）
Bullet::~Bullet() {}

// 更新子弹状态：移动并检查是否超出窗口边界
void Bullet::update() { 
    move();
    // 检查是否超出窗口范围，超出则标记为无效
    if (m_x < 0 || m_x + m_width > WINDOW_WIDTH ||
        m_y < 0 || m_y + m_height > WINDOW_HEIGHT) {
        m_isValid = false;
    }
}

// 绘制子弹：根据子弹类型获取对应图像并绘制
void Bullet::draw() {
    auto it = bulletPropsMap.find(m_type);
    if (it != bulletPropsMap.end()) {
        putimageAlpha(m_x, m_y, it->second.image);
    }
}

// 移动子弹：根据方向和速度更新位置
void Bullet::move() {
    switch (direction) {
    case Direction::UP:    m_y -= speed; break;
    case Direction::DOWN:  m_y += speed; break;
    case Direction::LEFT:  m_x -= speed; break;
    case Direction::RIGHT: m_x += speed; break;
    }
}

// 判断子弹是否有效
bool Bullet::isValid() const {
    return m_isValid;
}

// 获取子弹移动方向
Direction Bullet::getDirection() const {
    return direction;
}

// 获取子弹速度
int Bullet::getSpeed() const {
    return speed;
}

// 获取子弹类型
BulletType Bullet::getType() const {
    return m_type;
}

// 获取子弹伤害值
int Bullet::getDamage() const {
    return damage;
}

// 设置子弹移动方向
void Bullet::setDirection(Direction dir) {
    direction = dir;
}

// 设置子弹速度
void Bullet::setSpeed(int s) {
    speed = s;
}

// 设置子弹类型
void Bullet::setType(BulletType type) {
    m_type = type;
}

// 设置子弹伤害值
void Bullet::setDamage(int d) {
    damage = d;
}