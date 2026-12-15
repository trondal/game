#include <SDL3_ttf/SDL_ttf.h>

float get_center_horizontal_text(TTF_Font* font, float width, char* string) {
  int w = 0, h = 0;

  if (TTF_GetStringSize(font, string, 0, &w, &h)) {
  } else {
    SDL_Log("TTF_GetStringSize failed: %s", SDL_GetError());
  }

  return (width - (float)w) / 2.0f;
}

float get_center_vertical_text(TTF_Font* font, float height, char* string) {
  int w = 0, h = 0;
  if (TTF_GetStringSize(font, string, 0, &w, &h)) {
  } else {
    SDL_Log("TTF_GetStringSize failed: %s", SDL_GetError());
  }
  return (height - (float)h) / 2.0f;
}