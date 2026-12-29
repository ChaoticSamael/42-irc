#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>
#include <exception>

struct IRCMessage
{
	std::string prefix;
	std::string command;
	std::vector<std::string> params;
	std::string last_param;
};

class Client
{
private:
	static int max_nick_length;

	const int _fd;
	IRCMessage request;

	Client();

	std::string nick;
	std::string username;
	std::string host;
	std::string server;
	std::string _buffer;

public:
	Client(int fd);
	Client(const Client &other);
	Client &operator=(const Client &other);
	~Client();

	int get_fd() const;
	int read_and_print();
	int read_and_save();
	void parse_request();
	bool manage_request();
	void clear_request();
	const IRCMessage &get_request();

	class BadRequest : public std::exception
	{
	private:
		std::string msg;

	public:
		BadRequest(const char *);
		~BadRequest() throw();

		const char *what() const throw();
	};
};

#endif
