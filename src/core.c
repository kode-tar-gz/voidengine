#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <assert.h>
#include <stdbool.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "core.h"

// rectangle
const float r_vertices[] = {
  // first triangle     // vertex color    // tex coords
  0.5f,  0.5f, 0.0f,   1.0f, 0.0f, 0.0f,   1.0f, 1.0f,
  0.5f, -0.5f, 0.0f,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f,
 -0.5f, -0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f,
 -0.5f,  0.5f, 0.0f,   0.0f, 0.5f, 0.5f,   0.0f, 1.0f,
};

const uint32_t r_indices[] = {
  0, 1, 3, // first triangle
  1, 2, 3 // second triangle
};

// triangle
const float t_vertices[] = {
  // vertex position     // vertex color      // tex coords
   0.0f,  0.5f, 0.0f,    1.0f,  0.0f, 0.0f,   0.5f, 1.0f,
   0.5f, -0.5f, 0.0f,	 0.0f,  1.0f, 0.0f,   1.0f, 0.0f,
  -0.5f, -0.5f, 0.0f,	 0.0f,  0.0f, 1.0f,   0.0f, 0.0f,
};

const uint32_t t_indices[] = {
  0, 1, 2,
};

static bool wireframe = false;
bool pink = false;
float mix_f = 0.5f;

void
framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    // TEMPORARY. Just silencing the pesky 'unused parameter' compiler warning
    glfwGetWindowMonitor(window);
}

void
error_callback(int error, const char* description)
{
  void_log(ERROR, "%d : %s\n", error, description);
}

void
key_callback(GLFWwindow *window, int key, int scancode, int action, int mods)
{
  if(key == GLFW_KEY_Q && action == GLFW_PRESS){
    glfwSetWindowShouldClose(window, true);
  }

  if(key == GLFW_KEY_W && action == GLFW_PRESS){
    wireframe = wireframe == false ? true : false;
    if(wireframe) glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    else glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
  }

  if(key == GLFW_KEY_P && action == GLFW_PRESS){
    pink = pink == false ? true : false;
  }

  if(key == GLFW_KEY_UP && (action == GLFW_PRESS || action == GLFW_REPEAT)){
    mix_f += 0.01f;
  }

  if(key == GLFW_KEY_DOWN && (action == GLFW_PRESS || action == GLFW_REPEAT)){
    mix_f -= 0.01f;
  }
}

GLFWwindow *
init_gl(int w, int h, const char *title)
{
  // initialize GLFW
  glfwInit();
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
  glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

  // create the window
  GLFWwindow *window = glfwCreateWindow(w, h, title, NULL, NULL);
  if (!window){
    void_log(ERROR, "Failed to create window.\n");
    glfwTerminate();
  }
  glfwMakeContextCurrent(window);

  // set callbacks
  glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
  glfwSetErrorCallback(error_callback);
  glfwSetKeyCallback(window, key_callback);
  glfwSwapInterval(1);

  // initialize GLAD
  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
    void_log(ERROR, "Failed to initalize GLAD.\n");
    glfwTerminate();
  }

  // Apple's Retina display scaling fucks up the viewport
  #ifdef __APPLE__
  int pw, ph;
  glfwGetFramebufferSize(window, &pw, &ph);
  glViewport(0, 0, pw, ph);
  #else
  glViewport(0, 0, w, h);
  #endif

  #ifdef VOID_LOG
  // before returning, get some logs that might be useful
  int n_attr;
  glGetIntegerv(GL_MAX_VERTEX_ATTRIBS, &n_attr);
  const unsigned char *vendor = glGetString(GL_VENDOR);
  const unsigned char *renderer = glGetString(GL_RENDERER);
  const unsigned char *version = glGetString(GL_VERSION);
  const unsigned char *shading_language_version = glGetString(GL_SHADING_LANGUAGE_VERSION);

  void_log(LOG, "GPU Vendor: %s\n", vendor);
  void_log(LOG, "Renderer: %s\n", renderer);
  void_log(LOG, "OpenGL Version: %s\n", version);
  void_log(LOG, "Shading Language Version: %s\n", shading_language_version);
  void_log(LOG, "Maximum number of vertex attributes: %d\n", n_attr);
  #endif

  return window;
}

void
init_buffers(uint32_t *VBO, uint32_t *VAO, uint32_t *EBO)
{
  // generate buffers
  glGenVertexArrays(1, VAO);
  glGenBuffers(1, EBO);
  glGenBuffers(1, VBO);

  // bind buffers
  glBindVertexArray(*VAO);
  glBindBuffer(GL_ARRAY_BUFFER, *VBO);
  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *EBO);

  // copy data into buffers
  glBufferData(GL_ARRAY_BUFFER, sizeof(r_vertices), r_vertices, GL_STATIC_DRAW);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(r_indices), r_indices, GL_STATIC_DRAW);

  // set the vertex attribute configuration
  uint32_t pos_index = 0;
  uint32_t col_index = 1;
  uint32_t tex_index = 2;
  int32_t  size      = 4;
  size_t   stride    = 8 * sizeof(float);
  glVertexAttribPointer(pos_index, size, GL_FLOAT, GL_FALSE, stride, (void*)0);
  glEnableVertexAttribArray(pos_index);
  glVertexAttribPointer(col_index, size, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(col_index);
  glVertexAttribPointer(tex_index, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
  glEnableVertexAttribArray(tex_index);
}

void
void_log(Log_level lvl, const char *str, ...){
  char format[512];
  char *level;
  switch(lvl){
    case INFO:    level = "[INFO] %s"; break;
    case LOG:     level = "[LOG] %s"; break;
    case WARNING: level = "[WARNING] %s"; break;
    case ERROR:   level = "[ERROR] %s"; break;
  }
  snprintf(format, sizeof(format), level, str);

  va_list ap;
  va_start(ap, str);
  vfprintf(lvl == ERROR ? stderr : stdout,
	   format, ap);
  va_end(ap);
}

void
render_pink_screen()
{
  // pseudo delta-time; it's not actually delta-time but it'll work for this
  static GLclampf dt = 0.0f;
  static bool ascending = true;

  glClear(GL_COLOR_BUFFER_BIT);

  glClearColor(dt*2, dt, dt*2, dt);
  if(dt <= 1.0f && ascending == true){
    dt += 1.0f/256.0f;
  } else {
    dt -= 1.0f/256.0f;
    ascending = false;
  }
  if(dt <= 0.0f) ascending = true;
}

// the returned pointer is allocated on the heap, must be freed by caller!!!
char *
load_source_file(const char *filepath)
{
  FILE *src_fd;
  if ((src_fd = fopen(filepath, "r")) == NULL){
    perror(filepath);
    exit(1);
  }

  fseek(src_fd, 0, SEEK_END);
  size_t fsize = ftell(src_fd);
  assert(fsize > 0);

  char *src = (char*)malloc(fsize + 1);
  fseek(src_fd, 0, SEEK_SET);
  if(fread(src, 1, fsize, src_fd) < fsize){
    perror(filepath);
    exit(1);
  }

  src[fsize] = '\0';
  void_log(INFO, "Loaded %s (%zu bytes) successfully :3\n", filepath, fsize);

  fclose(src_fd);
  return src;
}
