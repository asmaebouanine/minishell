/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/25 15:53:58 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 16:04:03 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	g_signal = 0;

int	check_quotes(char *line)
{
	int	quote_type;
	int	i;

	(1) && (quote_type = 0, i = 0);
	while (line[i])
	{
		if (quote_type == 0)
		{
			if (line[i] == '\'')
				quote_type = 1;
			else if (line[i] == '"')
				quote_type = 2;
		}
		else if (quote_type == 1 && line[i] == '\'')
			quote_type = 0;
		else if (quote_type == 2 && line[i] == '"')
			quote_type = 0;
		i++;
	}
	if (quote_type != 0)
	{
		printf("Syntax error: unclosed quote\n");
		return (1);
	}
	return (0);
}

void	handle_sigint(int sig)
{
	(void)sig;
	g_signal = 1;
	write (STDOUT_FILENO, "\n", 1);
	rl_replace_line("", 0);
	rl_on_new_line();
	rl_redisplay();
}

int	process_line(t_env *n_env, char *line)
{
	t_list	*token;
	t_mini	*head;

	if (g_signal)
		exit_status(1, 0);
	g_signal = 0;
	add_history(line);
	skip_spaces(&line);
	if (check_quotes(line))
		return (exit_status(258, 0), 1);
	token = tokenize(line);
	if (validate_syntax(token))
		return (exit_status(258, 0), 1);
	ft_expanding(token, n_env);
	head = build_command(token, n_env);
	if (g_signal == CTRL_C)
		head = NULL;
	exit_status(execution(head, n_env), 0);
	(signal(SIGINT, handle_sigint), signal(SIGQUIT, SIG_IGN));
	f_open(NULL, -1, -1, CLOSE);
	return (1);
}

void	new_env(char **env, t_env **n_env)
{
	rl_catch_signals = 0;
	*n_env = make_new_env(env);
	if (!*n_env)
		exit(1);
	(signal(SIGINT, handle_sigint), signal(SIGQUIT, SIG_IGN));
	if (!isatty(0) || !isatty(1))
	{
		write(2, "minishell: stdin is not a tty\n", 30);
		exit(1);
	}
	exit_status(0, 0);
}

int	main(int ac, char **av, char **env)
{
	t_env			*n_env;
	char			*line;
	char			*free_line;

	(void)ac;
	(void)av;
	new_env(env, &n_env);
	printf("hhhh\n");
	while (1)
	{
		line = readline("minishell$ ");
		free_line = ft_strdup(line);
		free(line);
		if (!free_line)
		{
			write(1, "exit\n", 5);
			return (f_open(NULL, -1, -1, CLOSE), exit_status(1, 1));
		}
		if (!process_line(n_env, free_line))
			break ;
	}
	clear_history();
	malloc_gc(0, FREE);
	return (exit_status(1, 1));
}
