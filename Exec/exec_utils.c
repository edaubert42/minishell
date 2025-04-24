/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/21 09:59:46 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/24 18:41:23 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// Vérifie si un pointeur est NULL, sinon quitte avec message d'erreur
// - Utilisé pour contrôler les malloc, strdup, split...
void	if_not(void *ptr, t_cmd *cmd, char *msg)
{
	if (!ptr)
		exit_error(cmd, msg);
}

// Vérifie si un appel système a échoué (retour -1), sinon quitte
// - Utilisé pour open, dup2, close, etc.
void	if_not_int(int status, t_cmd *cmd, char *msg)
{
	if (status == -1)
		exit_error(cmd, msg);
}

// Affiche un message d'erreur et libère la mémoire si nécessaire
// - Vérifie si la commande est déjà free pour éviter double free
// - Utilisé dans toutes les erreurs fatales
void	exit_error(t_cmd *cmd, char *msg)
{
	if (!msg)
		ft_putstr_fd(msg, 2);
	if (cmd && cmd->cmd_free == 0)
	{
		free_cmd(cmd);
		cmd->cmd_free = 1;
		free(cmd);
	}
	exit(EXIT_FAILURE);
}

// Ouvre un fichier en lecture seule et stocke son descripteur dans la struct
// - Quitte le programme si l'ouverture échoue
void open_infile(t_file *f)
{
    f->fd = open(f->name, O_RDONLY);
    if_not_int(f->fd != -1, NULL, "Error: cannot open infile");
}

// Ouvre (ou crée) un fichier en écriture et le tronque
// - Quitte le programme si l'ouverture échoue
void open_outfile(t_file *f)
{
    f->fd = open(f->name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if_not_int(f->fd != -1, NULL, "Error: cannot open or create outfile");
}

// Ferme un fichier si son descripteur est valide (> 0)
void	close_file(t_file *f)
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
