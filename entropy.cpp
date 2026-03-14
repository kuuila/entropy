/**
 * 📈 Entropy - 熵增：有序走向无序
 * 
 * 演示：系统如何从有序走向无序
 * 灵感：热力学第二定律
 * 
 * 编译: g++ -O2 -o entropy entropy.cpp
 * 运行: ./entropy
 */

#include <iostream>
#include <vector>
#include <random>
#include <algorithm>
#include <iomanip>

#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RED "\033[31m"
#define RESET "\033[0m"

int main() {
    std::cout << "\n📈 熵增：有序走向无序\n";
    std::cout << "══════════════════════════════════════════════════════\n\n";
    
    const int N = 50;
    std::vector<int> particles(N);
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, N-1);
    
    // 初始状态：完全有序（左侧全黑，右侧全白）
    for (int i = 0; i < N; i++) {
        particles[i] = (i < N/2) ? 1 : 0;  // 1=黑, 0=白
    }
    
    auto display = [&]() {
        for (int i = 0; i < N; i++) {
            std::cout << (particles[i] ? "█" : "░");
        }
    };
    
    auto entropy = [&]() {
        int black = 0;
        for (int p : particles) if (p) black++;
        
        // 计算左侧和右侧的混合程度
        int left_black = 0, right_black = 0;
        for (int i = 0; i < N/2; i++) if (particles[i]) left_black++;
        for (int i = N/2; i < N; i++) if (particles[i]) right_black++;
        
        // 熵 = 混合程度
        double s = 0;
        if (left_black > 0 && left_black < N/2) {
            double p = (double)left_black / (N/2);
            s -= p * log2(p) + (1-p) * log2(1-p);
        }
        if (right_black > 0 && right_black < N/2) {
            double p = (double)right_black / (N/2);
            s -= p * log2(p) + (1-p) * log2(1-p);
        }
        return s;
    };
    
    std::cout << "初始状态 (完全有序):\n";
    std::cout << "  ";
    display();
    std::cout << "  熵 = " << std::fixed << std::setprecision(2) << entropy() << "\n\n";
    
    std::cout << "按 Enter 开始熵增过程...\n";
    std::cin.get();
    
    std::cout << "\n演化过程:\n";
    std::cout << "────────────────────────────────────────────────────\n";
    
    // 模拟熵增
    for (int step = 0; step <= 500; step++) {
        // 随机交换两个粒子
        int i = dis(gen);
        int j = dis(gen);
        std::swap(particles[i], particles[j]);
        
        // 每50步显示一次
        if (step % 50 == 0) {
            double s = entropy();
            const char* color = (s < 0.5) ? GREEN : (s < 1.5) ? YELLOW : RED;
            
            std::cout << std::setw(4) << step << ": ";
            display();
            std::cout << " " << color << "熵=" << std::setw(5) << s << RESET << "\n";
        }
    }
    
    std::cout << "\n══════════════════════════════════════════════════════\n";
    
    double final_entropy = entropy();
    std::cout << "最终熵: " << final_entropy << "\n";
    
    std::cout << "\n💡 启示:\n";
    std::cout << "  • 熵只会增加，不会减少（封闭系统）\n";
    std::cout << "  • 有序需要能量维持，无序是自然趋势\n";
    std::cout << "  • 你的房间会越来越乱，这是物理定律\n";
    std::cout << "  • 生命是逆熵：从无序中创造有序\n";
    
    std::cout << "\n🎭 哲思:\n";
    std::cout << "  宇宙的最终命运：热寂\n";
    std::cout << "  所有有序最终都会归于无序\n";
    std::cout << "  生命的意义：在熵增中创造瞬间的有序\n";
    
    return 0;
}
