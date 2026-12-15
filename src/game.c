#define SDL_MAIN_USE_CALLBACKS 0
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <stdlib.h>

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;

static int window_width = 640;
static int window_height = 480;

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
  SDL_SetAppMetadata("Fico", "1.0", "org.trondal.fico");
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Kunne ikke initialisere SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  if (!SDL_CreateWindowAndRenderer("Fico😎", window_width, window_height,
                                   SDL_WINDOW_RESIZABLE, &window, &renderer)) {
    SDL_Log("Couldn't create window/renderer: %s", SDL_GetError());
    return SDL_APP_FAILURE;
  }
  SDL_SetRenderLogicalPresentation(renderer, window_width, window_height,
                                   SDL_LOGICAL_PRESENTATION_LETTERBOX);
  SDL_Log("AppInit fungerer");
  return SDL_APP_CONTINUE;
}

/* This function runs when a new event (mouse input, keypresses, etc) occurs. */
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
  if (event->type == SDL_EVENT_QUIT) {
    return SDL_APP_SUCCESS; /* end the program, reporting success to the OS. */
  }
  return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once per frame, and is the heart of the program. */
SDL_AppResult SDL_AppIterate(void* appstate) {
  const double now =
      ((double)SDL_GetTicks()) / 1000.0; /* from ms to seconds. */

  /* choose the color for the frame we will draw. The sine wave trick makes it
   * fade between colors smoothly. */
  const float red = (float)(0.5 + 0.5 * SDL_sin(now));
  const float green = (float)(0.5 + 0.5 * SDL_sin(now + SDL_PI_D * 2 / 3));
  const float blue = (float)(0.5 + 0.5 * SDL_sin(now + SDL_PI_D * 4 / 3));
  SDL_SetRenderDrawColorFloat(renderer, red, green, blue,
                              SDL_ALPHA_OPAQUE_FLOAT);

  /* clear the window to the draw color. */
  SDL_RenderClear(renderer);

  // Debug Text
  SDL_SetRenderDrawColor(renderer, 255, 255, 255, SDL_ALPHA_OPAQUE);

  char debugText[] = "Fico - Tronds First C game";
  // int debugLength = strlen(debugText) * 8;

  SDL_RenderDebugText(renderer, window_width / 2, window_height / 2,
                      "Fico - Tronds first C game");

  /* put the newly-cleared rendering on the screen. */
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE; /* carry on with the program! */
}

/* This function runs once at shutdown. */
void SDL_AppQuit(
    void* appstate,
    SDL_AppResult result) { /* SDL will clean up the window/renderer for us. */
  SDL_Log("Quit called on window");
}