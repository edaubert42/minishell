# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/10 10:59:16 by edaubert          #+#    #+#              #
#    Updated: 2025/03/17 18:05:48 by edaubert         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME = minishell
CC = cc
CFLAGS = -Wall -Wextra -Werror -g
LDFLAGS = -L$(LIBFT_DIR) -lft -lreadline
INCLUDES = -I./includes
SRCS = main.c \
		parsing_tokenization_quotes.c parsing_utils.c \
		parsing_tokenization_operators.c parsing_tokenization_operators_2.c\
		parsing_expender.c parsing_expender_2.c \
OBJS = $(SRCS:.c=.o)

LIBFT_DIR = libft
LIBFT = libft/libft.a

GREEN = \033[0;32m
ORANGE = \033[0;33m
BOLD = \033[1m
BROOM = 🧹
CHECK = ✅
SMILEY = 😀
RESET = \033[0m

all: $(NAME)

$(NAME): $(OBJS) $(LIBFT)
	@$(CC) $(CFLAGS) $(INCLUDES) -o $(NAME) $(OBJS) $(LDFLAGS)
	@echo "$(GREEN)$(BOLD)Compilation done $(RESET)$(SMILEY)"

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

.PHONY: all clean fclean re
