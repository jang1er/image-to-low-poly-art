#include <Shader.hpp>
#include <fstream>
#include <iostream>
#include <sstream>

Shader::Shader(const char* vertexPath, const char* fragmentPath) {
  std::string vertexCode;
  std::string fragmentCode;
  std::ifstream vShaderFile;
  std::ifstream fShaderFile;
  // ensure exceptions can be thrown on failure
  vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
  fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);

  try {
    // open the files
    vShaderFile.open(vertexPath);
    fShaderFile.open(fragmentPath);

    std::stringstream vShaderStream, fShaderStream;
    // read file's buffer contents into streams
    vShaderStream << vShaderFile.rdbuf();
    fShaderStream << fShaderFile.rdbuf();
    // close files
    vShaderFile.close();
    fShaderFile.close();
    // convert stream into string
    vertexCode = vShaderStream.str();
    fragmentCode = fShaderStream.str();
  } catch (std::ifstream::failure& e) {
    std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
  }
  const char* vShaderCode = vertexCode.c_str();
  const char* fShaderCode = fragmentCode.c_str();

  // compile shaders
  unsigned int vertex, fragment;

  vertex = compileShader(GL_VERTEX_SHADER, vertexCode);
  fragment = compileShader(GL_FRAGMENT_SHADER, fragmentCode);

  ID = createShader(vertex, fragment);
}

Shader::~Shader() {
  if (ID != 0) {
    glDeleteProgram(ID);
  }
}

unsigned int Shader::compileShader(unsigned int type,
                                   const std::string& source) {
  unsigned int id = glCreateShader(type);
  const char* src = source.c_str();
  glShaderSource(id, 1, &src, nullptr);
  glCompileShader(id);

  checkCompileErrors(id, type == GL_VERTEX_SHADER
                             ? ShaderType::VERTEX_SHADER
                             : ShaderType::FRAGMENT_SHADER);

  return id;
}

unsigned int Shader::createShader(unsigned int vertexShader,
                                  unsigned int fragmentShader) {
  unsigned int program = glCreateProgram();

  glAttachShader(program, vertexShader);
  glAttachShader(program, fragmentShader);
  glLinkProgram(program);
  checkCompileErrors(program, ShaderType::PROGRAM);

  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  return program;
}

void Shader::checkCompileErrors(unsigned int shader, ShaderType type) {
  int success;
  int infoLogLength;

  if (type == ShaderType::PROGRAM) {
    glGetProgramiv(shader, GL_LINK_STATUS, &success);
    if (!success) {
      glGetProgramiv(shader, GL_INFO_LOG_LENGTH, &infoLogLength);
      char* infoLog = new char[infoLogLength];
      glGetProgramInfoLog(shader, infoLogLength, nullptr, infoLog);
      std::cout << "ERROR::PROGRAM_LINKING_ERROR of type: PROGRAM\n"
                << infoLog << std::endl;
      delete[] infoLog;
    }
  } else {
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
      glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLogLength);
      char* infoLog = new char[infoLogLength];
      glGetShaderInfoLog(shader, infoLogLength, nullptr, infoLog);
      std::cout << "ERROR::SHADER_COMPILATION_ERROR of type: "
                << (type == ShaderType::VERTEX_SHADER ? "VERTEX" : "FRAGMENT")
                << "\n"
                << infoLog << std::endl;
      delete[] infoLog;
    }
  }
}

void Shader::use() { glUseProgram(ID); }
void Shader::setBool(const std::string& name, bool value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), (int)value);
}
void Shader::setInt(const std::string& name, int value) const {
  glUniform1i(glGetUniformLocation(ID, name.c_str()), value);
}
void Shader::setFloat(const std::string& name, float value) const {
  glUniform1f(glGetUniformLocation(ID, name.c_str()), value);
}
