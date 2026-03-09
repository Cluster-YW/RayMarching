#include "renderer.h"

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

// 构造函数，并自动绑定着色器、VBO、VAO
FullscreenRenderer::FullscreenRenderer()
    : displayShader("assets/shaders/fullscreen.vert",
                    "assets/shaders/display.frag"),
      quadVBO(QUAD_VERTICES, sizeof(QUAD_VERTICES), GL_STATIC_DRAW) {
  quadVAO.linkAttrib(quadVBO, 0, 2, GL_FLOAT, 4 * sizeof(float), (void *)0);
  quadVAO.linkAttrib(quadVBO, 1, 2, GL_FLOAT, 4 * sizeof(float),
                     (void *)(2 * sizeof(float)));
  quadVAO.unbind();
}

void FullscreenRenderer::render(const Texture &texture, int slot) {
  displayShader.use();                         // 激活着色器
  texture.bind(slot);                          // 绑定纹理
  displayShader.setInt("screenTexture", slot); // 设置纹理槽位
  quadVAO.drawArrays(GL_TRIANGLES, 6);         // 启动绘制
}