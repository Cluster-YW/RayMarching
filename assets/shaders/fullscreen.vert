#version 430 core
layout(location = 0) in vec2 aPos;      // 顶点位置：-1到1（NDC空间）
layout(location = 1) in vec2 aTexCoord; // 纹理坐标：0到1

out vec2 vTexCoord; // 输出给Fragment Shader

void main() {
  gl_Position = vec4(aPos, 0.0, 1.0); // NDC空间，z=0，w=1
  vTexCoord = aTexCoord;
}