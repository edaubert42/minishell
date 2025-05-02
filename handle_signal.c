/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_signal.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: edaubert <edaubert@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/28 16:21:05 by edaubert          #+#    #+#             */
/*   Updated: 2025/05/02 11:27:50 by edaubert         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/minishell.h"
#include <readline/readline.h>
#include <readline/history.h>

// creation d'une structure sigaction (presente dans signals.h)
// on lui donne la fonction qui va gerer les signaux
// dans sa_flags on met 0 pour avoir le comportement par defaut
// pour SIGQUIT on change le gestionnaire (SIG_IGN => ignore signal)

void	interactive_signal_handler(int sig)
{
	g_signal = sig;
	if (g_signal)
	{
		if (g_signal == SIGINT)
		{
			ft_putstr_fd("\n", STDOUT_FILENO);
			rl_on_new_line();
			rl_replace_line("", 0);
			rl_redisplay();
		}
	}
}

void	execution_signal_handler(int sig)
{
	g_signal = sig;
	if (sig == SIGINT)
		ft_putstr_fd("\n", STDOUT_FILENO);
}

void	setup_interactive_signals(void)
{
	struct sigaction	sa;

	g_signal = 0;
	sa.sa_handler = interactive_signal_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_IGN;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGQUIT, &sa, NULL);
}

void	setup_execution_signals(void)
{
	struct sigaction	sa;

	g_signal = 0;
	sa.sa_handler = execution_signal_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;
	sigaction(SIGINT, &sa, NULL);
	sa.sa_handler = SIG_DFL;
	sigaction(SIGQUIT, &sa, NULL);
}

void	sigint_heredoc_handler(int sig)
{
	g_signal = sig;
	write(STDOUT_FILENO, "^C\n", 3);     // Affiche ^C comme un terminal
	rl_replace_line("", 0);             // Vide la ligne en cours
	rl_done = 1;    
	// if (g_signal == SIGINT)
	// {	
	// 	ft_putstr_fd("\n", STDOUT_FILENO);
	// 	rl_done = 1;
	// 	close_all_fd();
	// }
	// if (g_signal == SIGABRT)
	// {
	// 	ft_putstr_fd("\n", STDOUT_FILENO);
	// 	close_all_fd();
	// }
}
