#include "global.h"
#include "utils.h"
#include <windows.h>

// 定义global.h中声明的全局IMAGE资源
IMAGE menu_bk_image;
IMAGE team_bk_image;
IMAGE setting_bk_image;
IMAGE end_bk_image;
IMAGE Game_bk_image;
IMAGE pause_bk_image;
IMAGE PlayerPlane_image;
IMAGE NormalEnemyPlane_image;
IMAGE FastEnemyPlane_image;
IMAGE BossEnemyPlane_image;
IMAGE Player_bullet1_image;
IMAGE Player_bullet2_image;
IMAGE NormalEnemy_bullet_image;
IMAGE FastEnemy_bullet_image;
IMAGE BossEnemy_bullet_image;

// 加载所有游戏资源（图片等）
void loadAllResources() {
    // 加载背景图片
    loadimage(&menu_bk_image, "Assert\\images\\Background\\menuview.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&team_bk_image, "Assert\\images\\Background\\teamview.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&setting_bk_image, "Assert\\images\\Background\\settingview.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&end_bk_image, "Assert\\images\\Background\\endview.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&Game_bk_image, "Assert\\images\\Background\\gameview.png", WINDOW_WIDTH, WINDOW_HEIGHT);
    loadimage(&pause_bk_image, "Assert\\images\\Background\\pauseview.png", WINDOW_WIDTH, WINDOW_HEIGHT);

    // 加载飞机图片
    loadimage(&PlayerPlane_image, "Assert\\images\\Planes\\player_plane.png");
    loadimage(&NormalEnemyPlane_image, "Assert\\images\\Planes\\normal_enemy.png");
    loadimage(&FastEnemyPlane_image, "Assert\\images\\Planes\\fast_enemy.png");
    loadimage(&BossEnemyPlane_image, "Assert\\images\\Planes\\boss_enemy.png");

    // 加载子弹图片
    loadimage(&Player_bullet1_image, "Assert\\images\\Bullets\\player_bullet1.png");
    loadimage(&Player_bullet2_image, "Assert\\images\\Bullets\\player_bullet2.png");
    loadimage(&NormalEnemy_bullet_image, "Assert\\images\\Bullets\\normal_enemy_bullet.png");
    loadimage(&FastEnemy_bullet_image, "Assert\\images\\Bullets\\fast_enemy_bullet.png");
    loadimage(&BossEnemy_bullet_image, "Assert\\images\\Bullets\\boss_bullet.png");

    // 可选：加载背景音乐
    /*
    mciSendString("open Assert\\musics\\bgm.mp3 alias bgm", NULL, 0, NULL);
    mciSendString("play bgm repeat", NULL, 0, NULL);
    mciSendString("setaudio bgm volume to 500", NULL, 0, NULL);
    */
}

// 绘制带Alpha通道的图片（支持透明效果）
void putimageAlpha(int x, int y, IMAGE* img) {
    if (img == nullptr) return; // 空指针保护
    int w = img->getwidth();
    int h = img->getheight();
    // 使用AlphaBlend实现透明绘制
    AlphaBlend(
        GetImageHDC(NULL),  // 目标DC
        x, y, w, h,         // 目标位置和大小
        GetImageHDC(img),   // 源图像DC
        0, 0, w, h,         // 源图像位置和大小
        { AC_SRC_OVER, 0, 255, AC_SRC_ALPHA }  // 混合模式
    );
}

// 判断点(x,y)是否在指定区域内（不包括边界）
bool isPointInArea(int x, int y, int l, int t, int r, int b) {
    // 区域范围：左<x<右 且 上<y<下
    return (x > l && x < r && y > t && y < b);
}