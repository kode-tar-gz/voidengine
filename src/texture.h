#ifndef TEXTURE_H
#define TEXTURE_H

#include <stdint.h>
#include <stdbool.h>

struct Texture {
  uint32_t id;
  uint8_t unit;
};

uint8_t
texture_load_file(struct Texture *tex, const char *filepath, bool alpha);

struct Texture
texture_init(uint8_t unit);

void
texture_use(struct Texture tex);

#endif
