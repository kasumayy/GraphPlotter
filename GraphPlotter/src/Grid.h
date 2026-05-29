#pragma once

#include <SDL3/SDL.h>
#include "tinyexpr.h"
#include "Grid.h"
#include <string>
#include <iomanip>
#include <iostream>

void draw_grid_coord(SDL_Surface* surface, double x, double y, Uint32 color);
void draw_grid(SDL_Surface* surface);
bool draw_expression(SDL_Surface* surface, std::string_view expr, Uint32 Color);
void mouse_coordinates();