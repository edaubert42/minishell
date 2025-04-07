# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/21 10:12:21 by jbensimo          #+#    #+#              #
<<<<<<< HEAD
#    Updated: 2025/04/06 20:20:02 by jbensimo         ###   ########.fr        #
=======
<<<<<<< HEAD
#    Updated: 2025/03/21 16:54:39 by edaubert         ###   ########.fr        #
=======
#    Updated: 2025/04/01 15:54:06 by edaubert         ###   ########.fr        #
>>>>>>> Edouard
>>>>>>> refs/remotes/origin/dev
#                                                                              #
# **************************************************************************** #

NAME	= minishell

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
LDFLAGS = -L$(LIBFT_DIR) -lft -lreadline
SRCS	= $(wildcard *.c)
OBJS	= $(SRCS:.c=.o)

<<<<<<< HEAD
SRC		:= $(wildcard *.c) $(wildcard Builtins/*.c)
OBJ		:= $(patsubst %.c,%.o,$(SRC))

INCLUDES = -I. -Iincludes -Ilibft
=======
INCLUDES = -I./includes
>>>>>>> refs/remotes/origin/dev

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
	
	@$(CC) $(CFLAGS) $(INCLUDES) -o $(NAME) $(OBJS) $(LDFLAGS)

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

<<<<<<< HEAD
%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

.PHONY: all clean fclean re
=======
<<<<<<< HEAD
.PHONY: all clean fclean re header
=======
.PHONY: all clean fclean re
>>>>>>> Edouard
>>>>>>> refs/remotes/origin/dev
