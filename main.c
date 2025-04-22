/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jbensimo <jbensimo@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 17:36:07 by edaubert          #+#    #+#             */
/*   Updated: 2025/04/22 19:18:05 by jbensimo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


// if (!input) => qd readline recoit un ctrl + D, il renvoie NULL
// if (*input) => pour sauvegarder l'historique, il faut utiliser add_history
// if (strcmp(input, "exit") == 0) => si je tape "exit", je quitte le shell

#include "includes/minishell.h"

int	g_signal = 0;
int	g_exit = 0;

void	init_prompt(t_prompt *prompt, int ac, char **av, char **env)
{
	if (ac > 1 || av[1] || !env || !*env)
	{
		ft_putstr_fd("They should be no arguments !\n", STDERR_FILENO);
		exit(1);
	}
	if (!env || !*env)
	{
		ft_putstr_fd("There is no environment !\n", STDERR_FILENO);
		exit(1);
	}
	// prompt = ft_calloc(1, sizeof(t_prompt));
	prompt->env = dup_env(env);
	prompt->pid_minishell = getpid();
	prompt->running = 1;
	prompt->cmd = NULL;
	prompt->pipes = NULL;
	prompt->cmd_count = 0;
	prompt->pid_minishell = 0;
	prompt->pids = 0;
	prompt->input = NULL;
	prompt->exit_code = 0;
	prompt->heredoc_index = 0;
	prompt->heredoc_interrupted = 0;
	setup_signals();
}

int	main(int ac, char **av, char **env)
{
	t_prompt	prompt;

	init_prompt(&prompt, ac, av, env);
	while (prompt.running)
	{
		prompt.input = readline("minishell> ");
		if (g_signal == SIGINT)
		{
			prompt.exit_code = 128 + SIGINT;
			g_signal = 0;
		}
		if (!prompt.input)
		{	
			free_all(&prompt, "exit\n");
			exit (1);
		}
		if (!*prompt.input || check_unclosed_quotes(&prompt) == -1
			|| check_required_char(&prompt) == -1)
		{	
			free(prompt.input);
			prompt.input = NULL;
			continue ;
		}
		if (*prompt.input)
			add_history(prompt.input);
		if (parse_input(&prompt))
			continue ;
		// print_cmd(prompt.cmd);
		if (prompt.heredoc_interrupted == 1)
		{
			// free_tokens(token);
			continue ;
		}
		execute(&prompt);
		// printf("[**INPUT**]%s[**STOP**]\n", prompt.input);
		if (ft_strncmp(prompt.input, "exit", 5) == 0)
			prompt.running = 0;
		if (prompt.input)
		{	
			free(prompt.input);
			prompt.input = NULL;
		}
	}
	rl_clear_history();
	free_all(&prompt, NULL);
	return (prompt.exit_code);
}
