#include <SDL3/SDL.h>
#include <iostream>
#include <cmath>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int BOX_SIZE = 50;
const float MOVE_SPEED = 0.1f; // 移动速度因子

int main(int argc, char* argv[]) {
    // 初始化SDL
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        std::cerr << "SDL初始化失败: " << SDL_GetError() << std::endl;
        return 1;
    }

    // 创建窗口
    SDL_Window* window = SDL_CreateWindow("方块移动演示 - SDL3",
                                         SCREEN_WIDTH, SCREEN_HEIGHT,
                                         SDL_WINDOW_RESIZABLE);
    if (!window) {
        std::cerr << "窗口创建失败: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    // 创建渲染器
    SDL_Renderer* renderer = SDL_CreateRenderer(window, NULL);
    if (!renderer) {
        std::cerr << "渲染器创建失败: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // 方块初始位置
    SDL_FRect box = {SCREEN_WIDTH / 2.0f - BOX_SIZE / 2.0f, 
                     SCREEN_HEIGHT / 2.0f - BOX_SIZE / 2.0f, 
                     BOX_SIZE, BOX_SIZE};
    
    // 目标位置
    float targetX = box.x;
    float targetY = box.y;
    
    // 主循环标志
    bool quit = false;
    SDL_Event e;
    
    // 主循环
    while (!quit) {
        // 处理事件
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) {
                quit = true;
            }
            // 处理鼠标点击
            else if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                if (e.button.button == SDL_BUTTON_LEFT) {
                    targetX = e.button.x - BOX_SIZE / 2.0f;
                    targetY = e.button.y - BOX_SIZE / 2.0f;
                }
            }
            // 处理窗口事件
            else if (e.type == SDL_EVENT_WINDOW_RESIZED) {
                // 如果需要，可以在这里处理窗口大小变化
            }
        }
        
        // 平滑移动方块到目标位置
        if (box.x != targetX || box.y != targetY) {
            // 计算当前位置与目标位置的距离
            float dx = targetX - box.x;
            float dy = targetY - box.y;
            
            // 如果距离很小，直接设置到目标位置
            if (std::abs(dx) < 0.5f && std::abs(dy) < 0.5f) {
                box.x = targetX;
                box.y = targetY;
            } else {
                // 使用线性插值平滑移动
                box.x += dx * MOVE_SPEED;
                box.y += dy * MOVE_SPEED;
            }
        }
        
        // 清屏
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        // 绘制方块
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &box);
        
        // 更新屏幕
        SDL_RenderPresent(renderer);
        
        // 稍微延迟以控制帧率
        SDL_Delay(16); // 约60FPS
    }
    
    // 清理资源
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}