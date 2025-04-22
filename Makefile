# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/21 10:12:21 by jbensimo          #+#    #+#              #
#    Updated: 2025/04/22 13:44:26 by jbensimo         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= minishell

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
LDFLAGS = -L$(LIBFT_DIR) -lft -lreadline -lcurses
SRCS	= $(wildcard *.c) $(wildcard Builtins/*.c) $(wildcard Exec/*.c) $(wildcard Parsing/*.c)
OBJS	= $(SRCS:.c=.o)

INCLUDES = -I. -Iincludes -Ilibft

LIBFT_DIR = libft
LIBFT	= $(LIBFT_DIR)/libft.a

GREEN = \033[0;32m
ORANGE = \033[0;33m
BLUE = \033[0;34m
BOLD = \033[1m
CLEAR_LINE = \033[K
BROOM = 🧹
CHECK = ✅
SMILEY = 😀
RESET = \033[0m

TOTAL_FILES = $(words $(SRCS))
COMPILED_FILES = 0

all: $(LIBFT) $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@printf "$(BLUE)[$(GREEN)100%%$(BLUE)] %2d/%-2d - \
	$(GREEN)$(BOLD)Compilation complete $(SMILEY)\
	$(CLEAR_LINE)$(RESET)\n" $(TOTAL_FILES) $(TOTAL_FILES)
	
	@$(CC) $(CFLAGS) $(INCLUDES) -o $(NAME) $(OBJS) $(LIBFT) $(LDFLAGS)

%.o: %.c
	@$(eval CURRENT=$(shell echo $$(($(CURRENT) + 1))))
	@printf "$(BLUE)[$(GREEN)%3d%%$(BLUE)] %2d/%-2d - %-30s$(CLEAR_LINE)$(RESET)\r" \
		$$(($(CURRENT) * 100 / $(TOTAL_FILES))) $(CURRENT) $(TOTAL_FILES) "$<"	
	
	@$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@
	@sleep 0.075

$(LIBFT):
	@make -s -C $(LIBFT_DIR)
	@echo "$(GREEN)libft added !$(RESET)"

clean:
	@rm -f $(OBJS)
	@echo "$(ORANGE)cleaning of .o files done $(RESET)$(BROOM)"

fclean: clean
	@rm -f $(NAME)
	@make fclean -s -C libft
	@echo "$(ORANGE)full cleaning done $(RESET)$(BROOM)"

re: fclean all

CFLAGS += -I/opt/homebrew/opt/readline/include
LDFLAGS += -L/opt/homebrew/opt/readline/lib

.PHONY: all clean fclean re
