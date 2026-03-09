#pragma once
#include "sdf_generator.h"
#include <gl_wrappers/shader.h>
#include <memory>

// 暴力计算实现（当前的方法）
class BruteForceGenerator : public ISDFGenerator {
public:
  BruteForceGenerator();
  ~BruteForceGenerator() = default;

  void generate(const std::vector<ShapeData> &shapes, Texture &outputTex,
                int width, int height) override;

  void setOperation(int opMode); // 设置布尔运算模式

  const char *getName() const override { return "BruteForce"; }

private:
  Shader computeShader;
  int currentOpMode = 0; // Union
  bool shaderLoaded = false;
};