#pragma once
#include <glad/glad.h>
#include <string>

class Texture {
public:
  GLuint ID;
  int width, height;

private:
  GLenum internalFormat;

public:
  // 创建空纹理（用于Compute Shader写入）
  explicit Texture(int w, int h, GLenum internalFormat = GL_RGBA8);

  // 从文件加载（需要stb_image.h，可选实现）
  // explicit Texture(const char* filePath, bool flipY = true);

  ~Texture();

  // 禁止拷贝，允许移动
  Texture(const Texture &) = delete;
  Texture &operator=(const Texture &) = delete;
  Texture(Texture &&other) noexcept;
  Texture &operator=(Texture &&other) noexcept;

  // 绑定到传统纹理单元（供Fragment Shader的sampler2D使用）
  // slot: 0对应GL_TEXTURE0, 1对应GL_TEXTURE1...
  void bind(GLuint slot = 0) const;
  void unbind() const;

  // 绑定到Image Unit（供Compute Shader的image2D使用）
  // unit: Image Unit编号（对应shader中的binding）
  // access: GL_READ_ONLY, GL_WRITE_ONLY, GL_READ_WRITE
  // format: GL_RGBA8, GL_RGBA32F...
  void bindImage(GLuint unit, GLenum access, GLenum format) const;

  // 设置纹理参数（过滤、环绕）
  void setParameters(GLenum minFilter = GL_LINEAR, GLenum magFilter = GL_LINEAR,
                     GLenum wrapS = GL_CLAMP_TO_EDGE,
                     GLenum wrapT = GL_CLAMP_TO_EDGE);

  // 手动上传数据（如果非Compute生成）
  void uploadData(const void *data, GLenum format = GL_RGBA,
                  GLenum type = GL_UNSIGNED_BYTE);

private:
  void release();
};