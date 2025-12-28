#include "../include/render.h"
#include "../lib/glad/include/glad/gl.h"
#include "../lib/glfw/include/GLFW/glfw3.h"
#include <math.h>
#include <stdio.h>
#include <unistd.h>

GLuint vao;       // Vertex Array Object
GLuint vbo;       // Vertex Buffer Object
GLuint idx;       // Index Buffer Object
GLuint tex;       // Texture
GLuint program;   // Shader program
int width = 480;  // Width of window in pixels
int height = 380; // Height of window in pixels

static const char *vertex_shader_text =
    "#version 330 core\n"
    "layout (location = 0) in vec3 aPos;"
    "void main() \n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
    "}\n\0";

static const char *fragment_shader_text =
    "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main() \n"
    "{\n"
    "   FragColor = vec4(0.0f, 0.0f, 0.0f, 0.0f);\n"
    "}\n\0";

// exit codes
// 0: all good
// 1: init failed
// 2: window creation failed
// 3:
int main() {

  // Initialize GLFW library.
  if (!glfwInit()) {
    return 1;
    // Initialization failed
  }

  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

  GLfloat vertices[] = {-0.5f, -0.5f * (float_t)(sqrt(3)) / 3,    0.0f,
                        0.5f,  -0.5f * (float_t)(sqrt(3)) / 3,    0.0f,
                        0.0f,  0.5f * (float_t)(sqrt(3)) * 2 / 3, 0.0f};

  // Create a window.
  GLFWwindow *window =
      glfwCreateWindow(width, height, "Groundapples", NULL, NULL);
  if (window == NULL) {
    return 2;
  }
  // Set current OpenGL context to window.
  glfwMakeContextCurrent(window);

  gladLoadGL(glfwGetProcAddress);

  glViewport(0, 0, width, height);

  /* START: SHADERS*/

  // fetch reference value to shader in OpenGL
  GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertex_shader_text, NULL);
  glCompileShader(vertexShader);

  // fetch reference value to shader in OpenGL
  GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragment_shader_text, NULL);
  glCompileShader(fragmentShader);

  GLuint shaderProgram = glCreateProgram();

  // adds shaders to program
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);

  // link to OpenGL program (context?)
  glLinkProgram(shaderProgram);

  // delete shaders as they are now in the program;
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);
  /* END: SHADERS*/

  int x = 1;
  int y = 4;
  GLuint VAO, VBO;

  /* generate */
  // 1 means amount of objects?
  // IMPORTANT!! vao should be generated before vbo
  glGenVertexArrays(1, &VAO);
  // 1 means amount of objects?
  glGenBuffers(1, &VBO);

  /* bind */
  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);

  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);

  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float_t),
                        (void *)0);

  glEnableVertexAttribArray(0);

  glBindBuffer(GL_ARRAY_BUFFER, 0);
  glBindVertexArray(0);

  // specify background
  glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  glfwSwapBuffers(window);

  while (!glfwWindowShouldClose(window)) {
    vertices[x] += 0.01f;
    if (vertices[x] > 1.0) {
      vertices[x] = -1;
    }

    vertices[y] += 0.01f;
    if (vertices[y] > 1.0) {
      vertices[y] = -1;
    }

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_DYNAMIC_DRAW);
    glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    glDrawArrays(GL_TRIANGLES, 0, 3);
    glfwSwapBuffers(window);

    glfwPollEvents(); // should process events(?)
  }

  /* CLEAN UP */
  glDeleteVertexArrays(1, &VAO);
  glDeleteBuffers(1, &VBO);
  glDeleteProgram(shaderProgram);

  glfwDestroyWindow(window);
  glfwTerminate();
  return 0;
}
