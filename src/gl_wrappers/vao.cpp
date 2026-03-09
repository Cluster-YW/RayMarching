#include "vao.h"
#include "vbo.h"

VAO::VAO() : ID(0) { glGenVertexArrays(1, &ID); }

VAO::~VAO() { release(); }

// 移动构造
VAO::VAO(VAO &&other) noexcept : ID(other.ID) { other.ID = 0; }

// 移动赋值
VAO &VAO::operator=(VAO &&other) noexcept {
  if (this != &other) {
    release();
    ID = other.ID;
    other.ID = 0;
  }
  return *this;
}

void VAO::linkAttrib(const VBO &vbo, GLuint layout, GLuint numComponents,
                     GLenum type, GLsizei stride, void *offset) {
  bind();     // 绑定自身VAO
  vbo.bind(); // 绑定VBO

  glVertexAttribPointer(layout, numComponents, type, GL_FALSE, stride, offset);
  glEnableVertexAttribArray(layout); // 启用顶点属性数组
}

void VAO::bind() const { glBindVertexArray(ID); }
void VAO::unbind() const { glBindVertexArray(0); }

void VAO::drawArrays(GLenum mode, GLsizei count) const {
  bind();
  glDrawArrays(mode, 0, count);
}

void VAO::drawElements(GLenum mode, GLsizei count, GLenum type,
                       const void *indices) const {
  bind();
  glDrawElements(mode, count, type, indices);
}

void VAO::release() {
  if (ID != 0) {
    glDeleteVertexArrays(1, &ID);
    ID = 0;
  }
}