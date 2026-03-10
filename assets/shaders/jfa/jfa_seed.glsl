#version 430 core
// 生成初始种子

layout(local_size_x = 16, local_size_y = 16) in;

// 只读输入：障碍物Mask
// 1=障碍物，0=空
layout(r8, binding = 0) uniform readonly image2D mask_input;

// 只写输出：种子纹理
// x,y = 种子位置
// z = 最短距离
// w = 有效性
layout(rgba32f, binding = 1) uniform writeonly image2D seed_output;

void main() {
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
  ivec2 size = imageSize(mask_input);
  if (coord.x >= size.x || coord.y >= size.y)
    return;

  float center = imageLoad(mask_input, coord).r;
  float left =
      (coord.x > 0) ? imageLoad(mask_input, coord + ivec2(-1, 0)).r : 0.0;
  float right = (coord.x < size.x - 1)
                    ? imageLoad(mask_input, coord + ivec2(1, 0)).r
                    : 0.0;
  float down =
      (coord.y > 0) ? imageLoad(mask_input, coord + ivec2(0, -1)).r : 0.0;
  float up = (coord.y < size.y - 1)
                 ? imageLoad(mask_input, coord + ivec2(0, 1)).r
                 : 0.0;

  // 边界判断
  bool is_boundary =
      (center > 0.5) && (left < 0.5 || right < 0.5 || down < 0.5 || up < 0.5);

  vec4 seed;
  if (is_boundary) {
    seed = vec4(vec2(coord), 0.0, 1.0);
  } else {
    seed = vec4(vec2(99999.0), 99999.0, 0.0);
  }

  imageStore(seed_output, coord, seed);
}