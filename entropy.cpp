/*
 * entropy - 熵增可视化器
 * 无依赖纯 C++ 实现
 * 
 * 展示有序如何不可逆地走向混沌
 * 熵增是宇宙的终极法则
 */

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>
#include <thread>
#include <chrono>

struct Particle {
    int x, y;
    int target_x, target_y;
    int chaos = 0;
};

void clear_screen() {
    std::cout << "\033[2J\033[1;1H";
}

void set_cursor(int y, int x) {
    std::cout << "\033[" << y << ";" << x << "H";
}

int main() {
    srand(time(nullptr));
    
    const int W = 60;
    const int H = 25;
    const int GRID = 6;
    
    std::vector<Particle> particles;
    int start_x = W / 2 - GRID * 2;
    int start_y = H / 2 - GRID;
    
    // 初始化有序排列
    for (int i = 0; i < GRID; i++) {
        for (int j = 0; j < GRID; j++) {
            Particle p;
            p.target_x = start_x + j * 4;
            p.target_y = start_y + i * 2;
            p.x = p.target_x;
            p.y = p.target_y;
            particles.push_back(p);
        }
    }
    
    int frame = 0;
    
    while (true) {
        clear_screen();
        set_cursor(1, 2);
        std::cout << "ENTROPY - 熵增可视化器 | Frame: " << frame;
        
        double entropy = std::min(100.0, frame / 5.0);
        set_cursor(2, 2);
        std::cout << "熵值: " << (int)entropy << "% | 按 Ctrl+C 退出";
        
        // 更新粒子
        for (auto& p : particles) {
            p.chaos = std::min(100, frame / 5);
            
            int dx = 0, dy = 0;
            if (rand() % 100 < p.chaos) {
                dx = (rand() % 3) - 1;
                dy = (rand() % 3) - 1;
            } else {
                if (p.x < p.target_x) dx = 1;
                else if (p.x > p.target_x) dx = -1;
                if (p.y < p.target_y) dy = 1;
                else if (p.y > p.target_y) dy = -1;
            }
            
            p.x = std::max(1, std::min(W-2, p.x + dx));
            p.y = std::max(4, std::min(H-1, p.y + dy));
        }
        
        // 绘制
        std::string buffer(H, '\n');
        for (int y = 0; y < H; y++) {
            buffer[y * (W + 1)] = '\n';
            for (int x = 0; x < W; x++) {
                buffer[y * (W + 1) + x + 1] = (x == 0 || x == W-1 || y == 0 || y == H-1) ? '#' : ' ';
            }
        }
        
        for (auto& p : particles) {
            char ch = p.chaos < 30 ? 'O' : p.chaos < 60 ? '+' : p.chaos < 90 ? '.' : '*';
            buffer[p.y * (W + 1) + p.x + 1] = ch;
        }
        
        set_cursor(0, 0);
        std::cout << buffer;
        
        std::this_thread::sleep_for(std::chrono::milliseconds(80));
        frame++;
    }
    
    return 0;
}
