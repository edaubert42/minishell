/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_external.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:19:19 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/25 15:12:30 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// Vérifie si le nom contient un '/' (chemin explicite)
static int is_explicit_path(const char *name)
{
    return (name && ft_strchr(name, '/') != NULL);
}

// Affiche l'erreur d'exécution et quitte avec le code approprié
void handle_exec_error(const char *cmd_name)
{
    int err = errno;
    report_error(cmd_name, NULL);
    if (err == ENOENT)
        _exit(127);
    if (err == EACCES || err == EISDIR)
        _exit(126);
    _exit(EXIT_FAILURE);
}

// Configure les redirections d'entrée et de sortie
static void setup_redirections(t_cmd *cmd)
{
    int fd;
    int i;

    if (cmd->input_file)
    {
        i = 0;
        while (cmd->input_file[i])
        {
            fd = open(cmd->input_file[i], O_RDONLY);
            if (fd < 0)
            {
                report_error(cmd->input_file[i], NULL);
                _exit(1);
            }
            if (i == 0)
                dup2(fd, STDIN_FILENO);
            close(fd);
            i++;
        }
    }

    if (cmd->output_file)
    {
        int flags;
        if (cmd->append_mode)
            flags = O_WRONLY | O_CREAT | O_APPEND;
        else
            flags = O_WRONLY | O_CREAT | O_TRUNC;

        i = 0;
        while (cmd->output_file[i])
        {
            fd = open(cmd->output_file[i], flags, 0644);
            if (fd < 0)
            {
                report_error(cmd->output_file[i], NULL);
                _exit(1);
            }
            if (cmd->output_file[i + 1] == NULL)
                dup2(fd, STDOUT_FILENO);
            close(fd);
            i++;
        }
    }
}

// Vérifie un chemin explicite
static int check_explicit_path(const char *path, const char *name, t_prompt *prompt)
{
    struct stat st;

    if (stat(path, &st) < 0)
    {
        report_error(name, prompt);
        return (1);
    }
    if (S_ISDIR(st.st_mode))
    {
        errno = EISDIR;                 // 🛠️ FORCER l'erreur pour report_error
        report_error(name, prompt);
        prompt->exit_code = 126;
        return (1);
    }
    if (access(path, X_OK) < 0)
    {
        report_error(name, prompt);
        prompt->exit_code = 126;
        return (1);
    }
    return (0);
}


// Vérifie si un répertoire est trouvé dans le PATH
static int check_directory_in_path(const char *path, const char *name, t_prompt *prompt)
{
    struct stat st;

    if (stat(path, &st) == 0 && S_ISDIR(st.st_mode))
    {
        report_cmd_not_found(name, prompt);
        return (1);
    }
    return (0);
}

// Exécute une commande externe
void exec_external(t_cmd *cmd, t_prompt *prompt)
{
    char *name;
    char *path;
    pid_t pid;
    int status;

    if (!cmd->args || !(name = cmd->args[0]) || name[0] == '\0')
    {
        prompt->exit_code = 0;
        return;
    }

    if (is_explicit_path(name))
        path = name;
    else if (cmd->final_path)
        path = cmd->final_path;
    else
    {
        report_cmd_not_found(name, prompt);
        return;
    }

    if (is_explicit_path(name))
    {
        if (check_explicit_path(path, name, prompt))
            return;
    }
    else
    {
        if (check_directory_in_path(path, name, prompt))
            return;
    }

    if_not_int((pid = fork()) != -1, "fork", prompt);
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
