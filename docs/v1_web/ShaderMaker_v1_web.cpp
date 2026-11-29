#include <GLES3/gl3.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <string>
#include "ShaderMaker.h"

static std::string adaptShaderForWebGL(const char* source)
{
    if (!source) return "";
    std::string s(source);
    size_t pos = s.find("#version 330");
    if (pos != std::string::npos)
    {
        size_t endLine = s.find('\n', pos);
        if (endLine != std::string::npos)
        {
            s.replace(pos, endLine - pos + 1, "#version 300 es\nprecision highp float;\nprecision highp int;\n");
        }
    }
    return s;
}

char* ShaderMaker::readShaderSource(const char* shaderFile)
{
    FILE* fp = fopen(shaderFile, "rb");
    if (!fp)
    {
        std::cerr << "[ERRORE] Impossibile aprire il file shader: " << shaderFile << std::endl;
        return nullptr;
    }
    fseek(fp, 0L, SEEK_END);
    long size = ftell(fp);
    fseek(fp, 0L, SEEK_SET);
    char* buf = new char[size + 1];
    fread(buf, 1, size, fp);
    buf[size] = '\0';
    fclose(fp);
    return buf;
}

GLuint ShaderMaker::createProgram(const char* vertexfilename, const char* fragmentfilename)
{
    int success;
    char infoLog[512];

    char* vertexSource = readShaderSource(vertexfilename);
    if (!vertexSource) return 0;

    GLuint vertexShaderId = glCreateShader(GL_VERTEX_SHADER);
    std::string webglVert = adaptShaderForWebGL(vertexSource);
    const char* vSrc = webglVert.c_str();
    glShaderSource(vertexShaderId, 1, &vSrc, nullptr);
    glCompileShader(vertexShaderId);
    delete[] vertexSource;

    glGetShaderiv(vertexShaderId, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShaderId, 512, nullptr, infoLog);
        std::cerr << "[ERRORE] Vertex Shader (" << vertexfilename << "):\n" << infoLog << std::endl;
        glDeleteShader(vertexShaderId);
        return 0;
    }

    char* fragmentSource = readShaderSource(fragmentfilename);
    if (!fragmentSource)
    {
        glDeleteShader(vertexShaderId);
        return 0;
    }

    GLuint fragmentShaderId = glCreateShader(GL_FRAGMENT_SHADER);
    std::string webglFrag = adaptShaderForWebGL(fragmentSource);
    const char* fSrc = webglFrag.c_str();
    glShaderSource(fragmentShaderId, 1, &fSrc, nullptr);
    glCompileShader(fragmentShaderId);
    delete[] fragmentSource;

    glGetShaderiv(fragmentShaderId, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShaderId, 512, nullptr, infoLog);
        std::cerr << "[ERRORE] Fragment Shader (" << fragmentfilename << "):\n" << infoLog << std::endl;
        glDeleteShader(vertexShaderId);
        glDeleteShader(fragmentShaderId);
        return 0;
    }

    GLuint programId = glCreateProgram();
    glAttachShader(programId, vertexShaderId);
    glAttachShader(programId, fragmentShaderId);
    glLinkProgram(programId);

    glGetProgramiv(programId, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(programId, 512, nullptr, infoLog);
        std::cerr << "[ERRORE] Linking Shader Program:\n" << infoLog << std::endl;
        glDeleteProgram(programId);
        glDeleteShader(vertexShaderId);
        glDeleteShader(fragmentShaderId);
        return 0;
    }

    glDeleteShader(vertexShaderId);
    glDeleteShader(fragmentShaderId);
    return programId;
}
