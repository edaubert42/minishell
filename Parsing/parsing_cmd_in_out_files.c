/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_cmd_in_out_files.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 11:37:06 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/22 19:29:41 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

void	define_infile_outfile(t_prompt *prompt)
{
	t_cmd	*cur;

	cur = prompt->cmd;
	while (cur)
	{
		if (cur->input_file && cur->input_file[0])
			cur->infile.name = last_string(cur->input_file);
		if (cur->output_file && cur->output_file[0])
			cur->outfile.name = last_string(cur->output_file);
		cur = cur->next;
	}
}

char	**add_file_names(char **files, char *file)
{
	int		i;
	char	**new;
	
	// Compter la taille actuelle
	i = 0;
	while (files && files[i])
		i++;

	// Allouer +1 pour le nouveau +1 pour le NULL
	new = malloc(sizeof(char *) * (i + 2));
	if (!new)
		return (NULL);

	// Copier l'ancien contenu
	i = 0;
	while (files && files[i])
	{
		new[i] = files[i];
		i++;
	}
	// Ajouter le nouveau fichier
	new[i++] = ft_strdup(file);
	new[i] = NULL;

	free(files);
	return (new);
}

int	add_files_in_out(t_token *token, t_token *cur, t_cmd *cur_cmd, t_prompt *prompt)
{
	(void)prompt;
	(void)token;
	if (cur->type == FILE_IN_NAME)
		cur_cmd->input_file = add_file_names(cur_cmd->input_file, cur->value);
	else if (cur->type == FILE_OUT_NAME)
	{
		cur_cmd->output_file = add_file_names(cur_cmd->output_file, cur->value);
		cur_cmd->append_mode = 0;
	}
	else if (cur->type == FILE_APPEND_NAME)
	{
		cur_cmd->output_file = add_file_names(cur_cmd->output_file, cur->value);
		cur_cmd->append_mode = 1;
	}
	else if (cur->type == HEREDOC_DELIM)
	{
		cur_cmd->heredoc_delim = ft_strdup(cur->value);
		char *tmp_name = generate_heredoc_name(prompt);
		char *final_delim = NULL;
		final_delim = ft_strdup(cur_cmd->heredoc_delim);
		int hd_ret = create_heredoc(final_delim, tmp_name, prompt);
		free(final_delim);
		(void)hd_ret;
		// if (g_signal == SIGINT)
		// {
		// 	prompt->heredoc_interrupted = 1;
		// 	free(tmp_name);
		// 	free_tokens(token);
		// 	return (130);
		// }
		// else if (hd_ret == 0)
		// {
		// 	prompt->heredoc_interrupted = 0;
		// 	// cur_cmd->input_file = add_file_names(cur_cmd->input_file, tmp_name);
		// 	// cur_cmd->first_file_type = 1;
		// }

		ft_strreplace(&cur_cmd->heredoc_delim, cur->value);
		free(tmp_name);
	}
	return (0);
}

		// char *tmp_name = generate_heredoc_name(prompt);
		// if (!tmp_name)
		// 	return (1);

		// // ✅ Sécurité : vérifier si args[3] existe avant d’y accéder
		// char *final_delim = NULL;
		// int count = 0;

		// if (prompt->cmd && prompt->cmd->args)
		// {
		// 	while (prompt->cmd->args[count])
		// 		count++;
		// 	if (count > 3)
		// 		final_delim = ft_strdup(prompt->cmd->args[3]);
		// }
		// if (!final_delim)
		// 	final_delim = resolve_heredoc_delimiter(prompt, cur->value);
		
		// // final_delim = cur_cmd->heredoc_delim;
		// int hd_ret = create_heredoc(final_delim, tmp_name, prompt);
		// free(final_delim);

		// if (hd_ret == 130)
		// {
		// 	prompt->heredoc_interrupted = 1;
		// 	free(tmp_name);
		// 	return (130);
		// }
		// else if (hd_ret == 0)
		// {
		// 	prompt->heredoc_interrupted = 0;
		// 	cur_cmd->input_file = add_file_names(cur_cmd->input_file, tmp_name);
		// 	cur_cmd->first_file_type = 1;
		// }

		// ft_strreplace(&cur_cmd->heredoc_delim, cur->value);
		// free(tmp_name);








int	count_files(t_token *token, int type)
{
	int		infiles;
	int		outfiles;
	t_token	*cur;

	infiles = 0;
	outfiles = 0;
	cur = token;
	while (cur)
	{
		if (cur->type == PIPE)
			break ;
		if (cur->type == FILE_IN_NAME)
			infiles++;
		if (cur->type == FILE_OUT_NAME || cur->type == FILE_APPEND_NAME)
			outfiles++;
		cur = cur->next;
	}
	if (type == FILE_IN_NAME)
		return (infiles);
	else
		return (outfiles);
}

void	init_files(t_cmd **cmd, t_token *token)
{
	int		infiles;
	int		outfiles;
	t_cmd	*cur;
	t_token	*cur_token;

	cur = *cmd;
	cur_token = token;
	while (cur && cur_token)
	{
		infiles = 0;
		outfiles = 0;
		if (cur_token && cur_token->type == PIPE)
			cur_token = cur_token->next;
		infiles = count_files(cur_token, FILE_IN_NAME);
		outfiles = count_files(cur_token, FILE_OUT_NAME);
		if (infiles)
			cur->input_file = ft_calloc(infiles + 1, sizeof(char *));
		if (outfiles)
			cur->output_file = ft_calloc(outfiles + 1, sizeof(char *));
		while (cur_token && cur_token->type != PIPE)
			cur_token = cur_token->next;
		cur = cur->next;
	}
}
