#pragma once
#include <glm/glm.hpp>

enum class ShapeType : int {
  Circle = 0, // 圆：data.xyzw = (cx, cy, radius, 0)
  Box = 1,    // 矩形：data.xyzw = (cx, cy, type, roundness),
              // size.xy = (half_w, half_h)
  Line = 2    // 线段：data.xyzw = (x1, y1, type, 0), size.xy = (x2, y2)
};

struct ShapeData {
  glm::vec4 data; // x, y, type, radius（或roundness）
  glm::vec4 size; // half_w/half_h（矩形）或 end_x/end_y（线段）

  /**
   * @brief 构造一个圆的数据
   *
   * @param x 圆心x
   * @param y 圆心y
   * @param radius 半径
   * @return ShapeData
   */
  static ShapeData makeCircle(float x, float y, float radius) {
    return ShapeData{
        glm::vec4(x, y, static_cast<float>(ShapeType::Circle), radius),
        glm::vec4(0.0f, 0.0f, 0.0f, 0.0f)};
  }

  /**
   * @brief 构造一个轴对齐矩形的数据
   *
   * @param x 圆心x
   * @param y 圆心y
   * @param half_w 半宽度
   * @param half_h 半高度
   * @param roundness 圆角（未使用）
   * @return ShapeData
   */
  static ShapeData makeBox(float x, float y, float half_w, float half_h,
                           float roundness = 0.0f) {
    return ShapeData{
        glm::vec4(x, y, static_cast<float>(ShapeType::Box), roundness),
        glm::vec4(half_w, half_h, 0.0f, 0.0f)};
  }

  /**
   * @brief 构造一个线段的数据
   *
   * @param x1 点1x
   * @param y1 点1y
   * @param x2 点2x
   * @param y2 点2y
   * @return ShapeData
   */
  static ShapeData makeLine(float x1, float y1, float x2, float y2) {
    return ShapeData{
        glm::vec4(x1, y1, static_cast<float>(ShapeType::Line), 0.0f),
        glm::vec4(x2, y2, 0.0f, 0.0f)};
  }
};