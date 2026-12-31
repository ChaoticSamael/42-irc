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

void Client::set_nickname(const std::string &nick)
{
	nickname = nick;
}

void Client::set_username(const std::string &user)
{
	username = user;
}

void Client::set_realname(const std::string &real)
{
	realname = real;
}

void Client::set_host(const std::string &hostname)
{
	host = hostname;
}

int Client::get_fd() const
{
	return _fd;
}

const std::string &Client::get_nickname() const
{
	return nickname;
}

const std::string &Client::get_username() const
{
	return username;
}

const std::string &Client::get_realname() const
{
	return realname;
}

const std::string &Client::get_host() const
{
	return host;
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

void Client::clear_request()
{
	request.source = "";
	request.command = "";
	request.params.clear();
}

void Client::parse_request()
{
	print_color_noendl(GREEN, _buffer);
	if (_buffer.substr(0, 2) == "\r\n")
	{
		_buffer = _buffer.substr(2);
		return;
	}
	size_t endl = _buffer.find("\r\n");
	size_t end = 0;
	size_t start = 0;
	if (_buffer[0] == ':')
	{
		end = _buffer.find(' ');
		if (end > endl)
			throw BadRequest("Wrong format 1");
		request.source = _buffer.substr(0, end);
		end++;
	}
	start = end;
	end = _buffer.find(' ', start);
	if (end > endl)
		throw BadRequest("Wrong format 2");
	request.command = _buffer.substr(start, end - start);
	start = end + 1;
	end = _buffer.find(' ', start);
	while (end < endl && _buffer[start] != ':')
	{
		if (end > endl)
			throw BadRequest("Wrong format 3");
		request.params.push_back(_buffer.substr(start, end - start));
		start = end + 1;
		end = _buffer.find(' ', start);
	}
	if (_buffer[start] == ':')
		request.params.push_back(_buffer.substr(start + 1, endl - start - 1));
	else
		request.params.push_back(_buffer.substr(start, endl - start));
	_buffer = _buffer.substr(endl + 2);
}

const IRCMessage &Client::get_request()
{
	return request;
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