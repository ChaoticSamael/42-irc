#include "Client.hpp"
#include <unistd.h>
#include <sys/socket.h>
#include <iostream>

#include "debug.hpp"

Client::Client() : _fd(-1)
{
}

Client::Client(int _fd) : _fd(_fd)
{
	print_debug("New client", _fd);
}

Client::Client(const Client &other) : _fd(other._fd)
{
}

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
	char buffer[50];
	ssize_t r;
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

int Client::read_and_save()
{
	char buffer[50];
	ssize_t r;
	r = recv(_fd, buffer, sizeof(buffer), 0);
	if (r < 0)
	{
		std::cerr << "Client: read_and_print\n";
		return -1;
	}
	if (r == 0)
		return 0;
	buffer[r] = 0;
	_buffer += buffer;
	// if (_buffer.find("\r\n") != std::string::npos)
	// parse_request();
	print_color_noendl(GREEN, buffer);
	return 1;
}
bool Client::manage_request()
{
	if (_buffer.find("\r\n") != std::string::npos)
	{
		parse_request();
		return true;
	}
	return false;
}

void Client::parse_request()
{
	size_t endl = _buffer.find("\r\n");
	size_t end = 0;
	size_t start = 0;
	if (_buffer[0] == ':')
	{
		end = _buffer.find(' ');
		if (end > endl)
			throw BadRequest("Wrong format");
		request.prefix = _buffer.substr(0, end);
		end++;
	}
	start = end;
	end = _buffer.find(' ', start);
	if (end > endl)
		throw BadRequest("Wrong format");
	request.command = _buffer.substr(start, end - start);
	start = end + 1;
	while (start < endl && _buffer[start] != ':')
	{
		end = _buffer.find(' ', start);
		if (end > endl)
			throw BadRequest("Wrong format");
		request.params.push_back(_buffer.substr(start, end - start));
		start = end + 1;
	}
	if (start >= endl)
		throw BadRequest("Wrong format");
	request.last_param = _buffer.substr(start, endl - start);
	_buffer = _buffer.substr(endl + 2);
}

Client::BadRequest::BadRequest(const char *message)
{
	msg = message;
}

Client::BadRequest::~BadRequest() throw()
{
}

const char *Client::BadRequest::what() const throw()
{
	return msg.c_str();
}