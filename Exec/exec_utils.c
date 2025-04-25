/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/25 16:13:03 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

#include "includes/minishell.h"

// Vérifie si un pointeur est NULL, sinon quitte avec message d'erreur
void if_not(void *ptr, t_cmd *cmd, char *msg)
{
    if (!ptr)
        exit_error(cmd, msg);
}

// Vérifie si un appel système a échoué (retour -1), sinon quitte
void if_not_int(int status, const char *what, t_prompt *prompt)
{
    if (status < 0)
    {
        report_error(what, prompt);
        exit(EXIT_FAILURE);
    }
}

// Affiche un message d'erreur et libère la mémoire si nécessaire
void exit_error(t_cmd *cmd, char *msg)
{
    if (msg)
        ft_putstr_fd(msg, STDERR_FILENO);
    if (cmd && cmd->cmd_free == 0)
    {
        free_cmd(cmd);
        cmd->cmd_free = 1;
        free(cmd);
    }
    exit(EXIT_FAILURE);
}

// Ouvre un fichier en lecture seule
void open_infile(t_file *f)
{
    if (f->fd > 0 && f->fd != STDIN_FILENO)
    {
        if (close(f->fd) == -1)
            exit_error(NULL, "Error: close old infile\n");
    }
    f->fd = open(f->name, O_RDONLY);
    if (f->fd < 0)
    {
        report_error(f->name, NULL);
        f->fd = -1; // important : fd invalide mais pas de _exit
    }
}



// Ouvre ou crée un fichier en écriture
void open_outfile(t_file *f, int append_mode)
{
    int flags;

    if (f->fd > 0 && f->fd != STDOUT_FILENO)
    {
        if (close(f->fd) == -1)
            exit_error(NULL, "Error: close old outfile\n");
    }
    if (append_mode)
        flags = O_WRONLY | O_CREAT | O_APPEND;
    else
        flags = O_WRONLY | O_CREAT | O_TRUNC;

    f->fd = open(f->name, flags, 0644);
    if (f->fd < 0)
    {
        report_error(f->name, NULL);
        f->fd = -1;
    }
}



// Ferme un fichier si valide
void close_file(t_file *f)
{
    if (!f)
        return;
    if (f->fd >= 0 && f->fd != STDOUT_FILENO && f->fd != STDIN_FILENO)
    {
        if (close(f->fd) == -1)
            perror("Error: close failed");
        f->fd = -1;
    }
}

// Affiche "minishell: <what>: <strerror>" et ajuste prompt->exit_code
int report_error(const char *what, t_prompt *prompt)
{
    int err = errno;
    ft_putstr_fd("minishell: ", STDERR_FILENO);
    ft_putstr_fd((char *)what, STDERR_FILENO);
    ft_putstr_fd(": ", STDERR_FILENO);
    ft_putendl_fd(strerror(err), STDERR_FILENO);

    if (prompt)
    {
        if (err == EACCES)
            prompt->exit_code = 126;
        else if (err == ENOENT)
            prompt->exit_code = 127;
        else
            prompt->exit_code = err;
    }
    return -1;
}

// Affiche "minishell: <cmd>: command not found"
void report_cmd_not_found(const char *cmd, t_prompt *prompt)
{
    ft_putstr_fd("minishell: ", STDERR_FILENO);
    ft_putstr_fd((char *)cmd, STDERR_FILENO);
    ft_putstr_fd(": command not found\n", STDERR_FILENO);
    if (prompt)
        prompt->exit_code = 127;
}

