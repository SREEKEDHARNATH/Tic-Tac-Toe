#pragma once
#include "SDL_video.h"
#include "SDL_render.h"

void tRun();
void tQuit();
SDL_Window* tGetWindow();
SDL_Renderer* tGetRenderer();
int tGetW();
int tGetH();
void tClose();