#include "texture_renderer.h"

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
TextureRenderer::TextureRenderer()
    : shader("assets/shaders/fullscreen.vert", "assets/shaders/display.frag"),
      vbo(QUAD_VERTICES, sizeof(QUAD_VERTICES), GL_STATIC_DRAW) {
  vao.linkAttrib(vbo, 0, 2, GL_FLOAT, 4 * sizeof(float), (void *)0);
  vao.linkAttrib(vbo, 1, 2, GL_FLOAT, 4 * sizeof(float),
                 (void *)(2 * sizeof(float)));
  vao.unbind();
}

void TextureRenderer::render(const Texture &sdf_tex, int width, int height,
                             float time) {
  shader.use();                      // 激活着色器
  sdf_tex.bind(0);                   // 绑定纹理
  shader.setInt("screenTexture", 0); // 设置纹理槽位
  vao.drawArrays(GL_TRIANGLES, 6);   // 启动绘制
}