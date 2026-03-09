#version 430 core
/*
这个Shader用来生成一张渐变图像，
图像的每个像素的颜色由其UV坐标决定，
可以测试是否正确生成了渐变图像。
*/

// 每个Work Group 16x16线程
layout(local_size_x = 16, local_size_y = 16) in;

// 输出图像，binding=0对应C++中的glBindImageTexture(0, ...)
layout(rgba8, binding = 0) uniform image2D img_output;

void main() {
  // 获取当前线程的全局像素坐标
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);

  // 获取图像尺寸（用于归一化UV）
  ivec2 img_size = imageSize(img_output);

  // 边界检查：防止Dispatch网格超出图像尺寸
  if (coord.x >= img_size.x || coord.y >= img_size.y)
    return;

  // 生成UV坐标（0.0到1.0）
  vec2 uv = vec2(coord) / vec2(img_size);

  // 生成颜色：红色随X增加，绿色随Y增加，蓝色固定0.5
  vec4 color = vec4(uv.x, uv.y, 0.5, 1.0);

  // 写入图像
  imageStore(img_output, coord, color);
}