/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: YonathanetSarah <YonathanetSarah@studen    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 18:04:45 by jbensimo          #+#    #+#             */
/*   Updated: 2025/04/27 19:02:18 by YonathanetS      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "minishell.h"

// builtin_cd.c
void	error_too_many_arg(void);
void	error_no_file_folder(char *path);
int		replace_pwd(char **env, char *cwd);
int		replace_old_pwd(char **env, char *old_pwd);
int		builtin_cd(t_cmd *cmd, char **env, t_prompt *prompt);

// builtin_echo.c
int		only_n(char *str);
int		builtin_echo(t_cmd *cmd, t_prompt *prompt);

// builtin_env.c
int		var_is_here(char *var, char **env);
char	**dup_env(char **env);
int		builtin_env(char **env, t_prompt *prompt);

// builtin_exit.c
void	error_numeric_arg(char *str);
int		is_number(char *str, t_prompt *prompt);
int		builtin_exit(t_cmd *cmd, t_prompt *prompt);

// builtin_export.c
int		find_pos_equal(char *str);
void	print_sorted_tab(char **env);
void	replace_var(char *var, char **env);
void	add_var(char *var, char ***env_ptr);
int		builtin_export(t_cmd *cmd, char ***env, t_prompt *prompt);

// builtin_pwd.c
int		builtin_pwd(t_prompt *prompt);
void	update_pwd(char **env);

// builtin_unset.c
void	error_invalid_var(char *var, char *builtin, t_prompt *prompt);
char	**delete_str(char **tab, char *to_delete);
int		var_is_valid(char *var);
int		builtin_unset(t_cmd *cmd, char ***env, t_prompt *prompt);

// builtin.c
int		is_builtin(t_cmd *cmd);
void	dispatch_builtin(t_prompt *prompt, t_cmd *cmd);
void	exec_builtin(t_prompt *prompt);

#endif
