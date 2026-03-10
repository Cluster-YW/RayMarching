#pragma once
#include "sdf_generator.h"
#include <memory>
#include <shader.h>
#include <vector>

class JFAGenerator : public ISDFGenerator {
public:
  JFAGenerator(int width, int height);
  ~JFAGenerator() override = default;

  // 禁止拷贝，允许移动
  JFAGenerator(const JFAGenerator &) = delete;
  JFAGenerator &operator=(const JFAGenerator &) = delete;
  JFAGenerator(JFAGenerator &&) = default;
  JFAGenerator &operator=(JFAGenerator &&) = default;

  // 核心接口：生成SDF
  void generate(const std::vector<ShapeData> &shapes, Texture &outputTex,
                int width, int height) override;

  // JFA不支持逐帧更新（重新生成成本较高），但接口保留
  void update(float deltaTime) override {}

  const char *getName() const override { return "JFA (Jump Flooding)"; }

private:
  // 三个计算着色器
  Shader seedShader;  // Pass 1: 种子初始化
  Shader floodShader; // Pass 2: 跳跃传播
  Shader distShader;  // Pass 3: 距离变换

  // 中间纹理（Ping-Pong机制）
  std::unique_ptr<Texture> maskTex;  // R8: 障碍物遮罩（0/1）
  std::unique_ptr<Texture> seedTexA; // RGBA32F: Ping（种子坐标）
  std::unique_ptr<Texture> seedTexB; // RGBA32F: Pong（种子坐标）

  int texWidth, texHeight; // 对齐后的尺寸（16的倍数）
  int maxSteps;            // log2(max(width,height))

  // 内部方法
  void generateMask(const std::vector<ShapeData> &shapes);
  void dispatchFloodPass(Texture &readTex, Texture &writeTex, int step);
};