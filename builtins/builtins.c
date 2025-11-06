/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/07 18:06:27 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 12:58:26 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	exec_builtin(t_mini *head, t_env *env)
{
	if (ft_strcmp(head->cmd[0], "echo") == 0)
		return (ft_echo(head->cmd));
	if (ft_strcmp(head->cmd[0], "cd") == 0)
		return (ft_cd(head->cmd, env));
	if (ft_strcmp(head->cmd[0], "pwd") == 0)
		return (ft_pwd(env, 1));
	if (ft_strcmp(head->cmd[0], "export") == 0)
		return (ft_export(head->cmd, &env));
	if (ft_strcmp(head->cmd[0], "unset") == 0)
		return (ft_unset(head->cmd, &env));
	if (ft_strcmp(head->cmd[0], "env") == 0)
		return (ft_env(head->cmd, &env));
	if (ft_strcmp(head->cmd[0], "exit") == 0)
		return (ft_exit(head->cmd, head));
	return (1);
}

int	is_builtin(char *cmd)
{
	if (!cmd)
		return (1);
	if (ft_strcmp(cmd, "echo") == 0)
		return (0);
	if (ft_strcmp(cmd, "cd") == 0)
		return (0);
	if (ft_strcmp(cmd, "pwd") == 0)
		return (0);
	if (ft_strcmp(cmd, "export") == 0)
		return (0);
	if (ft_strcmp(cmd, "unset") == 0)
		return (0);
	if (ft_strcmp(cmd, "env") == 0)
		return (0);
	if (ft_strcmp(cmd, "exit") == 0)
		return (0);
	return (1);
}
