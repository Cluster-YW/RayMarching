#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class Shader {
public:
  GLuint ID; // 唯一分配的shader id

  // 构造函数：加载并编译shader
  // 图形shader
  Shader(const char *vertexPath, const char *fragmentPath);
  // 计算shader
  Shader(const char *computePath);

  // 析构函数：释放OpenGL资源
  ~Shader();

  // 禁止拷贝：防止重复删除
  Shader(const Shader &) = delete;
  Shader &operator=(const Shader &) = delete;

  // 移动：临时转移资源
  Shader(Shader &&other) noexcept;
  Shader &operator=(Shader &&other) noexcept;

  void use() const; // 使用shader

  // 设置uniform变量
  void setBool(const std::string &name, bool value) const;
  void setInt(const std::string &name, int value) const;
  void setFloat(const std::string &name, float value) const;
  void setVec2(const std::string &name, float x, float y) const;
  void setVec2(const std::string &name, const glm::vec2 &value) const;
  void setVec3(const std::string &name, float x, float y, float z) const;
  void setVec3(const std::string &name, const glm::vec3 &value) const;
  void setVec4(const std::string &name, float x, float y, float z,
               float w) const;
  void setVec4(const std::string &name, const glm::vec4 &value) const;

private:
  std::string readFile(const char *filePath);
  GLuint compileShader(const char *code, GLenum type);
  void checkCompileErrors(GLuint shader, GLenum type);
  void checkLinkErrors(GLuint program);
};