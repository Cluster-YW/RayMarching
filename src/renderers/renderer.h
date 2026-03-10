#pragma once
#include <gl_wrappers/texture.h>
#include <gl_wrappers/vao.h>
#include <gl_wrappers/vbo.h>

// 渲染器接口（Strategy模式）
class IRenderer {
public:
  virtual ~IRenderer() = default;

  // 核心接口：渲染一帧
  // 参数：sdf_tex（距离场），width/height（屏幕尺寸），time（用于动画）
  virtual void render(const Texture &sdf_tex, int width, int height,
                      float time = 0.0f) = 0;

  // 获取渲染器名称（调试用）
  virtual const char *getName() const = 0;

  // 可选：处理输入（如调试模式下的相机移动）
  virtual void processInput(int key, int action) {}

  // 可选：更新状态（如相机动画）
  virtual void update(float deltaTime) {}
};