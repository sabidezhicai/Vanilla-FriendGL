#include "Texture/Texture2D.h"
#include "wrapper/checkError.h"
#include "stb_image/stb_image.h"
#include <iostream>

GLenum Texture2D::sTexWrap_S{GL_REPEAT};
GLenum Texture2D::sTexWrap_T{GL_REPEAT};
GLenum Texture2D::sTexMinFilter{GL_LINEAR};
GLenum Texture2D::sTexMagFilter{GL_LINEAR};

GLenum Texture2D::sTexActive{0};
GLuint Texture2D::sTextureID{0};

Texture2D::Texture2D(const char *texturePath, unsigned int texUnit)
{
    GL_CALL(glGenTextures(1, &mTextureID));

    GL_CALL(glActiveTexture(GL_TEXTURE0 + texUnit));
    GL_CALL(glBindTexture(GL_TEXTURE_2D, mTextureID));
    sTextureID = mTextureID;
    mTexUnit = texUnit;
    sTexActive = texUnit;

    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, sTexWrap_S));
    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, sTexWrap_T));
    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, sTexMinFilter));
    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, sTexMagFilter));

    if(sTexWrap_S == GL_CLAMP_TO_BORDER || sTexWrap_T == GL_CLAMP_TO_BORDER)
    {
        float borderColor[] = { 1.0f, 1.0f, 0.0f, 1.0f };
        GL_CALL(glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor));
    }

    int nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(texturePath, &mWidth, &mHeight, &nrChannels, 0);
    if(data)
    {   
        if(nrChannels == 3)
        {
            GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0 ,GL_RGB, mWidth, mHeight, 0, GL_RGB, GL_UNSIGNED_BYTE, data));
        }
        else if(nrChannels == 4)
        {
            GL_CALL(glTexImage2D(GL_TEXTURE_2D, 0 ,GL_RGBA, mWidth, mHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, data));
        }
        GL_CALL(glGenerateMipmap(GL_TEXTURE_2D));
    }
    else
    {
        std::cout << "ERROR::TEXTURE:Empty texture upload!!" << std::endl;
        std::cout << texturePath << std::endl;
    }
    stbi_image_free(data);
}

Texture2D::~Texture2D()
{
    GL_CALL(glDeleteTextures(1,&mTextureID));
}

void Texture2D::setTexAttrib(GLenum texWrapS, GLenum texWrapT, GLenum texMinFilter, GLenum texMagFilter)
{
    texBind();

    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, texWrapS));
    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, texWrapT));
    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, texMinFilter));
    GL_CALL(glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, texMagFilter));

    sTexWrap_S = texWrapS;
    sTexWrap_T = texWrapT;
    sTexMinFilter = texMinFilter;
    sTexMagFilter = texMagFilter;

    if(texWrapS == GL_CLAMP_TO_BORDER || texWrapT == GL_CLAMP_TO_BORDER)
    {
        float borderColor[] = { 1.0f, 1.0f, 0.0f, 1.0f };
        GL_CALL(glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor));
    }
}

void Texture2D::texBind()
{
    if(sTexActive != mTexUnit || sTextureID != mTextureID)
    {
        GL_CALL(glActiveTexture(GL_TEXTURE0 + mTexUnit));
        GL_CALL(glBindTexture(GL_TEXTURE_2D, mTextureID));
        sTexActive = mTexUnit;
        sTextureID = mTextureID;
    }
}