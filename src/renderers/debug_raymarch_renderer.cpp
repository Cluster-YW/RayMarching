#include "debug_raymarch_renderer.h"
#include <GLFW/glfw3.h>
#include <cmath>

namespace {
// 文件作用域
float QUAD_VERTICES[] = {     // 位置     ,          ,UV     ,
    -1.0f, -1.0f, 0.0f, 0.0f, //
    1.0f,  -1.0f, 1.0f, 0.0f, //
    1.0f,  1.0f,  1.0f, 1.0f, //
    -1.0f, -1.0f, 0.0f, 0.0f, //
    1.0f,  1.0f,  1.0f, 1.0f, //
    -1.0f, 1.0f,  0.0f, 1.0f};

} // namespace

DebugRaymarchRenderer::DebugRaymarchRenderer()
    : shader("assets/shaders/fullscreen.vert",
             "assets/shaders/debug_raymarch.frag"),
      vbo(QUAD_VERTICES, sizeof(QUAD_VERTICES), GL_STATIC_DRAW),
      rayOrigin(400.0f, 50.0f), // 默认底部中央
      rayDir(0.0f, 1.0f) {
  vao.linkAttrib(vbo, 0, 2, GL_FLOAT, 4 * sizeof(float), (void *)0);
  vao.linkAttrib(vbo, 1, 2, GL_FLOAT, 4 * sizeof(float),
                 (void *)(2 * sizeof(float)));
  vao.unbind();
}

void DebugRaymarchRenderer::render(const Texture &sdf_tex, int width,
                                   int height, float time) {
  shader.use();

  // 绑定纹理
  sdf_tex.bind(0);
  shader.setInt("sdf_tex", 0);

  // 传递 uniforms
  shader.setVec2("resolution", glm::vec2(width, height));
  shader.setVec2("rayOrigin", rayOrigin);
  shader.setVec2("rayDir", rayDir);

  vao.drawArrays(GL_TRIANGLES, 6);
}

void DebugRaymarchRenderer::processInput(int key, int action) {
  if (action != GLFW_PRESS && action != GLFW_REPEAT)
    return;

  const float moveSpeed = 10.0f;
  const float rotSpeed = 0.1f;

  if (key == GLFW_KEY_UP)
    rayOrigin.y += moveSpeed;
  if (key == GLFW_KEY_DOWN)
    rayOrigin.y -= moveSpeed;
  if (key == GLFW_KEY_LEFT)
    rayOrigin.x -= moveSpeed;
  if (key == GLFW_KEY_RIGHT)
    rayOrigin.x += moveSpeed;

  // 方向旋转（Q/E键）
  if (key == GLFW_KEY_Q)
    rayAngle -= rotSpeed;
  if (key == GLFW_KEY_E)
    rayAngle += rotSpeed;
}

void DebugRaymarchRenderer::update(float deltaTime) {
  // 自动旋转演示（可选）
  rayAngle += deltaTime * 0.5f;
  rayDir = glm::vec2(cos(rayAngle), sin(rayAngle));
}