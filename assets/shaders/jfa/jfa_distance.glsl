#version 430 core

layout(local_size_x = 16, local_size_y = 16) in;

layout(rgba32f, binding = 0) uniform readonly image2D seed_input;
layout(r8, binding = 1) uniform readonly image2D mask_input;

layout(r32f, binding = 2) uniform writeonly image2D sdf_output;

void main() {
  ivec2 coord = ivec2(gl_GlobalInvocationID.xy);
  ivec2 size = imageSize(seed_input);
  if (coord.x >= size.x || coord.y >= size.y)
    return;

  vec4 seed = imageLoad(seed_input, coord);
  float dist = (seed.a > 0.5) ? length(vec2(coord) - seed.xy) : 99999.0;

  float is_inside = imageLoad(mask_input, coord).r;
  float signed_dist = (is_inside > 0.5) ? -dist : dist;

  vec4 color;
  color.r = signed_dist;

  imageStore(sdf_output, coord, color);
}