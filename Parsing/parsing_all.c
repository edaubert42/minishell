/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/22 19:16:55 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

int	find_nb_quotes(char *str)
{
	int	count;
	int	i;
	int	quote;

	quote = 0;
	count = 0;
	i = -1;
	while (str[++i])
	{
		if (!quote && (str[i] == '"' || str[i] == '\''))
		{	
			quote = str[i];
			count++;
		}
		else if (quote && str[i] == quote)
			quote = !str[i];
	}
	return (count * 2);
}

char	*dup_without_quotes(char *to_dup)
{
	int		i;
	int		j;
	char	*new_str;
	int		quote;

	if (!to_dup)
		return (NULL);
	new_str = malloc(ft_strlen(to_dup) + 1);
	if (!new_str)
		return (NULL);
	i = 0;
	j = 0;
	quote = 0;
	while (to_dup[i])
	{
		if (!quote && (to_dup[i] == '"' || to_dup[i] == '\''))
			quote = to_dup[i++];
		else if (quote && to_dup[i] == quote)
			quote = !to_dup[i++];
		else
			new_str[j++] = to_dup[i++];
	}
	new_str[j] = '\0';
	return (new_str);
}

// char	*dup_without_quotes(char *to_dup)
// {
// 	int		i;
// 	int		j;
// 	int		new_len;
// 	char	*new_str;

// 	if (!to_dup)
// 		return (NULL);
// 	/* Calculer la longueur de la nouvelle chaîne en ignorant les quotes */
// 	new_len = 0;
// 	i = 0;
// 	while (to_dup[i])
// 	{
// 		if (to_dup[i] != '"' && to_dup[i] != '\'')
// 			new_len++;
// 		i++;
// 	}
// 	/* Allouer la nouvelle chaîne avec espace pour le '\0' */
// 	new_str = malloc(new_len + 1);
// 	if (!new_str)
// 		return (NULL);
// 	/* Copier les caractères non-quote dans la nouvelle chaîne */
// 	i = 0;
// 	j = 0;
// 	while (to_dup[i])
// 	{
// 		if (to_dup[i] != '"' && to_dup[i] != '\'')
// 		{
// 			new_str[j] = to_dup[i];
// 			j++;
// 		}
// 		i++;
// 	}
// 	new_str[j] = '\0';
// 	printf("valeur str : %s\n", new_str);
// 	return (new_str);
// }

void	remove_quotes_token(t_token **token)
{
	char	*new_arg = NULL;
	t_token	*cur_token;

	if (!token || !*token)
		return ;
	cur_token = *token;
	while (cur_token)
	{
		if (ft_strchr(cur_token->value, '\'')
			|| ft_strchr(cur_token->value, '"'))
		{
			new_arg = dup_without_quotes(cur_token->value);
			if (new_arg)
			{
				free(cur_token->value);
				cur_token->value = new_arg;
			}
		}
		cur_token = cur_token->next;
	}
}

void	remove_quotes(t_prompt *prompt)
{
	int		i;
	char	*new_arg;
	t_cmd	*cur_cmd;

	if (!prompt || !prompt->cmd)
		return ;
	cur_cmd = prompt->cmd;
	while (cur_cmd)
	{
		i = -1;
		while (cur_cmd->args && cur_cmd->args[++i])
		{
			if (ft_strchr(cur_cmd->args[i], '\'')
				|| ft_strchr(cur_cmd->args[i], '"'))
			{
				new_arg = dup_without_quotes(cur_cmd->args[i]);
				if (new_arg)
				{
					free(cur_cmd->args[i]);
					cur_cmd->args[i] = new_arg;
				}
			}
		}
		cur_cmd = cur_cmd->next;
	}
}

int	check_file_name(t_token *tokens, t_prompt *prompt)
{
	t_token	*cur;

	cur = tokens;
	while (cur)
	{
		if (!is_not_file(cur->type) && cur->value[0] == '$')
		{
			ft_putstr_fd("minishell: ", STDERR_FILENO);
			ft_putstr_fd(cur->value, STDERR_FILENO);
			ft_putstr_fd(": ambiguous redirect\n", STDERR_FILENO);
			prompt->exit_code = 1;
			return (-1);
		}
		cur = cur->next;
	}
	return (0);
}

int	parse_input(t_prompt *prompt)
{
	t_token	*token;

	token = NULL;

	// Libération d'une ancienne commande si elle existe
	if (prompt->cmd)
	{
		free_cmds(prompt->cmd);
		prompt->cmd = NULL;
	}

	// Étapes de parsing
	parse_spaces_quotes(prompt->input, &token);

	// t_token *tmp = token;
	// while (tmp)
	// {
	// 	printf("DEBUG (après parse_spaces_quotes) = [%s]\n", tmp->value);
	// 	tmp = tmp->next;
	// }

	parse_special_char(&token);
	token_type_operator(token);
	token_type_args_files(token);
	handle_var(&token, prompt);
	remove_quotes_token(&token);
	// print_list(token);
	if (parse_error(token, prompt) == -1)
	{
		free_tokens(token);
		return (1);
	}
	
	define_cmds(prompt, token);
	
	// Vérifie si un heredoc a été interrompu par Ctrl+C

		
		// Poursuite du parsing
	// remove_quotes(prompt);
	count_cmds(prompt);
	count_args(prompt);
	define_infile_outfile(prompt);
	open_files(prompt);
	free_tokens(token);
	return (0);
}



