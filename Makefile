CXX = c++
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -g3
NAME = ircserv

SRC_DIR = src
OBJ_DIR = build

FILES = main IRCServer Client debug

HEADER_FILES = IRCServer Client

SRC = $(FILES:%=$(SRC_DIR)/%.cpp)

HEADERS = $(HEADER_FILES:%=$(SRC_DIR)/%.hpp)

OBJ = $(FILES:%=$(OBJ_DIR)/%.o)


all: $(NAME)

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp $(HEADERS) | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) $< -c -o $@

$(OBJ_DIR):
	mkdir -p $@

clean:
	rm -rf $(OBJ_DIR)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
