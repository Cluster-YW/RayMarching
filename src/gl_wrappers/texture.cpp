#include "texture.h"

Texture::Texture(int w, int h, GLenum internalFormat)
    : ID(0), width(w), height(h), internalFormat(internalFormat) {
  // 生成并获取ID
  glGenTextures(1, &ID);
  bind();

  GLenum format, type;
  switch (internalFormat) {
  case GL_R8:
    format = GL_RED;
    type = GL_UNSIGNED_BYTE;
    break;
  case GL_RGBA8:
    format = GL_RGBA;
    type = GL_UNSIGNED_BYTE;
    break;
  case GL_RGBA32F:
    format = GL_RGBA;
    type = GL_FLOAT;
    break;
  default:
    format = GL_RGBA;
    type = GL_UNSIGNED_BYTE;
  }

  // 分配GPU存储空间并设置格式
  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, //
               w, h, 0,                          //
               format, type, nullptr);
  setParameters();

  unbind();
}

Texture::~Texture() { release(); }

Texture::Texture(Texture &&other) noexcept
    : ID(other.ID), width(other.width), height(other.height) {
  other.ID = 0;
  other.width = 0;
  other.height = 0;
}

Texture &Texture::operator=(Texture &&other) noexcept {
  if (this != &other) {
    release();
    ID = other.ID;
    width = other.width;
    height = other.height;
    other.ID = 0;
    other.width = 0;
    other.height = 0;
  }
  return *this;
}

void Texture::bind(GLuint slot) const {
  glActiveTexture(GL_TEXTURE0 + slot);
  glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture::unbind() const { glBindTexture(GL_TEXTURE_2D, 0); }

void Texture::setParameters(GLenum minFilter, GLenum magFilter, GLenum wrapS,
                            GLenum wrapT) {
  bind();
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, minFilter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, magFilter);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrapS);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrapT);
  unbind();
}

// 绑定到ImageUnit，供ComputeShader读写
// 参数列表：
//  unit：ImageUnit的编号
//  access：访问模式，可选值：GL_READ_ONLY, GL_WRITE_ONLY, GL_READ_WRITE
//  format：数据格式，如GL_RGBA32F
void Texture::bindImage(GLuint unit, GLenum access, GLenum format) const {
  glBindImageTexture(unit, ID, 0, GL_FALSE, 0, access, format);
}

void Texture::uploadData(const void *data, GLenum format, GLenum type) {
  bind();
  glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, format, type,
               data);
  unbind();
}

void Texture::release() {
  if (ID != 0) {
    glDeleteTextures(1, &ID);
    ID = 0;
  }
}