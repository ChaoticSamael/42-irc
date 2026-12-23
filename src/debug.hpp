#include <string>
#include <iostream>

#define RED "\001\e[31m\002"
#define GREEN "\001\e[32m\002"
#define BLUE "\001\e[34m\002"
#define YELLOW "\001\e[93m\002"
#define DEFAULT "\001\e[0m\002"

void print_debug(const std::string msg);
void print_debug(const std::string msg, int n);
void print_color(const char* color, const std::string msg);
void print_color_noendl(const char* color, const std::string msg);
