#pragma once
#include "renderer.h"
#include <gl_wrappers/shader.h>

class TextureRenderer : public IRenderer {
public:
  TextureRenderer();

  void render(const Texture &sdf_tex, int width, int height,
              float time = 0.0f) override;
  const char *getName() const override { return "TextureRenderer (Direct)"; }

private:
  Shader shader;
  VAO vao;
  VBO vbo;

  void initQuad();
};