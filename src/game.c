#define SDL_MAIN_USE_CALLBACKS 0
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>

#include "utils.h"

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;
static TTF_Font* font1 = NULL;
static TTF_Font* font2 = NULL;
static TTF_TextEngine* text_engine = NULL;
static TTF_Text* text = NULL;
static SDL_Texture* bg = NULL;
static SDL_Texture* reticle = NULL;
static SDL_Texture* soldier = NULL;

float WINDOW_WIDTH = 1600.0f;
float WINDOW_HEIGHT = 1200.0f;

char* GAME_TITLE = "Shooter Game 🔥";

SDL_AppResult SDL_AppInit([[maybe_unused]] void** appstate,
                          [[maybe_unused]] int argc,
                          [[maybe_unused]] char* argv[]) {
  SDL_SetAppMetadata("Shooter", "1.0", "org.trondal.shooter");
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Kunne ikke initialisere SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_CreateWindowAndRenderer(GAME_TITLE, (int)WINDOW_WIDTH,
                                   (int)WINDOW_HEIGHT, SDL_WINDOW_RESIZABLE,
                                   &window, &renderer)) {
    SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_SetRenderLogicalPresentation(renderer, (int)WINDOW_WIDTH,
                                   (int)WINDOW_HEIGHT,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
  if (!TTF_Init()) {
    SDL_Log("Kunne ikke initiallisere TTF_Init: %s", SDL_GetError());
    TTF_Quit();
    SDL_Quit();
    return SDL_APP_FAILURE;
  }

  // init font file
  char fira_font_path[512];
  char emoji_font_path[512];
  SDL_snprintf(fira_font_path, sizeof fira_font_path,
               "%s../assets/FiraCodeNerdFont-Regular.ttf", SDL_GetBasePath());
  SDL_snprintf(emoji_font_path, sizeof emoji_font_path,
               "%s../assets/NotoEmoji-Regular.ttf", SDL_GetBasePath());
  font1 = TTF_OpenFont(fira_font_path, 32.0f);
  font2 = TTF_OpenFont(emoji_font_path, 32.0f);
  TTF_AddFallbackFont(font1, font2);
  // set text color with empty text

  text_engine = TTF_CreateRendererTextEngine(renderer);

  text = TTF_CreateText(text_engine, font1, "", 0);
  TTF_SetTextColor(text, 239, 67, 0, 255);

  // load backgrund image
  char bgpath[512];
  SDL_snprintf(bgpath, sizeof bgpath, "%s../assets/unsplash.jpg",
               SDL_GetBasePath());
  bg = IMG_LoadTexture(renderer, bgpath);
  if (!bg) {
    SDL_Log("Could not load %s: %s", bgpath, SDL_GetError());
  }

  // load soldier image
  char soldier_path[512];
  SDL_snprintf(soldier_path, sizeof soldier_path, "%s../assets/arab.png",
               SDL_GetBasePath());
  soldier = IMG_LoadTexture(renderer, soldier_path);
  if (!soldier) {
    SDL_Log("Could not load %s: %s", soldier_path, SDL_GetError());
  }

  // load reticle
  char reticle_path[512];
  SDL_snprintf(reticle_path, sizeof reticle_path, "%s../assets/reticle.svg",
               SDL_GetBasePath());
  reticle = IMG_LoadTexture(renderer, reticle_path);
  if (!reticle) {
    SDL_Log("Could not load %s: %s", reticle_path, SDL_GetError());
  }

  SDL_Log("AppInit fungerer");
  return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent([[maybe_unused]] void* appstate, SDL_Event* event) {
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS; /* end the program, reporting success to the OS. */
  }
  return SDL_APP_CONTINUE; /* carry on with the program! */
}

// This function runs once per frame, and is the heart of the program.
SDL_AppResult SDL_AppIterate([[maybe_unused]] void* appstate) {
  /*const double now =
      ((double)SDL_GetTicks()) / 1000.0; // from ms to seconds. */

  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, bg, NULL, NULL);

  // render text
  float center_width =
      get_center_horizontal_text(font1, WINDOW_WIDTH, GAME_TITLE);
  float center_height =
      get_center_vertical_text(font1, WINDOW_HEIGHT, GAME_TITLE);
  TTF_SetTextString(text, GAME_TITLE, 0);
  TTF_DrawRendererText(text, center_width, center_height);

  // Wait 5 seconds

  // show reticle
  float rw, rh;
  SDL_GetTextureSize(reticle, &rw, &rh);
  SDL_FRect reticle_dest = {(WINDOW_WIDTH - rw) / 2.0f,
                            (WINDOW_HEIGHT - rh) / 2.0f, rw, rh};
  SDL_RenderTexture(renderer, reticle, NULL, &reticle_dest);

  float sw, sh;
  SDL_GetTextureSize(soldier, &sw, &sh);
  SDL_FRect soldier_dest = {400.0f, 600.0f, sw, sh};
  SDL_RenderTexture(renderer, soldier, NULL, &soldier_dest);

  /* put the newly-cleared rendering on the screen. */
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE;
}

/* This function runs once at shutdown. */

void SDL_AppQuit(
    [[maybe_unused]] void* appstate,
    [[maybe_unused]] SDL_AppResult
        result) { /* SDL will clean up the window/renderer for us. */
  TTF_CloseFont(font1);
  TTF_CloseFont(font2);
  SDL_DestroyTexture(bg);
  SDL_Log("Quit called on window");
}