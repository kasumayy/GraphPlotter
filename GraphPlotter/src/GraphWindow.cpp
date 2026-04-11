#include <SDL3/SDL.h>
#include "tinyexpr.h"
#include "Grid.h"
#include <string>
#include <iomanip>
#include <iostream>


//typedef unsigned int uint;

int main() {
	std::string expression;
	std::cin >> expression;
	std::string_view expr{ expression };
	//if (expression.size() != 3) return 0;

	SDL_Window* window = SDL_CreateWindow("test", 900, 600, 0);

	SDL_Surface* surface = SDL_GetWindowSurface(window);
	
	draw_grid(surface);
	draw_expression(surface, expr);

	SDL_Event event;
	bool app_running = true;
	SDL_UpdateWindowSurface(window);
	while (app_running) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) app_running = false;
		}
	}
}