#version 430 core
// 生成最终SDF

layout(local_size_x = 16, local_size_y = 16) in;

// 输入：JFA完成的Seed纹理
layout(rgba32f, binding = 0) uniform readonly image2D seed_input;
// 输入：原始Mask（用于判断内外符号）
layout(r8, binding = 1) uniform readonly image2D mask_input;

// 输出：最终SDF，单通道，存储距离
layout(r16f, binding = 2) uniform writeonly image2D sdf_output;

void main() {
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
  ivec2 size = imageSize(seed_input);
  if (coord.x >= size.x || coord.y >= size.y)
    return;

  // 读取Seed
  vec4 seed = imageLoad(seed_input, coord);

  float dist;
  if (seed.a < 0.5) { // 无效位置
    dist = 99999.0;
  } else { // 计算距离
    dist = length(vec2(coord) - seed.xy);
  }

  // 读取Mask，判断符号
  float is_inside = imageLoad(mask_input, coord).r;
  float signed_dist = (is_inside > 0.5) ? -dist : dist;

  imageStore(sdf_output, coord, vec4(signed_dist, 0.0, 0.0, 1.0));
}