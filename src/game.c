#define SDL_MAIN_USE_CALLBACKS 0
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>

#include "utils.h"

#define SDL_FLAGS SDL_INIT_VIDEO

struct Game {
  SDL_Window* window;
  SDL_Renderer* renderer;
};

static struct Game game = {0};

static TTF_Font* font1 = NULL;
static TTF_Font* font2 = NULL;
static TTF_TextEngine* text_engine = NULL;
static TTF_Text* text = NULL;
static SDL_Texture* bg_texture = NULL;
static SDL_Texture* reticle_texture = NULL;
static SDL_Texture* soldier_texture = NULL;

int WINDOW_WIDTH = 1600;
int WINDOW_HEIGHT = 1200;

char* GAME_TITLE = "Shooter Game";

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
  (void)appstate;
  (void)argc;
  (void)argv;
  SDL_SetAppMetadata("Shooter", "1.0", "org.trondal.shooter");
  if (!SDL_Init(SDL_FLAGS)) {
    SDL_Log("Kunne ikke initialisere SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  game.window = SDL_CreateWindow(GAME_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
  if (!game.window) {
    SDL_Log("Couldn't create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // load window icon
  char icon_path[512];
  SDL_snprintf(icon_path, sizeof icon_path, "%s../assets/c-logo.png",
               SDL_GetBasePath());
  SDL_Surface* icon_surface = IMG_Load(icon_path);
  if (!icon_surface) {
    SDL_Log("Error loading Surface: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_SetWindowIcon(game.window, icon_surface)) {
    SDL_Log("Error loading icon surface: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  game.renderer = SDL_CreateRenderer(game.window, NULL);
  if (!game.renderer) {
    SDL_Log("Couldn't create window: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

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

  text_engine = TTF_CreateRendererTextEngine(game.renderer);

  text = TTF_CreateText(text_engine, font1, "", 0);
  TTF_SetTextColor(text, 239, 67, 0, 255);

  // load backgrund image
  char bgpath[512];
  SDL_snprintf(bgpath, sizeof bgpath, "%s../assets/unsplash.jpg",
               SDL_GetBasePath());
  bg_texture = IMG_LoadTexture(game.renderer, bgpath);
  if (!bg_texture) {
    SDL_Log("Could not load %s: %s", bgpath, SDL_GetError());
  }

  // load soldier image
  char soldier_path[512];
  SDL_snprintf(soldier_path, sizeof soldier_path, "%s../assets/terrorist.png",
               SDL_GetBasePath());
  soldier_texture = IMG_LoadTexture(game.renderer, soldier_path);
  if (!soldier_texture) {
    SDL_Log("Could not load %s: %s", soldier_path, SDL_GetError());
  }

  // load reticle
  char reticle_path[512];
  SDL_snprintf(reticle_path, sizeof reticle_path, "%s../assets/reticle.svg",
               SDL_GetBasePath());
  reticle_texture = IMG_LoadTexture(game.renderer, reticle_path);
  if (!reticle_texture) {
    SDL_Log("Could not load %s: %s", reticle_path, SDL_GetError());
  }

  SDL_Log("AppInit fungerer");
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
  (void)appstate;
  (void)event;
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS;
  }
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void* appstate) {
  (void)appstate;

  SDL_RenderClear(game.renderer);
  SDL_RenderTexture(game.renderer, bg_texture, NULL, NULL);

  // render text
  float center_width =
      get_center_horizontal_text(font1, (float)WINDOW_WIDTH, GAME_TITLE);
  float center_height =
      get_center_vertical_text(font1, (float)WINDOW_HEIGHT, GAME_TITLE);
  TTF_SetTextString(text, GAME_TITLE, 0);
  TTF_DrawRendererText(text, center_width, center_height);

  // show reticle
  float rw, rh;
  SDL_GetTextureSize(reticle_texture, &rw, &rh);
  SDL_FRect reticle_dest = {((float)WINDOW_WIDTH - rw) / 2.0f,
                            ((float)WINDOW_HEIGHT - rh) / 2.0f, rw, rh};
  SDL_RenderTexture(game.renderer, reticle_texture, NULL, &reticle_dest);

  float sw, sh;
  SDL_GetTextureSize(soldier_texture, &sw, &sh);
  SDL_FRect soldier_dest = {400.0f, 600.0f, sw, sh};
  SDL_RenderTexture(game.renderer, soldier_texture, NULL, &soldier_dest);

  /* put the newly-cleared rendering on the screen. */
  SDL_RenderPresent(game.renderer);

  return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
  (void)appstate;
  (void)result;
  TTF_CloseFont(font1);
  TTF_CloseFont(font2);
  SDL_DestroyTexture(bg_texture);
  SDL_DestroyTexture(reticle_texture);
  SDL_DestroyTexture(soldier_texture);
  SDL_Log("Quit called on window");
}