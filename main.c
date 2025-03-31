/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 17:36:07 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/31 12:55:00 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/parsing.h"

// if (!input) => qd readline recoit un ctrl + D, il renvoie NULL
// if (*input) => pour sauvegarder l'historique, il faut utiliser add_history
// if (strcmp(input, "exit") == 0) => si je tape "exit", je quitte le shell

int	main(void)
{
	t_prompt	prompt;

	init_prompt(prompt);
	setup_signals();
	while (prompt.running)
	{
		prompt.input = readline("minishell> ");
		if (!prompt.input)
		{
			ft_putstr_fd("exit\n", STDOUT_FILENO);
			break ;
		}
		if (g_signal == SIGINT)
			prompt.exit_code = 130;
		if (*prompt.input)
			add_history(prompt.input);
		printf("Le texte qui a été entré est : %s\n", prompt.input);
		if (ft_strncmp(prompt.input, "exit", 4) == 0)
			prompt.running = 0;
		if (prompt.input)
			free(prompt.input);
	}
	rl_clear_history();
	return (0);
}
