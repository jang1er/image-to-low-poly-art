#pragma once

#include <glad/gl.h>

#include <string>

enum ShaderType { VERTEX_SHADER, FRAGMENT_SHADER, PROGRAM };

class Shader {
 public:
  unsigned int ID;

  Shader(const char *vertexPath, const char *fragmentPath);
  ~Shader();

  Shader(const Shader&) = delete;
  Shader& operator=(const Shader&) = delete;
  Shader(Shader&&) = delete;
  Shader& operator=(Shader&&) = delete;

  void use();

  // Utility Functions
  void setBool(const std::string &name, bool value) const;
  void setInt(const std::string &name, int value) const;
  void setFloat(const std::string &name, float value) const;

 private:
  unsigned int compileShader(unsigned int type, const std::string &source);
  unsigned int createShader(unsigned int vertexShader,
                            unsigned int fragmentShader);
  void checkCompileErrors(unsigned int shader, ShaderType type);
};
