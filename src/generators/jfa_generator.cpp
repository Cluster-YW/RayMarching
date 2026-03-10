#include "jfa_generator.h"
#include "texture.h"
#include <algorithm>
#include <cmath>
#include <iostream>

/**
 * @brief 计算下一个2的整数次幂
 *
 * @param n 边界
 * @return int 2的幂
 */
static int nextPowerOfTwo(int n) {
  int power = 1;
  while (power < n)
    power <<= 1;
  return power;
}

JFAGenerator::JFAGenerator(int width, int height)
    : seedShader("assets/shaders/jfa/jfa_seed.glsl"),
      floodShader("assets/shaders/jfa/jfa_flood.glsl"),
      distShader("assets/shaders/jfa/jfa_distance.glsl") {
  // 对齐到16的倍数（Compute Shader优化）
  texWidth = ((width + 15) / 16) * 16;
  texHeight = ((height + 15) / 16) * 16;

  // 计算最大步数（JFA迭代次数）
  int maxDim = std::max(texWidth, texHeight);
  maxSteps = nextPowerOfTwo(maxDim);

  std::cout << "JFA Generator initialized: " << texWidth << "x" << texHeight
            << ", maxSteps=" << maxSteps << std::endl;

  // 创建中间纹理
  // Mask: R8 (8位单通道，0或1)
  maskTex = std::make_unique<Texture>(texWidth, texHeight, GL_R8);

  // Seed: RGBA32F (高精度存储坐标xy，距离z，有效性w)
  seedTexA = std::make_unique<Texture>(texWidth, texHeight, GL_RGBA32F);
  seedTexB = std::make_unique<Texture>(texWidth, texHeight, GL_RGBA32F);
}

void JFAGenerator::generate(const std::vector<ShapeData> &shapes,
                            Texture &outputTex, int width, int height) {
  GLuint numGroupsX = (texWidth + 15) / 16;
  GLuint numGroupsY = (texHeight + 15) / 16;

  // ===== Pass 1: 生成遮罩 =====
  generateMask(shapes); // 传入形状数据，生成障碍物遮罩

  // ===== Pass 2: 种子初始化 =====
  seedShader.use(); // 激活着色器
  // 设置纹理
  maskTex->bindImage(0, GL_READ_ONLY, GL_R8);
  seedTexA->bindImage(1, GL_WRITE_ONLY, GL_RGBA32F);
  glDispatchCompute(numGroupsX, numGroupsY, 1);        // 启动计算着色器
  glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT); // 等待计算完成

  // ===== Pass 3: 跳跃传播迭代 =====
  floodShader.use(); // 激活着色器

  int step = maxSteps;
  bool pingPong = true; // 交换标记：true:A->B, false:B->A

  while (step > 0) {
    floodShader.setInt("jump_step", step);
    if (pingPong) {
      dispatchFloodPass(*seedTexA, *seedTexB, step);
    } else {
      dispatchFloodPass(*seedTexB, *seedTexA, step);
    }
    step >>= 1;           // step /= 2;
    pingPong = !pingPong; // 置换标记
  }

  // ===== Pass 4: 距离变换 =====
  // 读取最后一次写入的纹理
  if (pingPong) {
    seedTexA->bindImage(0, GL_READ_ONLY, GL_RGBA32F);
  } else {
    seedTexB->bindImage(0, GL_READ_ONLY, GL_RGBA32F);
  }
  distShader.use(); // 激活着色器
  maskTex->bindImage(1, GL_READ_ONLY, GL_R8);
  outputTex.bindImage(2, GL_WRITE_ONLY, GL_R32F);
  glDispatchCompute(numGroupsX, numGroupsY, 1);        // 启动计算着色器
  glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT); // 等待计算完成
}

void JFAGenerator::dispatchFloodPass(Texture &readTex, Texture &writeTex,
                                     int step) {
  readTex.bindImage(0, GL_READ_ONLY, GL_RGBA32F);
  writeTex.bindImage(1, GL_WRITE_ONLY, GL_RGBA32F);

  GLuint numGroupsX = (texWidth + 15) / 16;
  GLuint numGroupsY = (texHeight + 15) / 16;
  glDispatchCompute(numGroupsX, numGroupsY, 1);
  glMemoryBarrier(GL_SHADER_IMAGE_ACCESS_BARRIER_BIT);
}

