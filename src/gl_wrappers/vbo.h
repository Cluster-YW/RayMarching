#pragma once

#include <glad/glad.h>
#include <vector>

class VBO {
public:
  GLuint ID;

  // 构造函数：创建缓冲并上传数据
  VBO(const void *data, size_t size, GLenum usage = GL_STATIC_DRAW);

  // 析构：删除缓冲
  ~VBO();

  // 禁止拷贝，允许移动（同Shader）
  VBO(const VBO &) = delete;
  VBO &operator=(const VBO &) = delete;
  VBO(VBO &&other) noexcept;
  VBO &operator=(VBO &&other) noexcept;

  // 常用操作
  void bind() const;
  void unbind() const; // 实际开发中很少用，但教学清晰

  // 更新数据（用于动态缓冲）
  void update(const void *data, size_t size, GLintptr offset = 0);

private:
  void release(); // 辅助函数：实际删除
};
