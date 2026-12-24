#include "IRCServer.hpp"

#include <stdexcept>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <poll.h>
#include <iostream>

IRCServer::IRCServer()
	: port(6667), password("")
{
	throw std::runtime_error("Not allowed");
}

IRCServer::IRCServer(uint16_t port, const std::string &password)
	: port(port), password(password)
{
	socket_fd = socket(AF_INET, SOCK_STREAM, 0);
	if (socket_fd < 0)
		throw std::runtime_error("socket");

	socket_address.sin_port = htons(port);
	socket_address.sin_family = AF_INET;
	if (!inet_aton("0.0.0.0", &socket_address.sin_addr))
	{
		close(socket_fd);
		throw std::runtime_error("inet_aton");
	}

	if (bind(socket_fd, reinterpret_cast<sockaddr *>(&socket_address), sizeof(sockaddr_in)))
	{
		close(socket_fd);
		throw std::runtime_error("bind");
	}

	if (listen(socket_fd, 42))
	{
		close(socket_fd);
		throw std::runtime_error("listen");
	}
}

IRCServer::IRCServer(const IRCServer &other)
	: port(other.port), password(other.password)
{
}

IRCServer &IRCServer::operator=(const IRCServer &other)
{
	if (this != &other)
		return *this;
	return *this;
}

IRCServer::~IRCServer()
{
	close(socket_fd);
}

void IRCServer::accept_client()
{
	int new_fd = accept(socket_fd, NULL, NULL);
	if (new_fd < 0)
		throw std::runtime_error("accept");
	clients.push_back(new Client(new_fd));
}

void IRCServer::remove_client(size_t idx)
{
	delete clients[idx];
	clients.erase(clients.begin() + idx);
}

void IRCServer::listen_to_clients()
{
	std::vector<pollfd> poll_vec(clients.size() + 1);

	poll_vec[0].fd = socket_fd;
	poll_vec[0].events = POLLIN;
	poll_vec[0].revents = 0;
	for (size_t i = 0; i < clients.size(); i++)
	{
		poll_vec[i + 1].fd = clients[i]->get_fd();
		poll_vec[i + 1].events = POLLIN;
		poll_vec[i + 1].revents = 0;
	}

	poll(poll_vec.data(), poll_vec.size(), -1);

	for (size_t i = 0; i < poll_vec.size(); i++)
	{
		if (poll_vec[i].revents & POLLIN)
		{
			if (i == 0)
				accept_client();
			else
			{
				int e = clients[i - 1]->read_and_save();
				if (e == 0)
					remove_client(i - 1);
				else if (e > 0)
				{
					while (clients[i - 1]->manage_request())
						manage_request(clients[i - 1]);
				}
			}
		}
	}
}

void IRCServer::manage_request(Client *cli)
{
	std::cout << "Prefix: " << cli->request.prefix << '\n'
			  << "Command: " << cli->request.command << '\n';
	for (size_t i = 0; i < cli->request.params.size(); i++)
	{
		std::cout << "Param " << i << ": " << cli->request.params[i] << '\n';
	}
	std::cout << "Last param: " << cli->request.last_param << '\n';
}