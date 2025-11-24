#ifndef FLAMAPP_GLRENDERER_HPP
#define FLAMAPP_GLRENDERER_HPP

#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>

class GLRenderer {
public:
    GLRenderer();
    ~GLRenderer();

    void onSurfaceCreated();
    void onSurfaceChanged(int width, int height);
    void onDrawFrame();
    void updateTexture(int width, int height, const void* data);

private:
    GLuint mProgramObject;
    GLuint mTextureId;
    GLint mSamplerLoc;
    GLint mPositionLoc;
    GLint mTexCoordLoc;

    GLuint LoadShader(GLenum type, const char *shaderSrc);
    GLuint CreateProgram(const char *vShaderSrc, const char *fShaderSrc);
};

#endif //FLAMAPP_GLRENDERER_HPP
