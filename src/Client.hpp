#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>

class Client
{
private:
	static int max_nick_length;

	const int _fd;
	Client();

	std::string	nick;
	std::string username;
	std::string	host;
	std::string	server;

public:
	Client(int fd);
	Client(const Client &other);
	Client &operator=(const Client &other);
	~Client();

	int get_fd() const;
	int read_and_print();
};

#endif
