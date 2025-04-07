/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 18:04:45 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/07 12:38:00 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "minishell.h"
# include "libft.h"

void	builtin_cd(t_cmd *cmd);
void	builtin_echo(t_cmd *cmd);
void	builtin_env(t_cmd *cmd);
void	builtin_exit(t_cmd *cmd);
void	builtin_export(t_cmd *cmd);
void	builtin_pwd(t_cmd *cmd);
void	builtin_unset(t_cmd *cmd);
int		is_builtin(t_cmd *cmd);
void	exec_builtin(t_cmd *cmd);
void	dispatch_builtin(t_cmd *cmd);
char	**dup_env(char **env);
int		var_is_here(char *var, char **env);
int		var_is_valid(char *var);
int		find_pos_equal(char *str);

#endif
