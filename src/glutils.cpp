#include <GL/glew.h>
#include <glutils.hpp>
#include <utils.hpp>

BEGIN_VISUALIZER_NAMESPACE

void CheckGLError(const std::string_view& functionName, const std::string_view& fileName, const int32_t lineNumber)
{
    GLenum err = glGetError();

    while (err != GL_NO_ERROR)
    {
        std::string_view error = "Unknown error";

        switch (err)
        {
        case GL_INVALID_ENUM:
            error = "invalid enum";
            break;
        case GL_INVALID_VALUE:
            error = "invalid value";
            break;
        case GL_INVALID_OPERATION:
            error = "invalid operation";
            break;
        case GL_OUT_OF_MEMORY:
            error = "out of memory";
            break;
        case GL_STACK_UNDERFLOW:
            error = "stack underflow";
            break;
        case GL_STACK_OVERFLOW:
            error = "stack overflow";
            break;
        case GL_INVALID_FRAMEBUFFER_OPERATION:
            error = "invalid framebuffer operation";
            break;
        }

        std::cerr << "Error in file " << fileName << " line " << lineNumber << " when calling " << functionName << ": " << error << '\n';
        err = glGetError();
    }
}

bool CreateProgram(GLuint& shaderProgram, const std::string &vertexFile, const std::string &fragmentFile)
{
    shaderProgram = GL_CALL(glCreateProgram);

    GLuint vertexShader = GL_CALL(glCreateShader, GL_VERTEX_SHADER);
    GLuint fragmentShader = GL_CALL(glCreateShader, GL_FRAGMENT_SHADER);;

    if (!CompileVertexShader(vertexShader, GL_VERTEX_SHADER, vertexFile) // 
        || !CompileVertexShader(fragmentShader, GL_FRAGMENT_SHADER, fragmentFile) // 
        || !LinkShaderProgram(shaderProgram, vertexShader, fragmentShader))
        return false;

    GL_CALL(glDeleteShader, vertexShader);
    GL_CALL(glDeleteShader, fragmentShader);

    return true;
}

bool CompileVertexShader(GLuint& shader, const int shaderType, const std::string& sourcePath)
{
    std::string fileContent;
    LoadFile(sourcePath, fileContent);

    const GLchar* source = fileContent.c_str();

    shader = GL_CALL(glCreateShader, shaderType);

    GL_CALL(glShaderSource, shader, 1, &source, 0);

    GL_CALL(glCompileShader, shader);

    GLint compileError = 0;
    GL_CALL(glGetShaderiv, shader, GL_COMPILE_STATUS, &compileError);
    if (compileError == GL_FALSE)
    {
        GLint logLength = 0;
        GL_CALL(glGetShaderiv, shader, GL_INFO_LOG_LENGTH, &logLength);

        std::vector<GLchar> infoLog(logLength);
        GL_CALL(glGetShaderInfoLog, shader, logLength, &logLength, &infoLog[0]);

        std::cerr << std::string(infoLog.begin(), infoLog.end());
        return false;
    }

    return true;
}

bool LinkShaderProgram(const GLuint& shaderProgram, const GLuint& vertexShader, const GLuint& fragmentShader)
{
    GL_CALL(glAttachShader, shaderProgram, vertexShader);
    GL_CALL(glAttachShader, shaderProgram, fragmentShader);
    GL_CALL(glLinkProgram, shaderProgram);

    GLint linkError = 0;
    GL_CALL(glGetProgramiv, shaderProgram, GL_LINK_STATUS, &linkError);
    if (linkError == GL_FALSE)
    {
        GLint logLength = 0;
        GL_CALL(glGetProgramiv, shaderProgram, GL_INFO_LOG_LENGTH, &logLength);

        std::vector<GLchar> infoLog(logLength);
        GL_CALL(glGetProgramInfoLog, shaderProgram, logLength, &logLength, &infoLog[0]);

        std::cerr << std::string(infoLog.begin(), infoLog.end());
        return false;
    }

    GL_CALL(glDetachShader, shaderProgram, vertexShader);
    GL_CALL(glDetachShader, shaderProgram, fragmentShader);

    return true;
}

END_VISUALIZER_NAMESPACE
