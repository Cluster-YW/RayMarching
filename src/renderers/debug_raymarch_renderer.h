#pragma once
#include "renderer.h"
#include <gl_wrappers/shader.h>
#include <glm/glm.hpp>

class DebugRaymarchRenderer : public IRenderer {
public:
  DebugRaymarchRenderer();

  void render(const Texture &sdf_tex, int width, int height,
              float time = 0.0f) override;
  const char *getName() const override { return "DebugRaymarch (Single Ray)"; }

  // 交互：按方向键移动光线起点
  void processInput(int key, int action) override;
  void update(float deltaTime) override;

private:
  Shader shader;
  VAO vao;
  VBO vbo;

  // 可交互的参数
  glm::vec2 rayOrigin;   // 光线起点
  glm::vec2 rayDir;      // 光线方向
  float rayAngle = 0.0f; // 角度（自动旋转或手动控制）

  void initQuad();
};