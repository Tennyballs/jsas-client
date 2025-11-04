#ifndef OBJECT_H
#define OBJECT_H

#include <stddef.h>
#include <GLES3/gl3.h>

typedef struct {
    GLuint VAO;
    GLuint positionVBO;
    GLuint EBO;
    GLsizei vertexCount;

    GLuint shaderProgram;
    GLuint transformUniformLocation;
    GLuint colorUniformLocation;

    float position[2];
    float rotation;
    float scale[2];
} Object;

static inline void Object_Init(Object *obj, const float *positions, GLsizei num_vertices)
{
    obj->vertexCount = num_vertices;

    size_t pos_size = num_vertices * 2 * sizeof(float);

    glGenVertexArrays(1, &obj->VAO);
    glBindVertexArray(obj->VAO);

    glGenBuffers(1, &obj->positionVBO);
    glBindBuffer(GL_ARRAY_BUFFER, obj->positionVBO);
    glBufferData(GL_ARRAY_BUFFER, pos_size, positions, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    obj->EBO = 0;
    obj->shaderProgram = 0;
    obj->transformUniformLocation = 0;
    obj->colorUniformLocation = 0;
    obj->position[0] = obj->position[1] = 0.0f;
    obj->rotation = 0.0f;
    obj->scale[0] = obj->scale[1] = 1.0f;
}

static inline void Object_Draw(const Object *obj)
{
    glUseProgram(obj->shaderProgram);
    glBindVertexArray(obj->VAO);

    glDrawArrays(GL_TRIANGLE_STRIP, 0, obj->vertexCount);

    glBindVertexArray(0);
}

#endif//OBJECT_H