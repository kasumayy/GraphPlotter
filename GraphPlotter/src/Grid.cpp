#include "Grid.h"

#define grey 0x343434
#define x_start -10
#define y_start -5
#define y_end 5
#define x_end 10
#define stepsize 0.0001
#define thickness 2

void draw_grid_coord(SDL_Surface* surface, double x, double y , Uint32 color) {

	double x_scale = (double)(surface->w) / (double)(x_end - x_start);
	double y_scale = (double)(surface->h) / (double)(y_end - y_start);

	int x_grid = ((surface->w / 2) + (x * x_scale));
	int y_grid = ((surface->h / 2) - (y * y_scale));

	SDL_Rect shifted_r = { x_grid,y_grid,thickness,thickness };
	SDL_FillSurfaceRect(surface, &shifted_r, color);
}

void draw_grid(SDL_Surface* surface) {
	for(double x = x_start; x < x_end; x+= stepsize/100) {
		//SDL_Rect x_ax = { x,0,thickness,thickness };
		draw_grid_coord(surface, x, 0, grey);

	}

	for (double y = y_start; y < y_end; y += stepsize / 100) {
		//SDL_Rect y_ax = { 0,y,thickness,thickness };
		draw_grid_coord(surface, 0, y, grey);
	}
}



bool draw_expression(SDL_Surface * surface, std::string_view expr, Uint32 Color) {
	// Store variable names and pointers.
	double x = x_start;
	te_parser tep;
	tep.set_variables_and_functions({ {"x", &x} });

	auto result = tep.evaluate(expr);

	if (tep.success())
	{
		for (x; x < x_end; x += stepsize) {
			double y = tep.evaluate();
			//std::cout << y << std::endl;
			//SDL_Rect rect = {x,y,2,2};
			draw_grid_coord(surface, x, y, Color);
		}
		// Will use the previously used expression, returns 5.
		//const double h1 = tep.evaluate();
		//std::cout << h1 << std::endl;
		return true;
	}
	else
	{
		std::cout << "Parse error at " <<
			std::to_string(tep.get_last_error_position()) << "\n";
	}
	return false;
}

void mouse_coordinates() {
}