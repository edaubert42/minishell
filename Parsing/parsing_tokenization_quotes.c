/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_tokenization_quotes.c                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 11:53:28 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/07 20:25:53 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	g_status = 0;

int	skip_spaces_in_quotes(char *input, int *i)
{
	char	quote;

	quote = 0;
	if (input[*i] == '"' || input[*i] == '\'')
	{
		quote = input[(*i)++];
		while (input[*i] != quote && input[*i])
			(*i)++;
		if (!input[*i])
			return (-1);
		(*i)++;
	}
	else
		(*i)++;
	while (input[*i] != ' ' && input[*i] != '"' && input[*i] != '\'' && input[*i] )
        (*i)++;
	return (0);
}

int	find_nb_tokens(char	*input)
{
	int		i;
	int		count;

	count = 0;
	i = 0;
	while (input[i])
	{
		while (input[i] == ' ')
			i++;
		if (!input[i])
			break ;
		count++;
		if (skip_spaces_in_quotes(input, &i) == -1)
			return (-1);
	}
	return (count);
}

int	check_len_token(char *input, int i)
{
	int		len;
	char	quote;

	quote = 0;
	len = 0;
	if (input[i] == '"' || input[i] == '\'')
	{
		quote = input[i++];
		len++;
		while (input[i] != quote && input[i++])
			len++;
		if (input[i] == quote)
		{	
			i++;
			len++;
			while (input[i] != ' ' && input[i] != '"' && input[i] != '\'' && input[i])
			{	
				i++;
				len++;
			}
			return (len);
		}
		if (!input[i])
			return (-1);
	}
	while (input[i] != ' ' && input[i] != '"' && input[i] != '\'' && input[i])
	{	
		i++;
		len++;
	}
	return (len);
}

char	*insert_word(char *input, int start, int len)
{
	int		i;
	char	*token;

	token = malloc((len + 1) * sizeof(char));
	if (!token)
		return (NULL);
	i = 0;
	while (i < len)
		token[i++] = input[start++];
	token[i] = '\0';
	return (token);
}

void	parse_spaces_quotes(char *input, t_token **token)
{
	int		len_token;
	int		nb_tokens;
	char	*token_value;
	int		i;
	int		n;

	*token = NULL;
	nb_tokens = find_nb_tokens(input);
	printf("nb of tokens : %d\n", nb_tokens);
	if (nb_tokens == -1)
		return ;
	i = 0;
	n = -1;
	while (++n < nb_tokens)
	{
		while (input[i] == ' ')
			i++;
		if (!input[i])
			break ;
		len_token = check_len_token(input, i);
		if (!len_token)
			break ;
		token_value = insert_word(input, i, len_token);
		add_token(token, token_value);
		i += len_token;
	}
}
/*
int	main(int ac, char **av, char **env)
{
	t_prompt prompt;
	t_token *token;
	t_cmd	*cmd;
	pid_t	child_pid;
	char *input = "< infile0 >outfile15 echo \"hello there\" \
				how are 'you'doing? >>file1 \
			| <infile << infile22 <infile2 <<infile42 $$ $USER USER \
			|<infile5 <infile10 wc -l -a >outfile > outfile2 > outfile3 >>outfile17";
	//char *input = "< logs.txt cat | grep \"error\" \
		| $USER | wc > error_nb.txt -l";

	if (ac != 1 || av[1])
		return (1);
	prompt.cmds = NULL;
	prompt.env = env;
	child_pid = fork();
	if (child_pid == 0)
		exit(0);
	else
	{
		waitpid(child_pid, NULL, 0);
		prompt.pid = child_pid;
	}
	parse_spaces_quotes(input, &token);
	printf("AVANT\n");
	print_list(token);
	parse_special_char(&token);
	printf("APRES TRI QUOTES\n");
	print_list(token);
	handle_var(&token, env, prompt);
	printf("APRES TRI OPERATOR\n");
	print_list(token);
	token_type_operator(token);
	printf("APRES TRI TYPE OPERATOR\n");
	print_list(token);
	token_type_args_files(token);
	printf("APRES TRI ARG\n");
	print_list(token);
	define_cmds(&cmd, token);
	printf("INPUT : %s\n", input);
	print_cmd(cmd);
	free_tokens(token);
	free_cmds(cmd);
	// handle_var(tab, env, prompt);
	// while (tab[++n])
	// 	printf("token [%d] : %s\n", n, tab[n]);
	// free_tab(tab, n);
	return (0);
}

// char	**tokenize(char *input)
// {
// 	int		i;
// 	char	**first_clean;

// 	first_clean = malloc()
// 	i = 0;
// 	while (input[i])
// 	{
// 		while (input[i] != '"' || input[i] != '\'')
// 		{

// 	}
// }
*/
