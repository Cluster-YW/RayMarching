#version 430 core

// 定义线程组大小
layout(local_size_x = 16, local_size_y = 16) in;
// 定义输出图像
layout(rgba8, binding = 0) uniform image2D img_output;

// Circle data(for most 4 circles)
// format:[x,y,z,radius]
uniform vec4 circles[4];
uniform int circleCount;

// signed distance function
float sdCircle(vec2 p, vec2 center, float radius) {
  return length(p - center) - radius;
}

// 计算到所有圆的合并距离
// Union : min
float map(vec2 p) {
  float minDist = 99999.0;

  for (int i = 0; i < circleCount; i++) {
    float d = sdCircle(p, circles[i].xy, circles[i].w);
    minDist = min(minDist, d);
  }
  return minDist;
}

void main() {
  // 获取该线程处理的像素坐标
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
  ivec2 img_size = imageSize(img_output);

  if (coord.x >= img_size.x || coord.y >= img_size.y)
    return;

  // xy坐标转为uv（修改类型float -> int）
  vec2 uv = vec2(coord);

  // 计算有向距离场
  float dist = map(uv);

  vec4 color;

  // 计算输出颜色
  if (dist < 0.0) {
    // 圆内：红色
    color = vec4(0.8, 0.2, 0.2, 1.0);
  } else {
    // 圆外：距离场灰度（越远越白）
    float intensity = clamp(dist / 300.0, 0.0, 1.0);
    color = vec4(intensity, intensity, intensity, 1.0);
  }

  // 写入输出图像
  imageStore(img_output, coord, color);
}