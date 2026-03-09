#pragma once
#include <gl_wrappers/shader.h>
#include <gl_wrappers/texture.h>
#include <gl_wrappers/vao.h>
#include <gl_wrappers/vbo.h>

// 全屏渲染器（负责最后的"把纹理画到屏幕"）
class FullscreenRenderer {
public:
  FullscreenRenderer();
  ~FullscreenRenderer() = default;

  // 禁止拷贝，允许移动（RAII）
  FullscreenRenderer(const FullscreenRenderer &) = delete;
  FullscreenRenderer &operator=(const FullscreenRenderer &) = delete;
  FullscreenRenderer(FullscreenRenderer &&) = default;
  FullscreenRenderer &operator=(FullscreenRenderer &&) = default;

  // 渲染指定纹理到屏幕
  void render(const Texture &texture, int slot = 0);

private:
  Shader displayShader;
  VAO quadVAO;
  VBO quadVBO;
};