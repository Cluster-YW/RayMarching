#include "application.h"
#include "GLFW/glfw3.h"
#include "brute_force_generator.h"
#include "generators/jfa_generator.h"
#include "renderers/debug_raymarch_renderer.h"
#include "renderers/texture_renderer.h"
#include <glad/glad.h>
#include <iostream>
#include <iterator>

// ===== 主循环 =====
void Application::run() {
  float lastTime = 0.0f;
  int frameCount = 0;

  while (!glfwWindowShouldClose(window)) {
    float currentTime = glfwGetTime();
    float deltaTime = currentTime - lastTime;
    lastTime = currentTime;

    // === 阶段1: 输入处理 ===
    processInput(deltaTime);

    // === 阶段2: 逻辑更新 ===
    update(deltaTime);

    // === 阶段3: 渲染 ===
    render();

    glfwSwapBuffers(window);
    glfwPollEvents();

    if (++frameCount % 60 == 0) {
      std::cout << "Rendering frame " << frameCount << std::endl;
    }
  }
}

// ===== 处理输入 =====
void Application::processInput(float deltaTime) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
    glfwSetWindowShouldClose(window, true);
  }
  if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    setOperationMode(0);
  if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
    setOperationMode(1);
  if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
    setOperationMode(2);

  // 动态更新第一个形状（示例交互）
  if (!shapes.empty()) {
    float time = glfwGetTime();
    shapes[0].data.x = 400.0f + sin(time) * 100.0f;
    shapes[0].data.y = 300.0f + cos(time) * 50.0f;
  }
}

// ===== 逻辑更新 =====
void Application::update(float deltaTime) {
  // 如果生成器支持动态更新（如JFA的渐进 refine）
  if (sdfGenerator) {
    sdfGenerator->update(deltaTime);
  }
  if (renderer) {
    renderer->update(deltaTime);
  }
}

// ===== 渲染 =====
void Application::render() {
  // 清空 Framebuffer
  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);

  // 检查生成器和纹理
  if (!sdfGenerator || !sdfTexture || !renderer)
    return;

  // === Pass 1: 生成SDF（策略模式：不管内部是暴力还是JFA）===

  sdfGenerator->generate(shapes, *sdfTexture, width, height);

  // === Pass 2: 显示结果 ===
  renderer->render(*sdfTexture, width, height, glfwGetTime());
}

// ===== 初始化 =====
// 构造函数：创建窗口并初始化 glfw 和 glad
Application::Application(int w, int h, const char *title)
    : width(w), height(h) {

  if (!initGLFW(title)) {
    throw std::runtime_error("Failed to initialize GLFW");
  }
  if (!initGLAD()) {
    throw std::runtime_error("Failed to initialize GLAD");
  }

  initResources();
  std::cout << "Application created (" << width << "x" << height << ")"
            << std::endl;
}

void Application::initResources() {
  // 对齐到16的倍数（Compute Shader优化）
  int texW = ((width + 15) / 16) * 16;
  int texH = ((height + 15) / 16) * 16;

  // 创建SDF输出纹理
  // 采用32位float纹理，存储SDF值
  sdfTexture = std::make_unique<Texture>(texW, texH, GL_R32F);
  // 启用线性过滤
  sdfTexture->setParameters(GL_LINEAR, GL_LINEAR, GL_CLAMP_TO_EDGE,
                            GL_CLAMP_TO_EDGE);

  renderer = std::make_unique<DebugRaymarchRenderer>();

  setSDFGenerator(std::make_unique<JFAGenerator>(width, height));
}

bool Application::initGLFW(const char *title) {
  //   glfwSetErrorCallback(error_callback);
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW" << std::endl;
    // std::cerr << "Fatal error:" << e.what() << std::end;
    return false;
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  window = glfwCreateWindow(width, height, title, nullptr, nullptr);

  if (!window) {
    std::cerr << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return false;
  }

  glfwMakeContextCurrent(window);
  return true;
}

bool Application::initGLAD() {
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD" << std::endl;
    return false;
  }
  std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;
  return true;
}

// ===== 清理 =====
// 析构函数
Application::~Application() {
  glfwTerminate();
  std::cout << "Application destroyed" << std::endl;
}

// ===== 接口 =====
void Application::setSDFGenerator(std::unique_ptr<ISDFGenerator> generator) {
  sdfGenerator = std::move(generator);
  if (sdfGenerator) {
    std::cout << "Switched to: " << sdfGenerator->getName() << std::endl;
  }
}

void Application::addShape(const ShapeData &shape) {
  if (shapes.size() < 100) { // 限制数量避免性能问题
    shapes.push_back(shape);
  }
}

void Application::clearShapes() { shapes.clear(); }