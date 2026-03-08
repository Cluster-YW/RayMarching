#include <glad/glad.h>

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>

// 窗口大小（我们先用小窗口便于调试）
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// 错误回调函数：OpenGL出问题时会调用这个
void error_callback(int error, const char *description) {
  std::cerr << "GLFW Error (" << error << "): " << description << std::endl;
}

// 窗口大小改变回调
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}

void PrintValidInfo();

int main() {
  // 初始化GLFW
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW" << std::endl;
    return -1;
  }

  glfwSetErrorCallback(error_callback); // 设置错误回调（便于调试）

  // 配置OpenGL版本（必须4.3以上）
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  // 创建窗口（标题， monitor为NULL表示窗口模式，share为NULL表示不共享资源）
  GLFWwindow *window = glfwCreateWindow(
      SCR_WIDTH, SCR_HEIGHT, "Ray Marching 2D - Stage 1", NULL, NULL);
  if (!window) {
    std::cerr << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }

  // 绑定上下文
  glfwMakeContextCurrent(window);

  glfwSetFramebufferSizeCallback(
      window, framebuffer_size_callback); // 注册窗口尺寸调整回调函数

  // 初始化GLAD：加载OpenGL驱动函数（必须在MakeContextCurrent之后）
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD" << std::endl;
    return -1;
  }

  PrintValidInfo();

  // ===== 渲染循环 =====
  while (!glfwWindowShouldClose(window)) {
    // 输入处理
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
      glfwSetWindowShouldClose(window, true);

    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT); // 2D渲染，只需要渲染颜色缓冲区

    // 交换缓冲（双缓冲机制：前台显示，后台绘制，避免闪烁）
    glfwSwapBuffers(window);

    // 处理事件（键盘、鼠标、窗口移动等）
    glfwPollEvents();
  }

  // 清理资源
  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}

void PrintValidInfo() {
  // 打印OpenGL信息（验证版本）
  std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
  std::cout << "GPU: " << glGetString(GL_RENDERER) << std::endl;
  std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION)
            << std::endl;

  // 检查Compute Shader支持（OpenGL 4.3+必需）
  GLint max_compute_work_group_count[3];
  glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 0,
                  &max_compute_work_group_count[0]);
  glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 1,
                  &max_compute_work_group_count[1]);
  std::cout << "Max Compute Work Groups: " << max_compute_work_group_count[0]
            << "x" << max_compute_work_group_count[1] << std::endl;
}