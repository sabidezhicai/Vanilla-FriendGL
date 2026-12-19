#pragma once

#include <glad/glad.h>

class Texture2D
{
public:
    Texture2D(const char* texturePath,unsigned int texUnit);
    ~Texture2D();

    Texture2D(const Texture2D& other) = delete;
    Texture2D& operator=(const Texture2D& other) = delete;

    void setTexAttrib(GLenum texWrapS,GLenum texWrapT,GLenum texMinFilter,GLenum texMagFilter);

private:
    GLuint mTextureID;
    unsigned int mTexUnit{0};
    int mWidth{0};
    int mHeight{0};

    void texBind();

private:
    static GLenum sTexWrap_S;
    static GLenum sTexWrap_T;
    static GLenum sTexMinFilter;
    static GLenum sTexMagFilter;

    static GLenum sTexActive;
    static GLuint sTextureID;
};