/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_all.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/01 16:32:03 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/15 21:29:41 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

char	*dup_without_quotes(char *to_dup)
{
	int		i;
	int		j;
	int		new_len;
	char	*new_str;

	if (!to_dup)
		return (NULL);
	/* Calculer la longueur de la nouvelle chaîne en ignorant les quotes */
	new_len = 0;
	i = 0;
	while (to_dup[i])
	{
		if (to_dup[i] != '"' && to_dup[i] != '\'')
			new_len++;
		i++;
	}
	/* Allouer la nouvelle chaîne avec espace pour le '\0' */
	new_str = malloc(new_len + 1);
	if (!new_str)
		return (NULL);
	/* Copier les caractères non-quote dans la nouvelle chaîne */
	i = 0;
	j = 0;
	while (to_dup[i])
	{
		if (to_dup[i] != '"' && to_dup[i] != '\'')
		{
			new_str[j] = to_dup[i];
			j++;
		}
		i++;
	}
	new_str[j] = '\0';
	return (new_str);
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
			if (ft_strchr(cur_cmd->args[i], '\'') || ft_strchr(cur_cmd->args[i], '"'))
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

void	parse_input(t_prompt *prompt)
{
	t_token	*token;

	token = NULL;
	if (prompt->cmd)
	{
		free_cmds(prompt->cmd);
		prompt->cmd = NULL;
	}
	parse_spaces_quotes(prompt->input, &token);
	parse_special_char(&token);
	handle_var(&token, prompt);
	token_type_operator(token);
	token_type_args_files(token);
	// print_list(token);
	if (parse_error(token) == -1)
		return (free_tokens(token));
	define_cmds(&prompt->cmd, token);
	remove_quotes(prompt);
	count_cmds(prompt);
	// printf("nombre de commandes : %d\n", prompt->cmd_count);
	count_args(prompt);
	define_infile_outfile(prompt);
	open_files(prompt);
	free_tokens(token);
}
