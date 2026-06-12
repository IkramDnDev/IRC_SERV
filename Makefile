NAME = ircserv

CPP = c++
CPPFLAGS = -Wall -Wextra -Werror -std=c++98

SRCS =	./src/main.cpp ./src/Utils_1.cpp ./src/Server.cpp ./src/Client.cpp ./src/Authentication.cpp \
		./src/Join.cpp ./src/Invite.cpp  ./src/Topic.cpp ./src/Privmsg.cpp \
		./src/Mode.cpp ./src/Kick.cpp ./src/parse_message.cpp ./src/Whois.cpp ./src/Channel.cpp

OBJS = $(SRCS:.cpp=.o)

HEADERS = ./includes/Utils.hpp ./includes/Server.hpp ./includes/Client.hpp  ./includes/Message.hpp \
		  ./includes/IrcReply.hpp ./includes/Channel.hpp

# Colors (IMPORTANT: printf-safe)
GREEN  = \033[92;5;118m
YELLOW = \033[93;5;226m
GRAY   = \033[33;2;37m
RESET  = \033[0m

all: $(NAME)

$(NAME): $(OBJS)
	@printf "$(GRAY) - Compiling ircserv...\n$(RESET)"
	@$(CPP) $(CPPFLAGS) $(OBJS) -o $(NAME)
	@printf "$(GREEN) - Executable ready.\n$(RESET)"

%.o: %.cpp $(HEADERS)
	@$(CPP) $(CPPFLAGS) -c $< -o $@

clean:
	@rm -f $(OBJS)
	@printf "$(YELLOW) - Objects removed.\n$(RESET)"

fclean: clean
	@rm -f $(NAME)
	@printf "$(YELLOW) - Executable removed.\n$(RESET)"

re: fclean all

.PHONY: all clean fclean re