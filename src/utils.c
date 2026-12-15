#include <SDL3_ttf/SDL_ttf.h>

float get_center_horizontal_text(TTF_Font* font, int width, char* string) {
  int w = 0, h = 0;

  if (TTF_GetStringSize(font, string, 0, &w, &h)) {
  } else {
    SDL_Log("TTF_GetStringSize failed: %s", SDL_GetError());
  }

  return (float)(width - w) / 2.0f;
}

float get_center_vertical_text(TTF_Font* font, int height, char* string) {
  int w = 0, h = 0;
  if (TTF_GetStringSize(font, string, 0, &w, &h)) {
  } else {
    SDL_Log("TTF_GetStringSize failed: %s", SDL_GetError());
  }
  return (float)(height - h) / 2;
}