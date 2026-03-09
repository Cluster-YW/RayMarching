#version 430 core
in vec2 vTexCoord;  // 从Vertex Shader接收
out vec4 FragColor; // 输出到屏幕

uniform sampler2D
    screenTexture; // 传统纹理采样器（对应Compute Shader写入的纹理）

void main() {
  // 从纹理采样（使用Compute Shader生成的数据）
  FragColor = texture(screenTexture, vTexCoord);
}