#pragma once

#include <string>

class Shader
{   
public:
    Shader(const char *vertexPath, const char *fragmentPath);
    ~Shader();
    void useShader();
    unsigned int getShaderProgramID();

public:
    void setInt(const std::string &name, int value) const;
    void setFloat(const std::string &name, float value) const;

private:
    unsigned int shaderProgramID;
};