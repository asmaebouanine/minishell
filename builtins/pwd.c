/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/29 16:01:07 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/02 12:07:40 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_pwd(t_env *env, int flag)
{
	char	*pwd;
	char	*get_cwd;

	pwd = NULL;
	if (!env)
		return (exit_status(1, 0));
	pwd = getcwd(NULL, 0);
	get_cwd = ft_strdup(pwd);
	free(pwd);
	pwd = NULL;
	if (!get_cwd)
		get_cwd = get_value_env(env, "PWD");
	if (flag && get_cwd)
	{
		write(1, get_cwd, ft_strlen(get_cwd));
		write(1, "\n", 1);
	}
	return (exit_status(0, 0));
}

void	unset_old_pwd(t_env *env)
{
	t_env	*curr;

	if (!env)
		return ;
	curr = env;
	while (curr)
	{
		if (!ft_strcmp(curr->key, "OLDPWD"))
		{
			free(curr->value);
			curr->value = NULL;
			return ;
		}
		curr = curr->next;
	}
}

void	update_value_env(t_env **env, char *value, char *key)
{
	t_env	*curr;

	curr = *env;
	while (curr)
	{
		if (!ft_strcmp(curr->key, key))
		{
			free(curr->value);
			curr->value = NULL;
			curr->value = ft_strdup(value);
		}
		curr = curr->next;
	}
}

void	update_oldpwd(t_env *env, char *pwd, char *old, int flag)
{
	char	*new;

	if (!env)
		return ;
	new = getcwd(NULL, 0);
	if (!old && !pwd)
		update_value_env(&env, new, "OLDPWD");
	else if (pwd && old && ft_strcmp(old, pwd) != 0)
		update_value_env(&env, old, "OLDPWD");
	else if (pwd && old && pwd[0] == '\0' && pwd == old)
		update_value_env(&env, old, "OLDPWD");
	if (flag)
		update_value_env(&env, new, "PWD");
	free(new);
	new = NULL;
}
