#include "debug.hpp"

#define DEBUG_COLOR BLUE

void print_debug(const std::string msg)
{
	std::cerr << DEBUG_COLOR << msg << DEFAULT << '\n';
}

void print_debug(const std::string msg, int n)
{
	std::cerr << DEBUG_COLOR << msg << ": " << n << DEFAULT << '\n';
}

void print_color(const char* color, const std::string msg)
{
	std::cout << color << msg << DEFAULT << '\n';
}

void print_color_noendl(const char* color, const std::string msg)
{
	std::cout << color << msg << DEFAULT;
}
