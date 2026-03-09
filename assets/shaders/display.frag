#version 430 core
in vec2 vTexCoord;  // 从Vertex Shader接收
out vec4 FragColor; // 输出到屏幕

uniform sampler2D screenTexture; // 采样器：对应C++中bind(0)的纹理

void main() {
  // texture()内建函数：采样纹理
  // 从纹理采样并输出
  FragColor = texture(screenTexture, vTexCoord);
}