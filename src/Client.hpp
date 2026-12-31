#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <string>
#include <vector>
#include <exception>

struct IRCMessage
{
	std::string source;
	std::string command;
	std::vector<std::string> params;
	// std::string last_param;
};

class Client
{
private:
	static int max_nick_length;

	const int _fd;
	IRCMessage request;

	Client();

	std::string nickname;
	std::string username;
	std::string realname;
	std::string host;
	std::string server;
	std::string _buffer;

public:
	Client(int fd);
	Client(const Client &other);
	Client &operator=(const Client &other);
	~Client();

	void set_nickname(const std::string &nick);
	void set_username(const std::string &user);
	void set_realname(const std::string &real);
	void set_host(const std::string &host);

	int get_fd() const;
	const std::string &get_nickname() const;
	const std::string &get_username() const;
	const std::string &get_realname() const;
	const std::string &get_host() const;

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
