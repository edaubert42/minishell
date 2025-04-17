/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 18:04:45 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/17 10:55:37 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "minishell.h"

int		builtin_cd(t_cmd *cmd, char **env);
int		builtin_echo(t_cmd *cmd, t_prompt *prompt);
int		builtin_env(char **env);
int		builtin_exit(t_cmd *cmd, t_prompt *prompt);
int		builtin_export(t_cmd *cmd, char ***env);
int		builtin_pwd(t_cmd *cmd);
int		builtin_unset(t_cmd *cmd, char ***env);
int		is_builtin(t_cmd *cmd);
void	exec_builtin(t_prompt *prompt);
void	dispatch_builtin(t_prompt *prompt);
char	**dup_env(char **env);
int		var_is_here(char *var, char **env);
int		var_is_valid(char *var);
int		find_pos_equal(char *str);

#endif
