#pragma once
#include "SDL_events.h"
#include "SDL_keycode.h"

void tKReg(SDL_KeyboardEvent k);
bool tKIsPr(SDL_KeyCode k);
bool tKIsPr(SDL_Scancode sc);
bool tKIsDo(SDL_KeyCode k);
bool tKIsDo(SDL_Scancode sc);
void tKU();