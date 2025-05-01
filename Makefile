# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/03/21 10:12:21 by jbensimo          #+#    #+#              #
#    Updated: 2025/05/01 21:31:14 by edaubert         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= minishell

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
LDFLAGS = -L$(LIBFT_DIR) -lft -lreadline -lcurses
SRCS	= 	main.c handle_signal.c \
			Parsing/parsing_all.c \
			Parsing/parsing_cmd_args.c \
			Parsing/parsing_check.c \
			Parsing/parsing_cmd_in_out_files.c \
			Parsing/parsing_cmd_init.c \
			Parsing/parsing_expender.c \
			Parsing/parsing_expender_2.c \
			Parsing/parsing_free.c \
			Parsing/parsing_free_2.c \
			Parsing/parsing_tokenization_args.c \
			Parsing/parsing_tokenization_quotes.c \
			Parsing/parsing_tokenization_quotes_2.c \
			Parsing/parsing_tokenization_operators.c \
			Parsing/parsing_tokenization_operators_2.c \
			Parsing/parsing_utils.c \
			Parsing/parsing_utils_2.c \
			Builtins/builtin.c \
			Builtins/builtin_cd.c \
			Builtins/builtin_echo.c \
			Builtins/builtin_env.c \
			Builtins/builtin_exit.c \
			Builtins/builtin_export.c \
			Builtins/builtin_pwd.c \
			Builtins/builtin_unset.c \
			Exec/exec.c \
			Exec/exec_cmd.c \
			Exec/exec_external.c \
			Exec/exec_external_2.c \
			Exec/exec_files.c \
			Exec/exec_heredoc.c \
			Exec/exec_open_files.c \
			Exec/exec_path.c \
			Exec/exec_pipe_cmds.c \
			Exec/exec_pipe.c \
			Exec/exec_utils.c \
			Exec/exec_utils_2.c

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
