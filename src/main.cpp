#include "gl_wrappers/shader.h"
#include "gl_wrappers/texture.h"
#include "gl_wrappers/vao.h"
#include "gl_wrappers/vbo.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>

// 窗口设置
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// 错误回调：GLFW出错时调用
void error_callback(int error, const char *description) {
  std::cerr << "GLFW Error " << error << ": " << description << std::endl;
}

// 窗口大小改变回调
void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
  glViewport(0, 0, width, height);
}

// 检查OpenGL错误（调试用）
void checkGLError(const char *location) {
  GLenum err;
  if ((err = glGetError()) != GL_NO_ERROR) {
    std::cerr << "OpenGL error at " << location << ": " << err << std::endl;
    while ((err = glGetError()) != GL_NO_ERROR) {
    }
  }
}

enum class ShapeType : int { Circle = 0, Box = 1, Line = 2 };
struct ShapeData {
  glm::vec4 data; // x, y, type, radius/roundness
  glm::vec4 size; // half_w, half_h (for box), or end_x, end_y (for line)
};

int initGLFW();
int initGLAD();
void printInfo();

void processInput(GLFWwindow *window);

GLFWwindow *window;

std::vector<ShapeData> shapes = {
    // 中央大圆：data=(400,300,0,80), size=(0,0,0,0)
    {{400.0f, 300.0f, 0.0f, 80.0f}, {0.0f, 0.0f, 0.0f, 0.0f}},

    // 右侧矩形：data=(600,300,1,0), size=(50,80,0,0)  half_w=50, half_h=80
    {{600.0f, 300.0f, 1.0f, 0.0f}, {50.0f, 80.0f, 0.0f, 0.0f}},

    // 左上线段：data=(100,100,2,0), size=(200,200,0,0)  从(100,100)到(200,200)
    {{100.0f, 100.0f, 2.0f, 0.0f}, {200.0f, 200.0f, 0.0f, 0.0f}}};
int shapeCount = 3;
int currentOp = 0;

