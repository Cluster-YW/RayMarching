#include "vbo.h"

VBO::VBO(const void *data, size_t size, GLenum usage) {
  // 生成buffer对象，获取ID
  glGenBuffers(1, &ID);
  // 绑定buffer对象
  bind();
  // 上传数据到缓冲区
  glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}

// 析构：清理资源
VBO::~VBO() { release(); }

// 移动构造
VBO::VBO(VBO &&other) noexcept : ID(other.ID) { other.ID = 0; }

VBO &VBO::operator=(VBO &&other) noexcept {
  if (this != &other) {
    if (ID != 0)
      glDeleteBuffers(1, &ID);
    ID = other.ID;
    other.ID = 0;
  }
  return *this;
}

void VBO::bind() const { glBindBuffer(GL_ARRAY_BUFFER, ID); }

void VBO::unbind() const { glBindBuffer(GL_ARRAY_BUFFER, 0); }

// 更新缓冲区数据
void VBO::update(const void *data, size_t size, GLintptr offset) {
  bind();
  glBufferSubData(GL_ARRAY_BUFFER, offset, size, data);
}

// 辅助函数：实际删除
void VBO::release() {
  if (ID != 0)
    glDeleteBuffers(1, &ID);
  ID = 0; // 防止重复释放
}