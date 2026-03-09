#include "brute_force_generator.h"
#include "texture.h"
#include <iostream>

BruteForceGenerator::BruteForceGenerator()
    : computeShader("assets/shaders/compute_sdf_primitives.glsl") {
  std::cout << "BruteForceGenerator initialized" << std::endl;
}
void BruteForceGenerator::setOperation(int opMode) { currentOpMode = opMode; }

void BruteForceGenerator::generate(const std::vector<ShapeData> &shapes,
                                   Texture &outputTex, int width, int height) {
  // 激活Shader
  computeShader.use();

  // 上传形状数据
  int count = std::min((int)shapes.size(), 8);
  for (int i = 0; i < count; i++) {
    std::string base = "shapes[" + std::to_string(i) + "]";
    computeShader.setVec4(base + ".data", shapes[i].data);
    computeShader.setVec4(base + ".size", shapes[i].size);
  }
  computeShader.setInt("shapeCount", count);
  computeShader.setInt("opMode", currentOpMode);

  // 绑定输出纹理
  outputTex.bindImage(0, GL_WRITE_ONLY, GL_RGBA8);

  // 执行计算
  GLuint numGroupsX = (width + 15) / 16;
  GLuint numGroupsY = (height + 15) / 16;
  glDispatchCompute(numGroupsX, numGroupsY, 1);
  glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
}