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
	const std::string name;
	const uint16_t port;
	const std::string password;

	int socket_fd;
	sockaddr_in socket_address;

	std::vector<Client *> clients;
	std::vector<Client *> clients_to_remove;

	IRCServer();

	/// CMD ///
	void cap(Client *cli);
	void join(Client *cli);
	void pass(Client *cli);
	void nick(Client *cli);
	void user(Client *cli);

	void welcome(Client *cli) const;

public:
	IRCServer(uint16_t port, const std::string &password);
	IRCServer(const IRCServer &other);
	IRCServer &operator=(const IRCServer &other);
	~IRCServer();

	const std::string &get_password() const;

	void listen_to_clients();
	void accept_client();
	void remove_client(size_t);
	void manage_request(Client *cli);

	void send_msg(Client *cli, const std::string &, std::string) const;
};

#endif
