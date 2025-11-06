/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 20:24:20 by wikhamli          #+#    #+#             */
/*   Updated: 2025/06/28 15:03:40 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	count_size_env(t_env **env)
{
	int		i;
	t_env	*tmp;

	i = 0;
	if (!env || !*env)
		return (exit_status(1, 0));
	tmp = *env;
	while (tmp)
	{
		i++;
		tmp = tmp->next;
	}
	return (i);
}

t_env	*empty_env(t_env *env)
{
	char	*pwd;
	char	*new;

	env = NULL;
	pwd = getcwd(NULL, 0);
	if (!pwd)
		return (perror("pwd"), NULL);
	new = ft_strjoin("PWD=", pwd);
	lst_addback_env(&env,
		add_node_env("PATH=/usr/local/bin:/usr/bin:/bin:/usr/sbin:/sbin"));
	lst_addback_env(&env, add_node_env(new));
	lst_addback_env(&env, add_node_env("SHLVL=1"));
	lst_addback_env(&env, add_node_env("OLDPWD"));
	lst_addback_env(&env, add_node_env("_=/usr/bin/env"));
	free(pwd);
	pwd = NULL;
	return (env);
}

t_env	*make_new_env(char **env)
{
	int		i;
	t_env	*head;

	i = 0;
	head = NULL;
	if (!env || !*env)
		head = empty_env(NULL);
	else
	{
		while (env && env[i])
		{
			lst_addback_env(&head, add_node_env(env[i]));
			i++;
		}
	}
	unset_old_pwd(head);
	return (head);
}

char	**convert_env_to_arr(t_env *env)
{
	int		i;
	char	*val;
	char	**arr;
	t_env	*head;

	i = 0;
	head = env;
	arr = malloc_gc(sizeof(char *) * (count_size_env(&env) + 1), MALLOC);
	if (!arr)
		return (NULL);
	while (head)
	{
		if (head->value)
		{
			val = ft_strjoin(head->key, "=");
			arr[i++] = ft_strjoin(val, head->value);
		}
		else
			arr[i++] = ft_strdup(head->key);
		head = head->next;
	}
	arr[i] = NULL;
	return (arr);
}

int	ft_env(char **arg, t_env **env)
{
	t_env	*tmp;
	int		i;

	i = 0;
	if (!env || !*env)
		return (exit_status(1, 0));
	while (arg && arg[i] && !ft_strcmp("env", arg[i]))
		i++;
	tmp = *env;
	while (tmp)
	{
		if (tmp->key && tmp->value)
			printf("%s=%s\n", tmp->key, tmp->value);
		tmp = tmp->next;
	}
	return (exit_status(0, 0));
}
