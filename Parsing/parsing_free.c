/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_free.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 16:51:36 by edaubert          #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/04/18 15:46:58 by edaubert         ###   ########.fr       */
=======
/*   Updated: 2025/04/21 22:03:13 by YonathanetS      ###   ########.fr       */
>>>>>>> Sarah
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// Libère un tableau de chaines
void free_tab(char **tab)
{
    int i = 0;
    if (!tab) return;
    while (tab[i]) free(tab[i++]);
    free(tab);
}

// Libère une liste de tokens
void free_tokens(t_token *tokens)
{
    t_token *tmp;
    while (tokens)
    {
        tmp = tokens;
        tokens = tokens->next;
        free(tmp->value);
        free(tmp);
    }
}
// Libère une commande
void free_cmd(t_cmd *cmd)
{
    int i = 0;
    if (!cmd)
        return;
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

// Libère une liste chaînée de commandes
void free_cmds(t_cmd *cmd)
{
    t_cmd *tmp;
    int   i;

    while (cmd)
    {
        tmp = cmd;
        cmd = cmd->next;

        // libère les fichiers heredoc
        i = 0;
        if (tmp->input_file)
            while (tmp->input_file[i])
                if (ft_strnstr(tmp->input_file[i++], ".heredoc_", 9))
                    unlink(tmp->input_file[i-1]);

        // libère les tableaux d’input/output
        free_tab(tmp->input_file);
        free_tab(tmp->output_file);

        // libère les args
        free_tab(tmp->args);

        // libère le chemin final et path_info.full
        if (tmp->final_path) free(tmp->final_path);
        if (tmp->path_info.full && tmp->path_info.full != tmp->final_path)
            free(tmp->path_info.full);
        free_tab(tmp->path_info.paths);

        // libère la structure
        free(tmp);
    }
}

// Fonction generale pour tt vider
void free_all(t_prompt *prompt, char *error_msg)
{
    int i;
    
    i = 0;
    if (!prompt)
        return;
    if (prompt->input)
        free(prompt->input);
    free_tab(prompt->env);
    free_cmds(prompt->cmd);
    while (prompt->pipes && i < prompt->cmd_count - 1)
        free(prompt->pipes[i++]);
    if (prompt->pipes)
        free(prompt->pipes);
    if (prompt->pids)
        free(prompt->pids);
    if (error_msg)
        ft_putstr_fd(error_msg, STDERR_FILENO);
}
