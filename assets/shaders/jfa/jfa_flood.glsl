#version 430 core
// 进行跳跃传播

layout(local_size_x = 16, local_size_y = 16) in;

layout(rgba32f, binding = 0) uniform readonly image2D input_seed;
layout(rgba32f, binding = 1) uniform writeonly image2D output_seed;

// 由C++传入的当前步长
uniform int jump_step;

void main() {
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
  ivec2 size = imageSize(input_seed);
  if (coord.x >= size.x || coord.y >= size.y)
    return;

  vec4 best_seed = imageLoad(input_seed, coord);
  float best_dist = best_dist.z;

  // 每个像素遍历周围8个点 + 1个自身
  for (int y = -1; y <= 1; y++)
    for (int x = -1; x <= 1; x++) {
      ivec2 sample_coord = coord + ivec2(x, y) * jump_step;

      if (sample_coord.x < 0 || sample_coord.y < 0 ||
          sample_coord.x >= size.x || sample_coord.y >= size.y)
        continue;

      // 读取邻居种子
      vec4 neighbor_seed = imageLoad(input_seed, sample_coord);

      // 邻居有效性检查
      if (neighbor_seed.a > 0.5) {
        // 计算 自己-邻居的种子点 的距离
        vec2 diff = vec2(coord) - neighbor_seed.xy;
        float dist = length(diff);

        // 更新最佳种子
        if (dist < best_dist || best_seed.a < 0.5) {
          best_seed = neighbor_seed;
          best_dist = dist;
        }
      }
    }

  best_seed.z = best_dist;
  imageStore(output_seed, coord, best_seed);
}