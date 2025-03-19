/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 17:36:07 by edaubert          #+#    #+#             */
/*   Updated: 2025/03/12 18:29:03 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"

// if (!input) => qd readline recoit un ctrl + D, il renvoie NULL
// if (*input) => pour sauvegarder l'historique, il faut utiliser add_history
// if (strcmp(input, "exit") == 0) => si je tape "exit", je quitte le shell

// int	main(void)
// {
// 	char	*input;
// 	int		running;

// 	running = 1;
// 	while (running)
// 	{
// 		input = readline("minishell> ");
// 		if (!input)
// 		{
// 			printf("Je quitte le shell\n");
// 			break ;
// 		}
// 		if (*input)
// 			add_history(input);
// 		printf("Le texte qui a été entré est : %s\n", input);
// 		if (strcmp(input, "exit") == 0)
// 			running = 0;
// 		free(input);
// 	}
// 	rl_clear_history();
// 	return (0);
// }
