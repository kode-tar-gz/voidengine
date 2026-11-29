#include <stdint.h>
#include <stdbool.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "stb_image.h"

#include "shader.h"
#include "core.h"
#include "texture.h"

#define ASSETS_DIR "../assets/"

int
main()
{
  int w_width  = 800;
  int w_height = 600;
  GLFWwindow *window = init_gl(w_width, w_height, "Void Engine");

  // get our vertex buffer object and vertex array object
  uint32_t VBO, VAO, EBO;
  init_buffers(&VBO, &VAO, &EBO);

  // get vars declared in other files
  extern float mix_f;
  extern bool pink;

  // get our shader
  Shader shader = shader_load_from_file("shaders/vertex.glsl", "shaders/fragment.glsl");
  shader_use(shader);
  gl_check_error();

  // get our texture
  stbi_set_flip_vertically_on_load(true);
  struct Texture tex1 = texture_init(0);
  struct Texture tex2 = texture_init(1);
  texture_load_file(&tex1, ASSETS_DIR"tex.jpg", false);
  texture_load_file(&tex2, ASSETS_DIR"ye.png", true);

  shader_set_int(shader, "tex1", tex1.unit);
  shader_set_int(shader, "tex2", tex2.unit);

  while(!glfwWindowShouldClose(window)){
    texture_use(tex1);
    texture_use(tex2);
    shader_use(shader);

    float current_frame = glfwGetTime();
    shader_set_float(shader, "dt", current_frame);
    shader_set_float(shader, "mix_f", mix_f);

    // rendering
    if(pink)
      render_pink_screen();
    else {
      glClear(GL_COLOR_BUFFER_BIT);
      glClearColor(0, 0, 0, 0);
    }

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);

    // cleanup
    glfwSwapBuffers(window);

    // check and poll events/callbacks
    glfwPollEvents();
    gl_check_error();
  }

  glfwTerminate();
  return 0;
}
