#ifndef SHADER_H
#define SHADER_H

#include <glad/glad.h>

GLuint shader_compile(const char *src_file, GLenum type);
GLuint program_init(GLuint vert, GLuint frag);


#endif /* SHADER_H */