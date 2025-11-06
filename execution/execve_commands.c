/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execve_commands.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/12 12:39:45 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 14:58:55 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	handle_redirections(t_mini *head, t_pipex *pip)
{
	if (head->in_fd == -1 || head->out_fd == -1)
		return (1);
	if (head->ambiguous)
		return (-1);
	if (head->in_fd != -2)
		(dup2(head->in_fd, STDIN_FILENO), close(head->in_fd));
	else if (pip->old_fd != -1)
		(dup2(pip->old_fd, STDIN_FILENO), close(pip->old_fd));
	if (head->out_fd != -2)
		(dup2(head->out_fd, STDOUT_FILENO), close(head->out_fd));
	else if (head->next)
	{
		close(pip->pipe_fd[0]);
		dup2(pip->pipe_fd[1], STDOUT_FILENO);
		close(pip->pipe_fd[1]);
	}
	return (0);
}

void	execve_commands(t_pipex *pip, t_mini *head, t_env *env)
{
	char	**commands;
	char	**arr;

	arr = convert_env_to_arr(env);
	commands = split_commands(head->cmd, pip, env);
	execve(pip->path, commands, arr);
	if (commands && commands[0])
	{
		write(2, "minishell : ", 12);
		write(2, commands[0], ft_strlen(commands[0]));
		write(2, ": command not found\n", 20);
		exit_status(127, 0);
		exit(127);
	}
	exit_status(0, 0);
	exit (0);
}

int	cmd(t_mini *head, t_env *env, t_pipex *pip)
{
	head->id = fork();
	if (head->id == -1)
		return (perror("fork"), exit_status(1, 0));
	if (head->id == 0)
	{
		(signal(SIGINT, SIG_DFL), signal(SIGQUIT, SIG_DFL));
		if (handle_redirections(head, pip) != 0)
		{
			if (handle_redirections(head, pip) == -1)
				printf("minishell: %s: ambiguous redirect\n", head->out_file);
			else
			{
				if (head->in_file)
					check_is_directory(head->in_file, 1);
				else
					check_is_directory(head->out_file, 1);
			}
			(exit_status(1, 0), exit(exit_status(1, 1)));
		}
		else if (!is_builtin(head->first_cmd))
			(exec_builtin(head, env), exit(exit_status(1, 1)));
		else
			execve_commands(pip, head, env);
	}
	return (0);
}

void	run_all_cmd(t_mini *head, t_env *env, t_pipex *pip)
{
	signal(SIGINT, SIG_IGN);
	pip->old_fd = -1;
	while (head)
	{
		if (head->next && pipe(pip->pipe_fd) == -1)
		{
			(perror("pipe"), exit_status(1, 0));
			return ;
		}
		if (cmd(head, env, pip))
			break ;
		if (pip->old_fd != -1)
			close(pip->old_fd);
		if (head->next)
			(close(pip->pipe_fd[1]), pip->old_fd = pip->pipe_fd[0]);
		head = head->next;
	}
}

int	execution(t_mini *head, t_env *env)
{
	t_mini	*tmp;
	t_pipex	pip;
	int		status;
	int		pid;

	if (!head)
		return (1);
	tmp = head;
	pip.save_in = dup(0);
	pip.save_out = dup(1);
	if (ft_lstsize(head) == 1 && !is_builtin(head->first_cmd))
		status = execute_one_builtin(head, env, &pip);
	else
		run_all_cmd(head, env, &pip);
	while (tmp)
	{
		pid = waitpid(tmp->id, &status, 0);
		if (tmp->id == pid)
			status = status_exit(status);
		tmp = tmp->next;
	}
	(dup2(pip.save_in, 0), close(pip.save_in));
	(dup2(pip.save_out, 1), close(pip.save_out));
	return (status);
}
