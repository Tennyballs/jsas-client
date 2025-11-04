#pragma once
#include <GLES3/gl3.h>
#include <stdio.h>
#include <stdlib.h>


char *helper_read_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    char *data;
    long file_size;

    if (f == NULL)
    {
        printf("Error reading file! %s\n", path);
        return NULL;
    }

    fseek(f, 0, SEEK_END);
    file_size = ftell(f);

    if (file_size == -1) {
        printf("Error getting file size for %s\n", path);
        fclose(f);
        return NULL;
    }

    data = (char *)malloc(sizeof(char) * (file_size + 1)); 

    if (data == NULL) {
        printf("Memory allocation failed for %s\n", path);
        fclose(f);
        return NULL;
    }

    fseek(f, 0, SEEK_SET);

    size_t bytes_read = fread(data, 1, file_size, f);

    if (bytes_read != file_size) {
        printf("Error reading file content fully for %s\n", path);
        free(data);
        fclose(f);
        return NULL;
    }

    data[file_size] = '\0';

    fclose(f);

    return data;
}

GLuint helper_new_shader(GLenum shaderType, const char *source)
{
    GLuint shader = glCreateShader(shaderType);
    char *data = helper_read_file(source);

    const GLchar* sources[] = { data };

    glShaderSource(shader, 1, sources, NULL);
    glCompileShader(shader);

    free(data);

    GLint compiled;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (compiled == GL_FALSE)
    {
        printf("Error with compiling shader %s!!!\n", source);

        // Optional: Retrieve and print the shader log for debugging
        GLint logLength;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);
        if (logLength > 0) {
            char *log = (char *)malloc(logLength);
            glGetShaderInfoLog(shader, logLength, NULL, log);
            printf("Shader compilation log:\n%s\n", log);
            free(log);
        }

        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

GLuint create_shader_program(const char *vertPath, const char *fragPath)
{
    GLuint program, vertexShader, fragmentShader;
    vertexShader = helper_new_shader(GL_VERTEX_SHADER, vertPath);
    fragmentShader = helper_new_shader(GL_FRAGMENT_SHADER, fragPath);
    program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    GLint isLinked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, (int *)&isLinked);
    if (isLinked == GL_FALSE)
    {
        GLint maxLength = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &maxLength);

        // The maxLength includes the NULL character
        char* infoLog = (char*)malloc(maxLength);
        glGetProgramInfoLog(program, maxLength, &maxLength, infoLog);

        printf("Error linking shader program:\n%s\n", infoLog);

        // Delete the program if linking failed
        glDeleteProgram(program);
        free(infoLog);

        return 0;
    }
    glDetachShader(program, vertexShader);
    glDetachShader(program, fragmentShader);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}