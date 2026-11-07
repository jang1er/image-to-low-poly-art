#pragma once

#include <string>
class ComputeShader {
    public:
        unsigned int program;

        ComputeShader(const std::string& programPath);
        ~ComputeShader();

        ComputeShader(const ComputeShader& other) = delete;
        ComputeShader& operator=(const ComputeShader& other) = delete;
        ComputeShader(ComputeShader&& other) = delete;
        ComputeShader& operator=(ComputeShader&& other) = delete;

        void use() const;

        // Utility functions
        void setFloat(const std::string &name, float value) const;
        void setInt(const std::string &name, int value) const;
        void setUnsignedInt(const std::string& name, unsigned int value) const;
        void setBool(const std::string& name, bool value) const;

    private:
        void checkCompileErrors(unsigned int shader) const;
        void checkLinkErrors(unsigned int program) const;
        unsigned int compileShader(const std::string& source) const;

};