int main() {
  // 初始化GLFW
  if (initGLFW() == -1)
    return -1;

  // 初始化GLAD（加载OpenGL函数指针）
  if (initGLAD() == -1)
    return -1;

  printInfo();

  // ==========================================
  // 3. 创建资源（使用你的封装类）
  // ==========================================

  try {
    // --- 3.1 创建Shader ---
    // Compute Shader：计算距离场
    Shader computeProgram("assets/shaders/compute_sdf_primitives.glsl");

    // Graphics Shader：显示纹理
    Shader displayProgram("assets/shaders/fullscreen.vert",
                          "assets/shaders/display.frag");

    checkGLError("Shader creation");

    // --- 3.2 创建输出纹理（Compute写入，Graphics读取）---
    // 注意：宽度高度最好是16的倍数（因为Compute local size是16x16）
    int texWidth = ((SCR_WIDTH + 15) / 16) * 16; // 对齐到16
    int texHeight = ((SCR_HEIGHT + 15) / 16) * 16;

    Texture computeTex(texWidth, texHeight, GL_RGBA8);
    std::cout << "Texture created: " << texWidth << "x" << texHeight
              << ", ID: " << computeTex.ID << std::endl;

    // 绑定到Image Unit 0（供Compute Shader写入）
    // 参数：unit=0, access=GL_WRITE_ONLY, format=GL_RGBA8
    computeTex.bindImage(0, GL_WRITE_ONLY, GL_RGBA8);
    checkGLError("Texture setup");

    // --- 3.3 创建全屏四边形（VAO+VBO）---
    // 顶点数据：x,y, u,v
    float vertices[] = {
        // 第一个三角形（左下->右下->右上）
        -1.0f, -1.0f, 0.0f, 0.0f, // 左下
        1.0f, -1.0f, 1.0f, 0.0f,  // 右下
        1.0f, 1.0f, 1.0f, 1.0f,   // 右上

        // 第二个三角形（左下->右上->左上）
        -1.0f, -1.0f, 0.0f, 0.0f, // 左下
        1.0f, 1.0f, 1.0f, 1.0f,   // 右上
        -1.0f, 1.0f, 0.0f, 1.0f   // 左上
    };

    VBO quadVBO(vertices, sizeof(vertices), GL_STATIC_DRAW);
    VAO quadVAO;

    // 配置顶点属性：
    // Location 0：位置，2个float，stride=4*sizeof(float)，offset=0
    quadVAO.linkAttrib(quadVBO, 0, 2, GL_FLOAT, 4 * sizeof(float), (void *)0);

    // Location 1：UV，2个float，stride=4*sizeof(float)，offset=2*sizeof(float)
    quadVAO.linkAttrib(quadVBO, 1, 2, GL_FLOAT, 4 * sizeof(float),
                       (void *)(2 * sizeof(float)));

    quadVAO.unbind(); // 配置完成，解绑
    std::cout << "VAO/VBO created successfully" << std::endl;
    checkGLError("VAO/VBO setup");

    // ===== 渲染循环 =====
    std::cout << "Entering render loop..." << std::endl;

    while (!glfwWindowShouldClose(window)) {
      // --- 输入处理 ---
      processInput(window);

      // --- Pass 1: Compute Shader ---
      computeProgram.use();

      // 计算Dispatch数量：(width + 15) / 16 即向上取整除以16
      GLuint numGroupsX = (texWidth + 15) / 16;
      GLuint numGroupsY = (texHeight + 15) / 16;

      for (int i = 0; i < shapes.size() && i < 8; i++) {
        std::string base = "shapes[" + std::to_string(i) + "]";
        computeProgram.setVec4(base + ".data", shapes[i].data);
        computeProgram.setVec4(base + ".size", shapes[i].size);
      }
      computeProgram.setInt("shapeCount", shapeCount);
      computeProgram.setInt("opMode", currentOp);

      glDispatchCompute(numGroupsX, numGroupsY, 1);

      // 内存屏障：确保Compute写入完成，才能被Fragment Shader读取
      glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
      checkGLError("Compute dispatch");

      // --- Pass 2: Graphics (显示结果) ---
      glClearColor(0.0f, 0.0f, 0.0f,
                   1.0f); // 清屏为黑色（如果看到黑色说明没显示出来）
      glClear(GL_COLOR_BUFFER_BIT);

      displayProgram.use();

      // 绑定纹理到Texture Unit 0（给Fragment Shader的sampler2D）
      computeTex.bind(0);

      // 设置Uniform：告诉Shader从unit 0采样（对应GL_TEXTURE0）
      displayProgram.setInt("screenTexture", 0);

      // 绘制全屏四边形
      quadVAO.drawArrays(GL_TRIANGLES, 6);
      checkGLError("Graphics draw");

      // 交换缓冲并轮询事件
      glfwSwapBuffers(window);
      glfwPollEvents();
    }
    // ===== 循环结束 =====
    std::cout << "Render loop ended. Cleaning up..." << std::endl;

  } catch (const std::exception &e) {
    std::cerr << "Exception caught: " << e.what() << std::endl;
    glfwTerminate();
    return -1;
  } // 异常处理

  // 清理（RAII会自动处理，但这里显式结束GLFW）
  glfwTerminate();
  std::cout << "Program terminated successfully" << std::endl;
  return 0;
}

void processInput(GLFWwindow *window) {
  if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
    glfwSetWindowShouldClose(window, true);
  if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS)
    currentOp = 0; // Union
  if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
    currentOp = 1; // Intersect
  if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS)
    currentOp = 2; // Subtract
}

int initGLFW() {
  glfwSetErrorCallback(error_callback);
  if (!glfwInit()) {
    std::cerr << "Failed to initialize GLFW" << std::endl;
    return -1;
  }

  // 配置OpenGL 4.3 Core（Compute Shader需要4.3+）
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  // 创建窗口
  window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT,
                            "Ray Marching 2D - Stage 2 Test", nullptr, nullptr);
  if (!window) {
    std::cerr << "Failed to create GLFW window" << std::endl;
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  return 0;
}

int initGLAD() {
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    std::cerr << "Failed to initialize GLAD" << std::endl;
    return -1;
  }
  return 0;
}

void printInfo() {
  // 打印OpenGL信息（验证版本）
  std::cout << "OpenGL Vendor: " << glGetString(GL_VENDOR) << std::endl;
  std::cout << "OpenGL Renderer: " << glGetString(GL_RENDERER) << std::endl;
  std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
  std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION)
            << std::endl;

  // 检查Compute Shader支持
  GLint max_work_group_size[3];
  glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 0, &max_work_group_size[0]);
  glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_SIZE, 1, &max_work_group_size[1]);
  std::cout << "Max Compute Work Group Size: " << max_work_group_size[0] << "x"
            << max_work_group_size[1] << std::endl;
};