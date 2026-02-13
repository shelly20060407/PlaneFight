//EndView
/*
负责人：woodenwind
*/
#include"EndView.h"
#include"viewManager.h"

void EndView::enter()
{
	//初始化按钮文本,大小
	backButton = TextButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 + 20, 200, 50, "返回主菜单");
	restartButton = TextButton(WINDOW_WIDTH / 2 - 100, WINDOW_HEIGHT / 2 + 90, 200, 50, "重新开始");
}

void EndView::update()
{
	POINT mousePos;
	GetCursorPos(&mousePos);
	ScreenToClient(GetHWnd(), &mousePos);
	//更新按钮悬停状态
	backButton.isClicked(mousePos.x, mousePos.y);
	restartButton.isClicked(mousePos.x, mousePos.y);
}

void EndView::draw()
{
	putimage(0, 0, &end_bk_image);

	// 显示最终得分
	char scoreText[100];
	sprintf_s(scoreText, "最终得分: %d", score);  // 使用全局score变量
	int textWidth = textwidth(scoreText);
	outtextxy(WINDOW_WIDTH / 2 - textWidth / 2, WINDOW_HEIGHT / 2 - 80, scoreText);

	// 绘制按钮
	backButton.draw();
	restartButton.draw();
}

void EndView::handleInput(ExMessage& msg)
{
	// 处理ESC键 - 返回主菜单
	if (msg.message == WM_KEYDOWN && msg.vkcode == VK_ESCAPE) {
		viewManager.switchTo(ViewManager::ViewType::Menu);
		return;
	}

	if (msg.message == WM_LBUTTONDOWN)
	{
		if (backButton.isClicked(msg.x, msg.y))
		{
			viewManager.switchTo(ViewManager::ViewType::Menu);
		}
		else if (restartButton.isClicked(msg.x, msg.y))
		{
			viewManager.switchTo(ViewManager::ViewType::Game);
		}
	}
}

void EndView::quit()
{

}
