#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdbool.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include "shader.h"
#include "core.h"

// compiles shader at *src
int32_t
shader_compile(Shader shader, const char *src)
{
  int32_t success;
  char info_log[512] = {0};

  // compile shader
  glShaderSource(shader, 1, &src, NULL);
  glCompileShader(shader);

  // check and handle errors
  glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
  if(!success){
    glGetShaderInfoLog(shader, 512, NULL, info_log);
    void_log(ERROR, "Shader %d compilation failed: %s\n", shader, info_log);
  }

  return success;
}

// deletes shader and frees memory at *src
void
shader_delete(Shader shader, char *src)
{
  glDeleteShader(shader);
  free((void*)src);
}

// gets a shader program ID
Shader
shader_program_get()
{
  return (Shader)glCreateProgram();
}

// attaches count shaders to shader program prog
void
shader_program_attach(Shader prog, int count, ...)
{
  va_list args;
  uint32_t shader;
  va_start(args, count);
  for(int i = 0; i < count; i++) {
    shader = va_arg(args, uint32_t);
    glAttachShader(prog, shader);
  }
  va_end(args);
}

// links shader and returns link status
int32_t
shader_program_link(Shader prog)
{
  int32_t success;
  char info_log[512] = {0};

  glLinkProgram(prog);

  // TODO: Make logs that print other parameters to this function
  glGetProgramiv(prog, GL_LINK_STATUS, &success);
  if(!success){
    glGetProgramInfoLog(prog, 512, NULL, info_log);
    void_log(ERROR, "Program %d linking failed: %s\n", prog, info_log);
  }

  return success;
}

// here are the functions that are actually available to external contexts

// loads files at vertex and fragment into returned shader id
Shader
shader_load_from_file(const char *vertex, const char *fragment)
{
  // get the program
  Shader shader = shader_program_get();
  // get the vertex and fragment shader ids
  Shader vshader = glCreateShader(GL_VERTEX_SHADER);
  Shader fshader = glCreateShader(GL_FRAGMENT_SHADER);
  // get the source for those shaders and compile them
  char *vsrc = load_source_file(vertex);
  char *fsrc = load_source_file(fragment);
  shader_compile(vshader, vsrc);
  shader_compile(fshader, fsrc);

  // attach the shaders to the program
  shader_program_attach(shader, 2, vshader, fshader);
  shader_program_link(shader);

  // cleanup
  shader_delete(vshader, vsrc);
  shader_delete(fshader, fsrc);

  return shader;
}

// use shader program
void
shader_use(Shader shader)
{
  glUseProgram(shader);
}

// sets bool uniform var in shader
void
shader_set_bool(Shader shader, const char *name, bool val)
{
  glUniform1i(glGetUniformLocation(shader, name), (int)val);
}


// sets int uniform var in shader
void
shader_set_int(Shader shader, const char *name, int val)
{
  glUniform1i(glGetUniformLocation(shader, name), val);
}

// sets float uniform var in shader
void
shader_set_float(Shader shader, const char *name, float val)
{
  glUniform1f(glGetUniformLocation(shader, name), val);
}
