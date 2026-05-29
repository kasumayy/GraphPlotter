#include <SDL3/SDL.h>
#include "tinyexpr.h"
#include "Grid.h"
#include <string>
#include <iomanip>
#include <iostream>

#include "stb_image.h"
#include <unordered_set>
#include <queue>
#include <mutex>

//typedef unsigned int uint;

std::queue<std::string> expr_queue;
std::mutex theQueue;

void fn_input(std::vector <Uint32>& color) {
	int i = 0;
	while (i< 4) {
		std::string expression;
		std::cout << "Enter an expression: " << std::flush;
		std::cin >> expression;
		std::string_view expr{ expression };

		std::lock_guard<std::mutex> lock(theQueue);
		expr_queue.push(expression);
		i++;
	}
}


int main() {
	SDL_Init(SDL_INIT_VIDEO);

	std::vector<Uint32> Colors  = {0xFF0000, 0x0E4C92, 0x0B6623, 0x9D00FF};

	SDL_Window* window = SDL_CreateWindow("GraphPlotter", 1400, 900, 0);
	SDL_Surface* surface = SDL_GetWindowSurface(window);
	
	draw_grid(surface);
	SDL_UpdateWindowSurface(window);

	std::thread t(fn_input, std::ref(Colors));
	t.detach();

	//if (expression.size() != 3) return 0;

	int count = 0;
	SDL_Event event;
	bool app_running = true;
	//SDL_UpdateWindowSurface(window);

	while (app_running) {
		while (SDL_PollEvent(&event)) {
			if (event.type == SDL_EVENT_QUIT) app_running = false;
		}


		std::lock_guard<std::mutex> lock(theQueue);
		if (!expr_queue.empty()) {
			std::string expr = expr_queue.front();
			expr_queue.pop();

			if (draw_expression(surface, expr, Colors[count])) count++;
			SDL_UpdateWindowSurface(window);

		}
	}
}