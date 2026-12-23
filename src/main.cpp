#include "IRCServer.hpp"
#include <cstdlib>

int main(int argc, char** argv)
{
	if (argc != 3)
		return 1;
	
	IRCServer serv(static_cast<uint16_t>(std::atoi(argv[1])), argv[2]);

	while (true)
	{
		serv.listen_to_clients();
	}
	return 0;
}
