#version 430 core
layout(location = 0) in vec2 aPos;      // 位置：-1到1
layout(location = 1) in vec2 aTexCoord; // UV：0到1

out vec2 vTexCoord; // 输出到Fragment Shader

void main() {
  // 内建输出变量gl_Position
  // 唯一必须输出
  // 决定了顶点在裁剪空间的位置
  gl_Position = vec4(aPos, 0.0, 1.0);
  vTexCoord = aTexCoord;
}