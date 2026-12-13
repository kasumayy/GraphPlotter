# GraphPlotter
A simple math function plotter made in c++.

## How to use
enter a mathematical expression in term of x in the console, and the program will render its graph on a grid.

### example
```bash
sin(x)
```
<img width="1075" height="640" alt="image" src="https://github.com/user-attachments/assets/f2d0b04f-3aa4-47b3-ad6b-16dd1d98b4b2" />

## How it works
- the program runs on two threads: one reads the expressions from the console and puts them in a queue (protected by a mutex), and the main thread handles the window and draws the functions, so waiting for input never freezes the window
- each expression is parsed once with TinyExpr++, with `x` linked to a c++ variable
- `x` then goes from -10 to 10 in steps of 0.0001, and the expression is evaluated at each of the 200,000 points
- each point (x, y) is converted to screen coordinates, with the origin in the centre of the window, and drawn as a small square
- up to 4 functions can be plotted on the same grid, each in a different colour

## Libraries used
- [SDL3](https://libsdl.org/) for the window and drawing
- [TinyExpr++](https://github.com/Blake-Madden/tinyexpr-plusplus) by Blake Madden (based on TinyExpr by Lewis Van Winkle) for parsing and evaluating the expressions

## Features planning to add

- [ ] Function expression rendered in window in LateX form
- [ ] remove a function already plotted
- [ ] displaying function points at mouse's location
- [x] Add multiple functions in the same grid
