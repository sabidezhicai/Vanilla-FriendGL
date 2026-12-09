#include <glad/glad.h>
#include "Shader/Shader.h"
#include "wrapper/checkError.h"
#include <fstream>
#include <sstream>
#include <iostream>

Shader::Shader(const char *vertexPath, const char *fragmentPath)
{
    std::string vertexCode, fragmentCode;
    std::ifstream vShaderFile, fShaderFile;
    vShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    fShaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
    try
    {
        vShaderFile.open(vertexPath);
        fShaderFile.open(fragmentPath);
        std::stringstream vShaderStream, fShaderStream;

        vShaderStream << vShaderFile.rdbuf();
        fShaderStream << fShaderFile.rdbuf();

        vShaderFile.close();
        fShaderFile.close();

        vertexCode = vShaderStream.str();
        fragmentCode = fShaderStream.str();
    }
    catch(std::ifstream::failure e)
    {
        std::cout << "ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ" << std::endl;
    }

    const char *vShaderSource = vertexCode.c_str();
    const char *fShaderSource = fragmentCode.c_str();

    unsigned int vShader, fShader;
    vShader = glCreateShader(GL_VERTEX_SHADER);
    fShader = glCreateShader(GL_FRAGMENT_SHADER);

    GL_CALL(glShaderSource(vShader, 1, &vShaderSource, NULL));
    GL_CALL(glShaderSource(fShader, 1, &fShaderSource, NULL));

    int success;
    char infoLog[512];

    glCompileShader(vShader);
    GL_CALL(glGetShaderiv(vShader, GL_COMPILE_STATUS, &success));
    if(!success)
    {
        GL_CALL(glGetShaderInfoLog(vShader, 512, NULL, infoLog));
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    glCompileShader(fShader);
    GL_CALL(glGetShaderiv(fShader, GL_COMPILE_STATUS, &success));
    if(!success)
    {
        GL_CALL(glGetShaderInfoLog(fShader, 512, NULL, infoLog));
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    shaderProgramID = glCreateProgram();
    GL_CALL(glAttachShader(shaderProgramID, vShader));
    GL_CALL(glAttachShader(shaderProgramID, fShader));
    glLinkProgram(shaderProgramID);
    GL_CALL(glGetProgramiv(shaderProgramID, GL_LINK_STATUS, &success));
    if(!success)
    {
        GL_CALL(glGetProgramInfoLog(shaderProgramID, 512, NULL, infoLog));
        std::cout << "ERROR::PROGRAM::LINKED_FAILED\n" << infoLog << std::endl;
    }

    GL_CALL(glDeleteShader(vShader));
    GL_CALL(glDeleteShader(fShader));
}

Shader::~Shader()
{
    GL_CALL(glDeleteProgram(shaderProgramID));
}

void Shader::useShader()
{
    GL_CALL(glUseProgram(shaderProgramID));
}

unsigned int Shader::getShaderProgramID()
{
    return shaderProgramID;
}

void Shader::setInt(const std::string &name, int value) const
{
    GL_CALL(glUniform1i(glGetUniformLocation(shaderProgramID, name.c_str()), value));
}
void Shader::setFloat(const std::string &name, float value) const
{
    GL_CALL(glUniform1f(glGetUniformLocation(shaderProgramID, name.c_str()), value));
}