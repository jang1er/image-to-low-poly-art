
#include "ComputeShader.hpp"
#include <glad/gl.h>
#include <fstream>
#include <iterator>
#include <stdexcept>

ComputeShader::ComputeShader(const std::string& source)
{
    program = compileShader(source);
}

ComputeShader::~ComputeShader()
{
    glDeleteProgram(program);
}

void ComputeShader::use() const
{
    glUseProgram(program);
}

void ComputeShader::setFloat(const std::string& name, float value) const
{
    int location = glGetUniformLocation(program, name.c_str());
    glUniform1f(location, value);
}

void ComputeShader::setInt(const std::string& name, int value) const
{
    int location = glGetUniformLocation(program, name.c_str());
    glUniform1i(location, value);
}

void ComputeShader::setUnsignedInt(const std::string& name, unsigned int value) const
{
    int location = glGetUniformLocation(program, name.c_str());
    glUniform1ui(location, value);
}

void ComputeShader::setBool(const std::string& name, bool value) const
{
    int location = glGetUniformLocation(program, name.c_str());
    glUniform1i(location, value);
}

unsigned int ComputeShader::compileShader(const std::string &source) const
{
    std::string computeCode;
    std::ifstream vCode;
    vCode.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try  {
        vCode.open(source);
        computeCode.assign(std::istreambuf_iterator<char>(vCode), std::istreambuf_iterator<char>());
        vCode.close();
    }
    catch (const std::ifstream::failure&) {
        throw std::runtime_error("Failed to open compute shader file: " + source);
    }
    unsigned int compute = glCreateShader(GL_COMPUTE_SHADER);
    if (!compute) {
        throw std::runtime_error("Failed to create compute shader");
    }
    unsigned int program = 0;
    try {
        const char* shaderCode = computeCode.c_str();
        glShaderSource(compute, 1, &shaderCode, nullptr);
        glCompileShader(compute);
        checkCompileErrors(compute);

        program = glCreateProgram();
        if (!program) {
            throw std::runtime_error("Failed to create compute shader program");
        }
        glAttachShader(program, compute);
        glLinkProgram(program);
        checkLinkErrors(program);
    }
    catch (...) {
        if (program) {
            glDeleteProgram(program);
        }
        glDeleteShader(compute);
        throw;
    }
    glDeleteShader(compute);
    return program;
}

void ComputeShader::checkCompileErrors(unsigned int shader) const
{
    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        throw std::runtime_error("Compute shader compilation failed: " + std::string(infoLog));
    }
}

void ComputeShader::checkLinkErrors(unsigned int program) const
{
    int success;
    char infoLog[512];
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        throw std::runtime_error("Compute shader program linking failed: " + std::string(infoLog));
    }
}
