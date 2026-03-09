#pragma once
#include "vbo.h"
#include <glad/glad.h>


class VAO {
public:
  GLuint ID;

  VAO();
  ~VAO();

  // 禁止拷贝，允许移动
  VAO(const VAO &) = delete;
  VAO &operator=(const VAO &) = delete;
  VAO(VAO &&other) noexcept;
  VAO &operator=(VAO &&other) noexcept;

  // 配置顶点属性
  // layout:        Shader中的location (如layout(location=0))
  // numComponents: 数据分量数 (vec2=2, vec3=3)
  // type:          数据类型，GL_FLOAT等
  // stride:        顶点结构体总字节数 (如sizeof(Vertex))
  // offset:        该属性在结构体中的偏移 (如offsetof(Vertex, position))
  void linkAttrib(const VBO &vbo, GLuint layout, GLuint numComponents,
                  GLenum type, GLsizei stride, void *offset);

  void bind() const;
  void unbind() const;

  // 绘制封装（非必须，但方便）
  void drawArrays(GLenum mode, GLsizei count) const;
  void drawElements(GLenum mode, GLsizei count, GLenum type,
                    const void *indices) const;

private:
  void release();
};