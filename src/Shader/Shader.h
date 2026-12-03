#pragma once

class Shader
{   
public:
    Shader(const char *vertexPath, const char *fragmentPath);
    ~Shader();
    void useShader();
    unsigned int getShaderProgramID();
private:
    unsigned int shaderProgramID;
};