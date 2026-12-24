#include <shader.h>
#include <helpers.h>
#include <stdio.h>
#include <stddef.h>
#include <glad/glad.h>


GLuint shader_compile(const char *src_fpath, GLenum type)
{
        if (!src_fpath) {
                fprintf(stderr, "ERROR: FAILED TO READ SOURCE PATH\n");
                return 0;
        }

        int success;
        char info_log[512];

        GLuint shader = glCreateShader(type);
        const char *src_file = extract_file_contents(src_fpath);
        if (!src_file) {
                fprintf(stderr, "ERROR: FAILED TO READ FILE CONTENT");
                return 0;
        }


        glShaderSource(shader, 1, &src_file, NULL);
        glCompileShader(shader);

        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
        if (!success) {
                glGetShaderInfoLog(shader, sizeof(info_log), NULL, info_log);
                const char *shtype = (type == GL_VERTEX_SHADER) ? "VERTEX" :
                                     (type == GL_FRAGMENT_SHADER) ? "FRAGMENT" : "UNKNOWN";
                fprintf(stderr, "ERROR: %s SHADER COMPILATION FAILURE\n", shtype);

                glDeleteShader(shader);
                return 0;
        }

        return shader;
}

GLuint program_init(GLuint vert, GLuint frag)
{
        if (!vert || !frag) {
                glDeleteShader(vert);
                glDeleteShader(frag);
                return 0;
        }

        GLuint program = glCreateProgram();
        if (!program) {
                glDeleteShader(vert);
                glDeleteShader(frag);
                return 0;
        }
        
        glAttachShader(program, vert);
        glAttachShader(program, frag);
        glLinkProgram(program);
        
        int success;
        char info_log[512];
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success) {
                glGetProgramInfoLog(program, sizeof(info_log), NULL, info_log);
                fprintf(stderr, "ERROR: SHADER PROGRAM LINKING FAILURE -> %s\n", info_log);
                
                glDetachShader(program, vert);
                glDetachShader(program, frag);
                glDeleteShader(vert);
                glDeleteShader(frag);
                glDeleteProgram(program);

                return 0;
        }

        glDetachShader(program, vert);
        glDetachShader(program, frag);
        glDeleteShader(vert);
        glDeleteShader(frag);

        return program;
}
