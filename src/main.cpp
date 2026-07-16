

#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include "matrix.hpp"
#define SDL_MAIN_USE_CALLBACKS

#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <SDL3_image/SDL_image.h>

#include "lib/render.h"

static constexpr const char OUT_PATH[] = "/home/nvllmnd/sauce/priv/craydium/output_media/rayout.ppm";
static constexpr const isize WIDTH = 255;
static constexpr const isize HEIGHT = 255;

using namespace rad;

static rad::Canvas CANVAS = {};

static SDL_Window* window = NULL;
static SDL_Renderer* renderer = NULL;
static SDL_Texture* texture = NULL;

SDL_AppResult SDL_AppInit(void**, int, char**) {
  CANVAS = Canvas::make(WIDTH, HEIGHT);

  rad::mat::Mat4 a = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};

  rad::mat::Mat4 b = {2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2};

  auto t = a * b;

  Vec v = {};
  auto tt = a * v;

  (void)t;
  (void)tt;




  const i32 wflags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN;
  /* Create the window */
  if (!SDL_CreateWindowAndRenderer("Raydium", 800, 600, wflags, &window, &renderer)) {
    SDL_Log("Couldn't create window and renderer: %s\n", SDL_GetError());
    return SDL_APP_FAILURE;
  }

  // TODO: for now we are saving ppm file to disk before having SDL load it, need to find a way
  // to bypass filesystem and load ppm file directluy from memory

  const i32 len = static_cast<i32>(CANVAS.len());
  for (i32 i = 0; i < len; i += 2) {
    CANVAS.put(i, i, V3::red());
  }

  CANVAS.save_as_ppm(OUT_PATH);

  // SDL_Surface* s = IMG_Load(OUT_PATH);
  // if (!s) {
  //   SDL_Log("Could not load ppm file at %s => %s", OUT_PATH, SDL_GetError());
  //   return SDL_APP_FAILURE;
  // }
  //

  texture = IMG_LoadTexture(renderer, OUT_PATH);  // IMG_LoadTexture(renderer, OUT_PATH);

  if (!texture) {
    SDL_Log("Could not load ppm file at %s => %s", OUT_PATH, SDL_GetError());
    return SDL_APP_FAILURE;
  }

  /* Load the icon */
  // SDL_IOFromConstMem texture = IMG_LoadTexture_IO(renderer, SDL_IOFromConstMem(icon_bmp, icon_bmp_len), true);
  // if (!texture) {
  //   SDL_Log("Couldn't load icon: %s\n", SDL_GetError());
  //   return SDL_APP_FAILURE;
  // }
  //
  return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void*) {
  int w = 0, h = 0;
  SDL_FRect dst;
  const float scale = 4.0f;
  /* Center the icon and scale it up */
  SDL_GetRenderOutputSize(renderer, &w, &h);
  SDL_SetRenderScale(renderer, scale, scale);
  SDL_GetTextureSize(texture, &dst.w, &dst.h);
  dst.x = ((w / scale) - dst.w) / 2;
  dst.y = ((h / scale) - dst.h) / 2;
  SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
  SDL_RenderClear(renderer);
  SDL_RenderTexture(renderer, texture, NULL, &dst);
  SDL_RenderPresent(renderer);

  return SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppEvent(void*, SDL_Event* event) {
  if (event->type == SDL_EVENT_QUIT) [[unlikely]] {
    return SDL_APP_SUCCESS;
  }

  switch (event->type) {
    case SDL_EVENT_KEY_UP: {
      const SDL_Keycode sym = event->key.key;
      if (sym == SDLK_Q || sym == SDLK_ESCAPE) {
        return SDL_APP_SUCCESS;
      }
      return SDL_APP_CONTINUE;
    } break;
    default: {
      return SDL_APP_CONTINUE;
    } break;
  }
}

void SDL_AppQuit(void*, SDL_AppResult) {
  Canvas::destroy(&CANVAS);

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
}
