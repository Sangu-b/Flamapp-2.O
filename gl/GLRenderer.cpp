#include "GLRenderer.hpp"
#include <android/log.h>

#define TAG "GLRenderer"

///
// Create a shader object, load the shader source string, and compile the shader.
//
GLuint GLRenderer::LoadShader(GLenum type, const char *shaderSrc)
{
    GLuint shader;
    GLint compiled;

    // Create the shader object
    shader = glCreateShader(type);

    if (shader == 0)
    {
        return 0;
    }

    // Load the shader source
    glShaderSource(shader, 1, &shaderSrc, NULL);

    // Compile the shader
    glCompileShader(shader);

    // Check the compile status
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

    if (!compiled)
    {
        GLint infoLen = 0;

        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLen);

        if (infoLen > 1)
        {
            char* infoLog = (char*)malloc(sizeof(char) * infoLen);

            glGetShaderInfoLog(shader, infoLen, NULL, infoLog);
            __android_log_print(ANDROID_LOG_ERROR, TAG, "Error compiling shader:\n%s\n", infoLog);

            free(infoLog);
        }

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

///
// Create a program object, link all compiled shaders, and release unneeded shader objects.
//
GLuint GLRenderer::CreateProgram(const char *vShaderSrc, const char *fShaderSrc)
{
    GLuint vertexShader;
    GLuint fragmentShader;
    GLuint programObject;
    GLint linked;

    // Load the vertex/fragment shaders
    vertexShader = LoadShader(GL_VERTEX_SHADER, vShaderSrc);
    fragmentShader = LoadShader(GL_FRAGMENT_SHADER, fShaderSrc);

    // Create the program object
    programObject = glCreateProgram();

    if (programObject == 0)
    {
        return 0;
    }

    glAttachShader(programObject, vertexShader);
    glAttachShader(programObject, fragmentShader);

    // Link the program
    glLinkProgram(programObject);

    // Check the link status
    glGetProgramiv(programObject, GL_LINK_STATUS, &linked);

    if (!linked)
    {
        GLint infoLen = 0;

        glGetProgramiv(programObject, GL_INFO_LOG_LENGTH, &infoLen);

        if (infoLen > 1)
        {
            char* infoLog = (char*)malloc(sizeof(char) * infoLen);
            glGetProgramInfoLog(programObject, infoLen, NULL, infoLog);
            __android_log_print(ANDROID_LOG_ERROR, TAG, "Error linking program:\n%s\n", infoLog);

            free(infoLog);
        }

        glDeleteProgram(programObject);
        return 0;
    }

    // Free up no longer needed shader resources
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return programObject;
}

GLRenderer::GLRenderer() : mProgramObject(0), mTextureId(0) {
}

GLRenderer::~GLRenderer() {
    if (mProgramObject != 0) {
        glDeleteProgram(mProgramObject);
    }
    if (mTextureId != 0) {
        glDeleteTextures(1, &mTextureId);
    }
}

void GLRenderer::onSurfaceCreated() {
    const char *vShaderStr =
            "attribute vec4 aPosition;\n"
            "attribute vec2 aTexCoord;\n"
            "varying vec2 vTexCoord;\n"
            "void main()\n"
            "{\n"
            "   gl_Position = aPosition;\n"
            "   vTexCoord = aTexCoord;\n"
            "}\n";

    const char *fShaderStr =
            "precision mediump float;\n"
            "varying vec2 vTexCoord;\n"
            "uniform sampler2D sTexture;\n"
            "void main()\n"
            "{\n"
            "   gl_FragColor = texture2D(sTexture, vTexCoord);\n"
            "}\n";

    mProgramObject = CreateProgram(vShaderStr, fShaderStr);

    // Get the attribute locations
    mPositionLoc = glGetAttribLocation(mProgramObject, "aPosition");
    mTexCoordLoc = glGetAttribLocation(mProgramObject, "aTexCoord");

    // Get the sampler location
    mSamplerLoc = glGetUniformLocation(mProgramObject, "sTexture");

    // Generate a texture ID
    glGenTextures(1, &mTextureId);
    glBindTexture(GL_TEXTURE_2D, mTextureId);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
}

void GLRenderer::onSurfaceChanged(int width, int height) {
    glViewport(0, 0, width, height);
}

void GLRenderer::onDrawFrame() {
    GLfloat vVertices[] = {
            -1.0f,  1.0f, 0.0f,  // Top-left
            -1.0f, -1.0f, 0.0f,  // Bottom-left
            1.0f, -1.0f, 0.0f,  // Bottom-right
            1.0f,  1.0f, 0.0f   // Top-right
    };

    GLfloat vTexCoords[] = {
            0.0f, 0.0f, // Top-left
            0.0f, 1.0f, // Bottom-left
            1.0f, 1.0f, // Bottom-right
            1.0f, 0.0f  // Top-right
    };

    GLushort indices[] = { 0, 1, 2, 0, 2, 3 };

    // Set the viewport
    glClear(GL_COLOR_BUFFER_BIT);

    // Use the program object
    glUseProgram(mProgramObject);

    // Load the vertex position
    glVertexAttribPointer(mPositionLoc, 3, GL_FLOAT, GL_FALSE, 0, vVertices);
    glEnableVertexAttribArray(mPositionLoc);

    // Load the texture coordinate
    glVertexAttribPointer(mTexCoordLoc, 2, GL_FLOAT, GL_FALSE, 0, vTexCoords);
    glEnableVertexAttribArray(mTexCoordLoc);

    // Bind the texture
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, mTextureId);

    // Set the sampler texture unit to 0
    glUniform1i(mSamplerLoc, 0);

    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, indices);
}

void GLRenderer::updateTexture(int width, int height, const void* data) {
    if (mTextureId == 0) {
        glGenTextures(1, &mTextureId);
        glBindTexture(GL_TEXTURE_2D, mTextureId);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    }
    glBindTexture(GL_TEXTURE_2D, mTextureId);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_LUMINANCE, width, height, 0, GL_LUMINANCE, GL_UNSIGNED_BYTE, data);
}
