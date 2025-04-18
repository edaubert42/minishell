/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_free.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 16:51:36 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/18 15:46:58 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	free_all(t_prompt *prompt, char *error_msg)
{
	if (!prompt)
		return ;
	if (prompt->input)
	{	
		free(prompt->input);
		prompt->input = NULL;
	}
	if (prompt->env)
	{	
		free_tab(prompt->env);
		prompt->env = NULL;
	}
	if (prompt->cmd)
	{
		free_cmds(prompt->cmd);
		prompt->cmd = NULL;
	}
	if (error_msg)
		ft_putstr_fd(error_msg, STDERR_FILENO);
}

void	free_cmds(t_cmd *cmd)
{
	t_cmd	*tmp;
	t_cmd	*next;

	tmp = cmd;
	while (tmp)
	{
		next = tmp->next;
		if (tmp->args)
			free_tab(tmp->args);
		if (tmp->input_file)
			free_tab(tmp->input_file);
		if (tmp->output_file)
			free_tab(tmp->output_file);
		if (tmp->heredoc_delim)
			free(tmp->heredoc_delim);
		if (tmp->final_path)
			free(tmp->final_path);
		free(tmp);
		tmp = next;
	}
}

char	**free_tab_parsing(char **tab)
{
	int	i;
	int	len;

	if (!tab)
		return (NULL);
	len = 0;
	i = 0;
	while (tab[len])
		len++;
	while (i < len)
		free(tab[i++]);
	free(tab);
	tab = NULL;
	return (tab);
}

void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens;
		tokens = tokens->next;
		free(tmp->value);
		free(tmp);
	}
}
