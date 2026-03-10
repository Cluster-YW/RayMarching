#pragma once

#include "renderers/renderer.h"
#include "sdf_generator.h"
#include <GLFW/glfw3.h>
#include <memory>
#include <vector>

// 应用程序主类
class Application {
public:
  Application(int width, int height, const char *title);
  ~Application();

  // 运行主循环
  void run();

  // 设置SDF生成器（策略模式关键！）
  void setSDFGenerator(std::unique_ptr<ISDFGenerator> generator);

  // 添加形状到场景
  void addShape(const ShapeData &shape);
  void clearShapes();

  // 设置布尔运算模式
  void setOperationMode(int mode) { currentOpMode = mode; }
  int getOperationMode() const { return currentOpMode; }

private:
  // 窗口与上下文
  GLFWwindow *window = nullptr;
  int width, height;

  // 子系统（组合）
  std::unique_ptr<ISDFGenerator> sdfGenerator; // 可替换的算法
  std::unique_ptr<IRenderer> renderer;         // 固定的渲染器

  // 场景数据
  std::vector<ShapeData> shapes;
  int currentOpMode = 0; // 0=Union, 1=Intersect, 2=Subtract

  // 中间资源
  std::unique_ptr<Texture> sdfTexture; // SDF输出纹理

  // 内部方法
  bool initGLFW(const char *title);
  bool initGLAD();
  void initResources();

  void processInput(float deltaTime);
  void update(float deltaTime);
  void render();

  // 工具
  static void framebufferSizeCallback(GLFWwindow *window, int w, int h);
};