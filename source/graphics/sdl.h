// The parts of SDL that Alpine uses. The program has a `main` of its own.
#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "vulkan.h"
#include <SDL3/SDL_vulkan.h>
