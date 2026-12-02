#include <stdbool.h>
#include <stdint.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include "core.h"
#include "texture.h"

// generates, initalizes and returns a Texture
struct Texture
texture_init(uint8_t unit)
{
  struct Texture tex = {.id = 0, .unit = unit};
  glGenTextures(1, &tex.id);
  return tex;
}

// loads image *filepath, binds and loads into *tex. Returns tex's unit
uint8_t
texture_load_file(struct Texture *tex, const char *filepath, bool alpha)
{
  void_log(LOG, "Texture unit for %s: %d\n", filepath, tex->unit);
  glActiveTexture(GL_TEXTURE0 + tex->unit);
  glBindTexture(GL_TEXTURE_2D, tex->id);

  // set all the filtering and mapping options we want
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

  // get the texture data
  int t_width, t_height, nr_channels;
  uint8_t *t_data = stbi_load(filepath, &t_width, &t_height, &nr_channels, 0);

  // load the texture and its mipmap, use GL_RGBA if alpha == true
  if (t_data) {
    int32_t format = alpha ? GL_RGBA : GL_RGB;
    void_log(LOG, "Alpha for %s: %s, %s\n", filepath, alpha ? "true" : "false", format == GL_RGB ? "GL_RGB" : "GL_RGBA");
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, t_width, t_height, 0, format, GL_UNSIGNED_BYTE, t_data);
    glGenerateMipmap(GL_TEXTURE_2D);
  } else void_log(ERROR, "Failed to load texture file %s.\n", filepath);

  //cleanup
  stbi_image_free(t_data);
  gl_check_error();

  return tex->unit;
}

// bind and activate tex
void
texture_use(struct Texture tex)
{
  glBindTexture(GL_TEXTURE_2D, tex.id);
  glActiveTexture(GL_TEXTURE0 + tex.unit);
}
