#pragma once
#include "shape_data.h"
#include <gl_wrappers/texture.h>
#include <vector>

class ISDFGenerator {
public:
  virtual ~ISDFGenerator() = default;

  // 核心接口：生成SDF到目标纹理
  // 参数：shapes（场景数据），outputTex（输出目标），width/height（分辨率）

  /**
   * @brief 生成SDF到目标纹理
   *
   * @param shapes 形状数据数组
   * @param outputTex 输出的纹理对象
   * @param width 分辨率宽度
   * @param height 分辨率高度
   */
  virtual void generate(const std::vector<ShapeData> &shapes,
                        Texture &outputTex, int width, int height) = 0;

  // 可选：每帧更新（用于动态场景）
  virtual void update(float deltaTime) {}

  // 获取生成器名称（调试用）
  virtual const char *getName() const = 0;
};