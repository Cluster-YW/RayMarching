#version 430 core

// 定义每个Work Group的大小：16x16个线程（共256线程，匹配GPU Warp倍数）
layout(local_size_x = 16, local_size_y = 16) in;

// 输出图像：rgba8格式，binding=0对应C++端的glBindImageTexture(0, ...)
layout(rgba8, binding = 0) uniform image2D img_output;

void main() {
  // 获取当前线程的全局坐标（像素坐标）
  // gl_GlobalInvocationID 是 uvec3（无符号三维向量）
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);

  // 获取图像尺寸（用于归一化UV）
  ivec2 img_size = imageSize(img_output);

  // 边界检查：如果Dispatch的计算网格超过了图像尺寸，提前返回
  // 这很重要，因为16x16的网格可能覆盖比800x600更大的区域（如512x512对齐）
  if (coord.x >= img_size.x || coord.y >= img_size.y)
    return;

  // 生成UV坐标（0.0到1.0）
  vec2 uv = vec2(coord) / vec2(img_size);

  // 生成颜色：红绿渐变（UV映射），蓝色固定0.5，Alpha=1.0
  vec4 color = vec4(uv.x, uv.y, 0.5, 1.0);

  // 写入图像：imageStore(图像, 坐标, 颜色)
  imageStore(img_output, coord, color);
}