#include <glad/glad.h>
#include <cstdio>
#include <assert.h>

void checkError(const char* stmt)
{
    GLenum gl_err = glGetError();
    if(gl_err != 0)
    {
        std::fprintf(stderr, "GL error 0x%x returned from '%s'.\n", gl_err, stmt);
        assert(false);
    }
}