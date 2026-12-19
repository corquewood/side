#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <qmath.h>
#include <stdio.h>
#include <stdlib.h>


#define SCR_WIDTH 1000
#define SCR_HEIGHT 800


void framebuffer_size_callback(GLFWwindow *wi, int w, int h);
void process_input(GLFWwindow *wi);


const char *vsh_src = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "uniform mat4 u_model;\n"
        "void main()\n"
        "{\n"
        "       gl_Position = u_model * vec4(aPos, 1.0f);\n"
        "}\0";
        
        const char *fsh_src = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "       FragColor = vec4(0.25f, 0.0f, 1.0f, 1.0f);\n"
        "}\n\0";
        
        
int main()
{
        glfwInit();
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

        
        GLFWwindow *window = glfwCreateWindow(
                SCR_WIDTH, SCR_HEIGHT,
                "Quake?",
                NULL, NULL
        );
        if (!window) {
                perror("glfwCreateWindow");
                glfwTerminate();
                return EXIT_FAILURE;
        }
        
        glfwMakeContextCurrent(window);
        glfwSwapInterval(0);   // turn off vsync
        if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
                perror("gladLoadGLLoader");
                return EXIT_FAILURE;
        }
        glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
        
        int success;
        char info_log[512];

        GLuint vsh = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vsh, 1, &vsh_src, NULL);
        glCompileShader(vsh);
        glGetShaderiv(vsh, GL_COMPILE_STATUS, &success);
        if (!success) {
                glGetShaderInfoLog(vsh, 512, NULL, info_log);
                fprintf(stderr, "ERROR: VERTEX SHADER COMPILATION FAILURE\n");
        }

        GLuint fsh = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fsh, 1, &fsh_src, NULL);
        glCompileShader(fsh);
        glGetShaderiv(fsh, GL_COMPILE_STATUS, &success);
        if (!success) {
                glGetShaderInfoLog(fsh, 512, NULL, info_log);
                fprintf(stderr, "ERROR: FRAGMENT SHADER COMPILATION FAILURE\n");
        }
        
        GLuint program = glCreateProgram();
        glAttachShader(program, vsh);
        glAttachShader(program, fsh);
        glLinkProgram(program);
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (!success) {
                glGetProgramInfoLog(program, 512, NULL, info_log);
                fprintf(stderr, "ERROR: SHADER PROGRAM LINKING FAILURE");
        }

        glDeleteShader(vsh);
        glDeleteShader(fsh);

        GLuint uniform_loc = glGetUniformLocation(program, "u_model");
        if (uniform_loc == -1) fprintf(stderr, "uniform_loc not found\n");

        GLfloat vertices[] = {
                // front
                -0.5f, -0.5f, +0.5f, // bl
                +0.5f, -0.5f, +0.5f, // br
                +0.5f, +0.5f, +0.5f, // tr
                -0.5f, +0.5f, +0.5f, // tl
                
                // back
                -0.5f, -0.5f, -0.5f, // bl
                +0.5f, -0.5f, -0.5f, // br
                +0.5f, +0.5f, -0.5f, // tr
                -0.5f, +0.5f, -0.5f, // tl

                // bottom
                // bl
                // br
                // tr
                // tl

                // right
                // bl
                // br
                // tr
                // tl

                // top
                // bl
                // br
                // tr
                // tl

                // left
                // bl
                // br
                // tr
                // tl
        };

        GLuint indices[] = {
                0, 1, 2, 0, 2, 3, // front
                4, 6, 5, 4, 7, 6  // back
        };
        

        GLuint VBO, VAO, EBO;
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);
        glGenVertexArrays(1, &VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBindVertexArray(VAO);
        
        glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3*sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);


        double prev_time = glfwGetTime();
        int nframes = 0;
        while (!glfwWindowShouldClose(window)) {
                process_input(window);
                

                double curr_time = glfwGetTime();
                nframes++;

                if (curr_time - prev_time >= 1.0) {
                        double fps = ((double)nframes) / (curr_time - prev_time);

                        char title[32];
                        snprintf(title, sizeof(title), "Quake? %.0f, %.3f", fps, 1000.0 / fps);

                        glfwSetWindowTitle(window, title);
                        nframes = 0;
                        prev_time = curr_time;
                }


                glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
                glClear(GL_COLOR_BUFFER_BIT);

                struct qmmat4 rotation_matrix = qmmat4_rotatez(glfwGetTime() * 90);
                
                glUseProgram(program);
                glBindVertexArray(VAO);
                //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                //glUniformMatrix4fv(uniform_loc, 1, GL_FALSE, rotation_matrix.elem);
                glDrawElements(GL_TRIANGLES, 12, GL_UNSIGNED_INT, 0);
                //glDrawArrays(GL_TRIANGLES, 0, 3);
                
                glfwSwapBuffers(window);
                glfwPollEvents();
        }


        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteProgram(program);

        glfwTerminate();
        return EXIT_SUCCESS;
}


void framebuffer_size_callback(GLFWwindow *wi, int w, int h)
{
        glViewport(0, 0, w, h);
}

void process_input(GLFWwindow *wi)
{
        if (glfwGetKey(wi, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
                glfwSetWindowShouldClose(wi, 1);
        }
}
