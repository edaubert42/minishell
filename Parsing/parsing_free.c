/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_free.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 16:51:36 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/01 21:57:21 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
		return ;
	while (tab[i])
	{	
		free(tab[i]);
		tab[i] = NULL;
		i++;
	}
	free(tab);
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

void	free_cmd(t_cmd *cmd)
{
	int	i;

	i = 0;
	if (!cmd)
		return ;
	if (cmd->input_file)
	{
		while (cmd->input_file[i])
			free(cmd->input_file[i++]);
		free(cmd->input_file);
	}
	if (cmd->output_file)
	{
		i = 0;
		while (cmd->output_file[i])
			free(cmd->output_file[i++]);
		free(cmd->output_file);
	}
	free_tab(cmd->args);
	if (cmd->final_path)
		free(cmd->final_path);
	if (cmd->path_info.paths)
		free_tab(cmd->path_info.paths);
	if (cmd->path_info.full && cmd->path_info.full != cmd->final_path)
		free(cmd->path_info.full);
}

void	free_cmds(t_cmd *cmd)
{
	t_cmd	*tmp;
	int		i;

	while (cmd)
	{
		tmp = cmd;
		cmd = cmd->next;
		i = -1;
		if (tmp->input_file)
		{
			while (tmp->input_file[++i])
				if (ft_strnstr(tmp->input_file[i], ".heredoc_", 9))
					unlink(tmp->input_file[i]);
		}
		free_tab(tmp->input_file);
		free_tab(tmp->output_file);
		free_tab(tmp->args);
		if (tmp->final_path)
			free(tmp->final_path);
		if (tmp->path_info.full && tmp->path_info.full != tmp->final_path)
			free(tmp->path_info.full);
		free_tab(tmp->path_info.paths);
		free(tmp);
	}
}

void	free_all(t_prompt *prompt, char *error_msg)
{
	if (!prompt)
		return ;
	if (prompt->input)
		free(prompt->input);
	if (prompt->env)
		free_tab(prompt->env);
	if (prompt->cmd)
		free_cmds(prompt->cmd);
	if (prompt->pids)
		free(prompt->pids);
	if (error_msg)
		ft_putstr_fd(error_msg, STDERR_FILENO);
	prompt->input = NULL;
	prompt->cmd = NULL;
	prompt = NULL;
}
