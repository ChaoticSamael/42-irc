#ifndef IRCSERVER_HPP
#define IRCSERVER_HPP

#include <string>
#include <vector>

#include <netinet/in.h>
// #include <map>
#include "Client.hpp"

class IRCServer
{
private:
	const uint16_t port;
	const std::string password;

	int socket_fd;
	sockaddr_in socket_address;

	std::vector<Client *> clients;

	IRCServer();

public:
	IRCServer(uint16_t port, const std::string &password);
	IRCServer(const IRCServer &other);
	IRCServer &operator=(const IRCServer &other);
	~IRCServer();

	void listen_to_clients();
	void accept_client();
	void remove_client(size_t);
	void manage_request(Client *cli);

	void send_msg(Client *cli, std::string);
};

#endif
