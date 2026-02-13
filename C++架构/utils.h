#ifndef UTILS_H
#define UTILS_H

#include <easyx.h>
#include <windows.h> 
#pragma comment(lib, "Msimg32.lib")

// 加载所有游戏资源（图片、音效等）
void loadAllResources();

// 绘制带Alpha通道的图片（支持透明效果）
// x,y：绘制位置（左上角）；img：待绘制的图片
void putimageAlpha(int x, int y, IMAGE* img);

// 判断点(x,y)是否在矩形区域内（左l,上t,右r,下b）
// 区域不包含边界
bool isPointInArea(int x, int y, int l, int t, int r, int b);

#endif // UTILS_H