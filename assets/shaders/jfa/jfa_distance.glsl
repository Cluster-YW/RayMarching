#version 430 core

layout(local_size_x = 16, local_size_y = 16) in;

layout(rgba32f, binding = 0) uniform readonly image2D seed_input;
layout(r8, binding = 1) uniform readonly image2D mask_input;

// 修改 1：改为 rgba8，与 BruteForce 和 Application 的纹理格式一致
layout(rgba8, binding = 2) uniform writeonly image2D sdf_output;

void main() {
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
  ivec2 size = imageSize(seed_input);
  if (coord.x >= size.x || coord.y >= size.y)
    return;

  vec4 seed = imageLoad(seed_input, coord);
  float dist = (seed.a > 0.5) ? length(vec2(coord) - seed.xy) : 99999.0;

  float is_inside = imageLoad(mask_input, coord).r;
  float signed_dist = (is_inside > 0.5) ? -dist : dist;

  // 修改 2：直接输出可视化颜色（与 BruteForce 相同的颜色编码）
  vec4 color;
  float normDist = clamp(signed_dist / 100.0, -1.0, 1.0);

  if (is_inside > 0.5) {
    // 内部：红色
    float intensity = clamp(-normDist, 0.0, 1.0);
    color = vec4(0.5 + 0.5 * intensity, 0.0, 0.0, 1.0);
  } else if (abs(signed_dist) < 2.0) {
    // 边界白线
    color = vec4(1.0, 1.0, 1.0, 1.0);
  } else {
    // 外部：灰度+等高线
    float band = fract(signed_dist / 20.0);
    if (band < 0.1) {
      color = vec4(0.3, 0.3, 0.3, 1.0); // 等高线
    } else {
      color = vec4(vec3(0.5 + 0.5 * normDist), 1.0);
    }
  }

  imageStore(sdf_output, coord, color);
}