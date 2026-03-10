#include "shader.h"
#include <fstream>
#include <iostream>
#include <sstream>

// 读取文件
std::string Shader::readFile(const char *filePath) {
  std::cout << "[Shader] Loading: " << filePath << std::endl;

  std::ifstream file(filePath);
  std::stringstream buffer;
  if (file) {
    buffer << file.rdbuf();
    return buffer.str();
  }
  std::cerr << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ: " << filePath
            << std::endl;
  return "";
}

Shader::Shader(const char *computePath) {
  std::string computeSource = readFile(computePath);
  const char *computeSourceCStr = computeSource.c_str();

  // 编译
  GLuint cs = compileShader(computeSourceCStr, GL_COMPUTE_SHADER);

  // 创建程序(链接)
  ID = glCreateProgram();
  glAttachShader(ID, cs);
  glLinkProgram(ID);
  checkLinkErrors(ID);

  // 删除着色器(已被链接到程序中)
  glDeleteShader(cs);
}

Shader::Shader(const char *vertexPath, const char *fragmentPath) {
  std::string vertexSource = readFile(vertexPath);
  std::string fragmentSource = readFile(fragmentPath);
  const char *vertexSourceCStr = vertexSource.c_str();
  const char *fragmentSourceCStr = fragmentSource.c_str();

  // 编译
  GLuint vs = compileShader(vertexSourceCStr, GL_VERTEX_SHADER);
  GLuint fs = compileShader(fragmentSourceCStr, GL_FRAGMENT_SHADER);

  // 创建程序(链接)
  ID = glCreateProgram();
  glAttachShader(ID, vs);
  glAttachShader(ID, fs);
  glLinkProgram(ID);
  checkLinkErrors(ID);

  // 清理
  glDeleteShader(vs);
  glDeleteShader(fs);
}

// 析构函数：资源清理
Shader::~Shader() {
  if (ID) {
    glDeleteShader(ID);
    std::cout << "Shader " << ID << "deleted" << std::endl;
  }
}

// 移动构造
Shader::Shader(Shader &&other) noexcept : ID(other.ID) { other.ID = 0; }

Shader &Shader::operator=(Shader &&other) noexcept {
  if (this != &other) {
    if (ID)
      glDeleteShader(ID);
    ID = other.ID;
    other.ID = 0;
  }
  return *this;
}

// 编译辅助函数
GLuint Shader::compileShader(const char *code, GLenum type) {
  GLuint shader = glCreateShader(type);
  glShaderSource(shader, 1, &code, nullptr);
  glCompileShader(shader);
  checkCompileErrors(shader, type);
  return shader;
}

// 编译错误检查
void Shader::checkCompileErrors(GLuint shader, GLenum type) {
  GLint success;
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if (!success) {
    char infoLog[1024];
    glGetShaderInfoLog(shader, 1024, nullptr, infoLog);
    std::cerr << "ERROR::SHADER_COMPILATION_ERROR of type: " << type << "\n"
              << infoLog
              << "\n -- --------------------------------------------------- -- "
              << std::endl;
  }
}

// 链接错误检查
void Shader::checkLinkErrors(GLuint program) {
  GLint success;
  glGetProgramiv(program, GL_LINK_STATUS, &success);
  if (!success) {
    char infoLog[1024];
    glGetProgramInfoLog(program, 1024, NULL, infoLog);
    std::cerr << "ERROR::PROGRAM_LINKING_ERROR\n"
              << infoLog
              << "\n -- --------------------------------------------------- -- "
              << std::endl;
  }
}

// 使用着色器
void Shader::use() const { glUseProgram(ID); }

// 设置 Uniforms
void Shader::setBool(const std::string &name, bool value) const {
  glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setInt(const std::string &name, int value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setFloat(const std::string &name, float value) const {
  glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}

void Shader::setVec2(const std::string &name, float x, float y) const {
  glUniform2f(glGetUniformLocation(ID, name.c_str()), x, y);
}

void Shader::setVec2(const std::string &name, const glm::vec2 &value) const {
  glUniform2f(glGetUniformLocation(ID, name.c_str()), value.x, value.y);
}

void Shader::setVec3(const std::string &name, float x, float y, float z) const {
  glUniform3f(glGetUniformLocation(ID, name.c_str()), x, y, z);
}

void Shader::setVec3(const std::string &name, const glm::vec3 &value) const {
  glUniform3f(glGetUniformLocation(ID, name.c_str()), value.x, value.y,
              value.z);
}

void Shader::setVec4(const std::string &name, float x, float y, float z,
                     float w) const {
  glUniform4f(glGetUniformLocation(ID, name.c_str()), x, y, z, w);
}

void Shader::setVec4(const std::string &name, const glm::vec4 &value) const {
  glUniform4f(glGetUniformLocation(ID, name.c_str()), value.x, value.y, value.z,
              value.w);
}
