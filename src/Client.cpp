#include "Client.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <iostream>

#include "debug.hpp"

Client::Client(): _fd(-1)
{}

Client::Client(int _fd): _fd(_fd)
{
	print_debug("New client", _fd);
}

Client::Client(const Client &other): _fd(other._fd)
{}

Client &Client::operator=(const Client &other)
{
	if (this == &other)
		return *this;
	return *this;
}

Client::~Client()
{
	if (_fd >= 0)
		close(_fd);
	print_debug("Close client", _fd);
}

int Client::get_fd() const
{
	return _fd;
}

int Client::read_and_print()
{
	char	buffer[50];
	ssize_t	r;
	r = recv(_fd, buffer, sizeof(buffer), 0);
	if (r < 0)
	{
		std::cerr << "Client: read_and_print\n";
		return -1;
	}
	if (r == 0)
		return 0;
	buffer[r] = 0;
	print_color_noendl(GREEN, buffer);
	return 1;
}
