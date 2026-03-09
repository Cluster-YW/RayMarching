#include "application.h"
#include <iostream>

int main() {
  try {
    // 创建应用
    Application app(800, 600, "SDF Renderer - Modular");

    // 设置初始场景（与之前相同的三个形状）
    app.addShape(
        {{400.0f, 300.0f, 0.0f, 80.0f}, {0.0f, 0.0f, 0.0f, 0.0f}}); // 圆
    app.addShape(
        {{600.0f, 300.0f, 1.0f, 0.0f}, {50.0f, 80.0f, 0.0f, 0.0f}}); // 矩形
    app.addShape(
        {{100.0f, 100.0f, 2.0f, 0.0f}, {200.0f, 200.0f, 0.0f, 0.0f}}); // 线段

    // 运行（内部处理所有渲染循环）
    app.run();

  } catch (const std::exception &e) {
    std::cerr << "Fatal error: " << e.what() << std::endl;
    return -1;
  }

  return 0;
}