/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_path.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/02 14:10:05 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 12:59:19 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*find_path(char *cmd, t_env *env)
{
	int		i;
	char	*path;
	char	*command;
	char	**split_env;

	i = 0;
	split_env = NULL;
	path = get_value_env(env, "PATH");
	if (!path)
		exit (check_is_directory(cmd, 1));
	split_env = ft_split(path, ':');
	if (!split_env)
		return (NULL);
	while (cmd && split_env && split_env[i])
	{
		command = ft_strjoin("/", cmd);
		path = ft_strjoin(split_env[i], command);
		if (access(path, X_OK) == 0)
			return (path);
		i++;
	}
	return (NULL);
}

char	**split_commands(char **commands, t_pipex *pip, t_env *env)
{
	struct stat	st;

	if (!commands || !commands[0])
		return (NULL);
	if (stat(commands[0], &st) == 0
		&& (ft_strnstr(commands[0], "/", ft_strlen(commands[0]))
			|| ft_strnstr(commands[0], ".", ft_strlen(commands[0]))))
		if (S_ISDIR(st.st_mode))
			exit(check_is_directory(commands[0], 0));
	if (ft_strchr(&commands[0][0], '/'))
	{
		if (access(commands[0], F_OK) == 0)
		{
			if (access(commands[0], X_OK) == 0)
				pip->path = commands[0];
			else
				exit(permission_err(commands[0], 0));
		}
		else
			exit(check_is_directory(commands[0], 1));
	}
	else
		pip->path = find_path(commands[0], env);
	return (commands);
}

int	execute_one_builtin(t_mini *head, t_env *env, t_pipex *pip)
{
	if (handle_redirections(head, pip))
	{
		if (handle_redirections(head, pip) == -1)
			printf("minishell: name file: ambiguous redirect\n");
		else
		{
			if (head->in_file)
				check_is_directory(head->in_file, 1);
			else
				check_is_directory(head->out_file, 1);
		}
		exit_status(1, 0);
		return (1);
	}
	return (exec_builtin(head, env));
}
