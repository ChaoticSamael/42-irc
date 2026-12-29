#include "IRCServer.hpp"

#include <stdexcept>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <poll.h>
#include <iostream>
#include <map>
#include "debug.hpp"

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

void cap(IRCServer &serv, Client *cli)
{
	serv.send_msg(cli, ":localhost CAP * LS :");
}

void join(IRCServer &serv, Client *cli)
{
	const IRCMessage &req = cli->get_request();

	if (req.params.size() == 0 && req.last_param == "")
	{
		serv.send_msg(cli, ":localhost 461 :Not enough parameters");
	} // client command :Not enough parameters
} //

void IRCServer::manage_request(Client *cli)
{
	std::cout << "\001\e[31m\002"
			  << "Prefix: " << cli->get_request().prefix << '\n'
			  << "Command: " << cli->get_request().command << '\n';
	for (size_t i = 0; i < cli->get_request().params.size(); i++)
	{
		std::cout << "Param " << i << ": " << cli->get_request().params[i] << '\n';
	}
	std::cout << "Last param: " << cli->get_request().last_param << '\n'
			  << "\001\e[0m\002";

	typedef void (*commandExecutor)(IRCServer &, Client *);
	std::map<std::string, commandExecutor> cmd_manager;
	cmd_manager["JOIN"] = join;
	cmd_manager["CAP"] = cap;
	if (cmd_manager.find(cli->get_request().command) != cmd_manager.end())
		cmd_manager[cli->get_request().command](*this, cli);
	else
		send_msg(cli, ":localhost 421 : Unknown command");
	cli->clear_request();
}

void IRCServer::send_msg(Client *cli, std::string msg)
{
	msg += "\r\n";
	send(cli->get_fd(), msg.c_str(), msg.length(), 0);
}
