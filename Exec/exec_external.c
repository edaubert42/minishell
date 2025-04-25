/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:19:19 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/25 11:14:10 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"


// Vérifie si le nom contient un '/' (chemin explicite)
static int is_explicit_path(const char *name)
{
    return (name && ft_strchr(name, '/') != NULL);
}

// Affiche un message d'erreur et termine le processus fils selon errno
void handle_exec_error(const char *cmd_name)
{
    if (errno == ENOENT)
    {
        ft_putstr_fd("minishell: ", STDERR_FILENO);
        ft_putstr_fd((char *)cmd_name, STDERR_FILENO);
        ft_putstr_fd(": command not found\n", STDERR_FILENO);
        _exit(127);
    }
    if (errno == EACCES)
    {
        ft_putstr_fd("minishell: ", STDERR_FILENO);
        ft_putstr_fd((char *)cmd_name, STDERR_FILENO);
        ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
        _exit(126);
    }
    if (errno == EISDIR)
    {
        ft_putstr_fd("minishell: ", STDERR_FILENO);
        ft_putstr_fd((char *)cmd_name, STDERR_FILENO);
        ft_putstr_fd(": is a directory\n", STDERR_FILENO);
        _exit(126);
    }
    // Cas générique : perror
    ft_putstr_fd("minishell: ", STDERR_FILENO);
    ft_putstr_fd((char *)cmd_name, STDERR_FILENO);
    ft_putstr_fd(": ", STDERR_FILENO);
    perror("");
    _exit(EXIT_FAILURE);
}

// Configure les redirections d'entrée et de sortie
static void setup_redirections(t_cmd *cmd)
{
    int fd;

    // Redirections d'entrée
    if (cmd->input_file)
    {
        for (int i = 0; cmd->input_file[i]; i++)
        {
            fd = open(cmd->input_file[i], O_RDONLY);
            if (fd < 0)
            {
                ft_putstr_fd("minishell: ", STDERR_FILENO);
                ft_putstr_fd(cmd->input_file[i], STDERR_FILENO);
                ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
                _exit(1);
            }
            if (i == 0)
                dup2(fd, STDIN_FILENO);
            close(fd);
        }
    }

    // Redirections de sortie
    if (cmd->output_file)
    {
        int flags;
        for (int i = 0; cmd->output_file[i]; i++)
        {
            flags = cmd->append_mode ? (O_WRONLY | O_CREAT | O_APPEND)
                                     : (O_WRONLY | O_CREAT | O_TRUNC);
            fd = open(cmd->output_file[i], flags, 0644);
            if (fd < 0)
            {
                ft_putstr_fd("minishell: ", STDERR_FILENO);
                ft_putstr_fd(cmd->output_file[i], STDERR_FILENO);
                ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
                _exit(1);
            }
            if (cmd->output_file[i + 1] == NULL)
                dup2(fd, STDOUT_FILENO);
            close(fd);
        }
    }
}

// Exécute une commande externe en gérant chemins et erreurs
void exec_external(t_cmd *cmd, t_prompt *prompt)
{
    char        *name;
    char        *path;
    struct stat st;
    pid_t       pid;
    int         status;

    // Cas commande vide ($EMPTY ou pas d'arguments)
    if (!cmd->args || !(name = cmd->args[0]) || name[0] == '\0')
    {
        prompt->exit_code = 0;
        return;
    }

    // Détermination du chemin d'exécution
    if (is_explicit_path(name))
        path = name;
    else if (cmd->final_path)
        path = cmd->final_path;
    else
    {
        ft_putstr_fd("minishell: ", STDERR_FILENO);
        ft_putstr_fd(name, STDERR_FILENO);
        ft_putstr_fd(": command not found\n", STDERR_FILENO);
        prompt->exit_code = 127;
        return;
    }

    // Vérifications pour chemins explicites
    if (is_explicit_path(name))
    {
        if (stat(path, &st) < 0)
        {
            ft_putstr_fd("minishell: ", STDERR_FILENO);
            ft_putstr_fd(name, STDERR_FILENO);
            ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
            prompt->exit_code = 127;
            return;
        }
        if (S_ISDIR(st.st_mode))
        {
            ft_putstr_fd("minishell: ", STDERR_FILENO);
            ft_putstr_fd(name, STDERR_FILENO);
            ft_putstr_fd(": is a directory\n", STDERR_FILENO);
            prompt->exit_code = 126;
            return;
        }
        if (access(path, X_OK) < 0)
        {
            ft_putstr_fd("minishell: ", STDERR_FILENO);
            ft_putstr_fd(name, STDERR_FILENO);
            ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
            prompt->exit_code = 126;
            return;
        }
    }
    else
    {
        // Détection de répertoire dans PATH
        if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
        {
            ft_putstr_fd("minishell: ", STDERR_FILENO);
            ft_putstr_fd(name, STDERR_FILENO);
            ft_putstr_fd(": command not found\n", STDERR_FILENO);
            prompt->exit_code = 127;
            return;
        }
    }

    // Création du processus fils et exécution
    if_not_int((pid = fork()) != -1, cmd, "Erreur : fork");
    if (pid == 0)
    {
        setup_redirections(cmd);
        execve(path, cmd->args, prompt->env);
        handle_exec_error(name);
    }
    else
    {
        waitpid(pid, &status, 0);
        if (WIFEXITED(status))
            prompt->exit_code = WEXITSTATUS(status);
        else if (WIFSIGNALED(status))
            prompt->exit_code = 128 + WTERMSIG(status);
    }
}