// CPU端的光栅化
void JFAGenerator::generateMask(const std::vector<ShapeData> &shapes) {
  // 创建缓冲区，每像素1字节
  std::vector<unsigned char> maskData(texWidth * texHeight, 0);

  // 遍历所有形状，计算其在纹理上的范围
  for (const auto &shape : shapes) {
    int type = static_cast<int>(shape.data.z);

    if (type == static_cast<int>(ShapeType::Circle)) {
      float cx = shape.data.x;
      float cy = shape.data.y;
      float r = shape.data.w;

      // 遍历包围盒内的像素
      int minX = std::max(0, (int)(cx - r));
      int maxX = std::min(texWidth - 1, (int)(cx + r));
      int minY = std::max(0, (int)(cy - r));
      int maxY = std::min(texHeight - 1, (int)(cy + r));

      for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
          float dx = x - cx;
          float dy = y - cy;
          if (dx * dx + dy * dy <= r * r) {
            maskData[y * texWidth + x] = 255;
          }
        }
      }
    } else if (type == static_cast<int>(ShapeType::Box)) {
      float cx = shape.data.x;
      float cy = shape.data.y;
      float hw = shape.size.x;
      float hh = shape.size.y;

      int minX = std::max(0, (int)(cx - hw));
      int maxX = std::min(texWidth - 1, (int)(cx + hw));
      int minY = std::max(0, (int)(cy - hh));
      int maxY = std::min(texHeight - 1, (int)(cy + hh));

      for (int y = minY; y <= maxY; y++) {
        for (int x = minX; x <= maxX; x++) {
          maskData[y * texWidth + x] = 255;
        }
      }
    } else if (type == static_cast<int>(ShapeType::Line)) {
      auto setPixel = [&](int x, int y) {
        if (x >= 0 && x < texWidth && y >= 0 && y < texHeight) {
          maskData[y * texWidth + x] = 255;
          // 增加容差，周围四个像素也认为在线段内
          if (x > 0 && maskData[(y - 1) * texWidth + x - 1] == 0)
            maskData[(y - 1) * texWidth + x - 1] = 255;
          if (y > 0 && maskData[(y - 1) * texWidth + x] == 0)
            maskData[(y - 1) * texWidth + x] = 255;
          if (x < texWidth - 1 && maskData[(y - 1) * texWidth + x + 1] == 0)
            maskData[(y - 1) * texWidth + x + 1] = 255;
          if (y < texHeight - 1 && maskData[(y + 1) * texWidth + x] == 0)
            maskData[(y + 1) * texWidth + x] = 255;
        }
      };

      // Bresenham画线算法
      // 获取起点和终点
      int x0 = (int)shape.data.x;
      int y0 = (int)shape.data.y;
      int x1 = (int)shape.size.x;
      int y1 = (int)shape.size.y;

      bool steep = std::abs(y1 - y0) > std::abs(x1 - x0);
      // 陡峭：|斜率|是否大于1
      if (steep) { // 翻转y和x，令k < 1，这样保证只有y需要选择
        std::swap(x0, y0);
        std::swap(x1, y1);
      }

      // 保持起点在左边(x0<=x1)，确保从左到右画
      if (x0 > x1) {
        std::swap(x0, x1);
        std::swap(y0, y1);
      }

      // Bresenham 算法
      int dx = x1 - x0;
      int dy = std::abs(y1 - y0);
      int err = dx / 2;
      int ystep = (y0 < y1) ? 1 : -1; // 处理递减的情况
      int y = y0;
      for (int x = x0; x <= x1; x++) {
        if (steep) { // 记得换回来
          setPixel(y, x);
        } else {
          setPixel(x, y);
        }
        err -= dy; // 这里采用了减法形式，和加法是等效的
        if (err < 0) {
          y += ystep;
          err += dx;
        }
      }
    }
  }

  // 上传数据到纹理
  maskTex->uploadData(maskData.data(), GL_RED, GL_UNSIGNED_BYTE);
}