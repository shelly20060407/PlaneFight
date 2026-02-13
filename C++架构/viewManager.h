#ifndef VIEW_MANAGER_H
#define VIEW_MANAGER_H

#include "viewbase.h"
#include "MenuView.h"
#include "TeamIntroduceView.h"
#include "EndView.h"
#include "GameView.h"
#include "SettingView.h"

// 视图管理器类，负责视图切换
class ViewManager {
public:
    // 视图类型枚举
    enum class ViewType {
        Menu,           // 菜单
        TeamIntroduce,  // 团队介绍
        Setting,        // 设置
        Game,           // 游戏
        End             // 结束
    };

    ViewManager() = default; // 构造函数
    ~ViewManager() { // 析构函数，释放当前视图
        if (currentView) {
            delete currentView;
            currentView = nullptr;
        }
    }

    // 实现switchTo函数：切换视图
    void switchTo(ViewType type) {
        // 第一步：先销毁当前的视图（关掉旧频道）
        if (currentView) {
            delete currentView; // 释放旧视图的内存
            currentView = nullptr; // 清空指针，避免野指针
            std::cout << "销毁了旧的视图" << std::endl; // 调试日志，告诉咱们旧视图删了
        }

        // 第二步：根据要切换的类型，创建新的视图
        switch (type) {
        case ViewType::Menu:
            // 切换到菜单视图
            currentView = new MenuView();
            std::cout << "切换到菜单视图" << std::endl;
            break;

        case ViewType::TeamIntroduce:
            // 切换到团队介绍视图
            currentView = new TeamIntroduceView();
            std::cout << "切换到团队介绍视图" << std::endl;
            break;

        case ViewType::Setting:
            // 切换到设置视图
            currentView = new Setting();
            std::cout << "切换到设置视图" << std::endl;
            break;

        case ViewType::Game:
            // 切换到游戏视图（还要调用enter初始化游戏）
            currentView = new GameView();
            // 游戏视图需要初始化，所以调用GameView的enter函数
            static_cast<GameView*>(currentView)->enter();
            std::cout << "切换到游戏视图，已初始化游戏" << std::endl;
            break;

        case ViewType::End:
            // 切换到结束视图
            currentView = new EndView();
            static_cast<EndView*>(currentView)->enter();  // ✅ 添加这行，调用enter初始化
            std::cout << "切换到结束视图" << std::endl;
            break;

        default:
            // 万一传了不认识的类型，默认切到菜单
            currentView = new MenuView();
            std::cout << "未知视图类型，默认切换到菜单视图" << std::endl;
            break;
        }
    }

    void update() { // 更新当前视图
        if (currentView) currentView->update();
    }
    void draw() { // 绘制当前视图
        if (currentView) currentView->draw();
    }
    void handleInput(ExMessage& msg) { // 处理当前视图输入
        if (currentView) currentView->handleInput(msg);
    }

private:
    View* currentView = nullptr; // 当前激活的视图
};

extern ViewManager viewManager; // 全局视图管理器实例
#endif // VIEW_MANAGER_H