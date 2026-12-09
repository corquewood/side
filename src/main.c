#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <stdlib.h>


#define SCR_WIDTH 1000
#define SCR_HEIGHT 800


void framebuffer_size_callback(GLFWwindow *wi, int w, int h);
void process_input(GLFWwindow *wi);


const char *vsh_src = "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "void main()\n"
        "{\n"
        "       gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
        "}\0";
        
        const char *fsh_src = "#version 330 core\n"
        "out vec4 FragColor;\n"
        "void main()\n"
        "{\n"
        "       FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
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
        
        
        GLuint vsh = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vsh, 1, &vsh_src, NULL);
        glCompileShader(vsh);
        
        GLuint fsh = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fsh, 1, &fsh_src, NULL);
        glCompileShader(fsh);
        
        GLuint program = glCreateProgram();
        glAttachShader(program, vsh);
        glAttachShader(program, fsh);
        glLinkProgram(program);

        glDeleteShader(vsh);
        glDeleteShader(fsh);


        GLfloat vertices[] = {
                0.5f,  0.5f, 0.0f,  // tr
                0.5f, -0.5f, 0.0f,  // br
               -0.5f, -0.5f, 0.0f,  // bl
               -0.5f,  0.5f, 0.0f,  // tl
        };

        GLuint indices[] = {
                0, 1, 3,
                1, 2, 3,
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
                
                glUseProgram(program);
                glBindVertexArray(VAO);
                //glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
                //glDrawArrays(GL_TRIANGLES, 0, 3);
                
                glfwSwapBuffers(window);
                glfwPollEvents();
        }


        printf("THIS IS GLFW AND GLAD WORKING!\n");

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
