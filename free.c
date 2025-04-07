/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
<<<<<<< HEAD
/*   Created: 2025/03/21 10:02:48 by jbensimo          #+#    #+#             */
/*   Updated: 2025/03/21 16:05:28 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/exec.h"

void	free_tab(char **tab)
{
	int	i = 0;

	if (!tab)
		return;
	while (tab[i])
	{
		free(tab[i]);
		tab[i] = NULL;
		i++;
	}
	free(tab);
}

void	free_cmd(t_cmd *cmd)
{
	if (cmd->cmd_user)
		free(cmd->cmd_user);
	if (cmd->args)
		free_tab(cmd->args);
	if (cmd->final_path)
		free(cmd->final_path);
	if (cmd->path_info.paths)
		free_tab(cmd->path_info.paths);
	// pas besoin de free path_info.raw (pointe dans envp)
	if (cmd->path_info.full && cmd->path_info.full != cmd->final_path)
		free(cmd->path_info.full);
}
=======
/*   Created: 2025/04/01 16:01:43 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/01 17:56:47 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

void	free_all(t_prompt *prompt, char *error_msg)
{
	if (!prompt)
		return ;
	if (prompt->input)
		free(prompt->input);
	if (prompt->env)
		free_tab(prompt->env);
	if (prompt->cmd->args)
		free_cmds(prompt->cmd);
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
		free(tmp);
		tmp = next;
	}
}

char	**free_tab(char **tab)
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
>>>>>>> Edouard
