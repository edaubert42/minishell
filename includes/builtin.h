/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/25 10:30:34 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/28 13:59:04 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTIN_H
# define BUILTIN_H

# include "parsing.h"
# include <limits.h>

char	**dup_env(char **env);
int		var_is_here(char *var, char **env);
int		var_is_valid(char *var);

#endif