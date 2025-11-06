/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 15:20:03 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 12:56:44 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static void	sort_env_array(t_env **arr)
{
	size_t	i;
	size_t	j;
	t_env	*tmp;

	i = 0;
	while (arr && arr[i])
	{
		j = i + 1;
		while (arr[j])
		{
			if (ft_strcmp(arr[i]->key, arr[j]->key) > 0)
			{
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
			}
			j++;
		}
		i++;
	}
}

static	t_env	**table_env_list(t_env *env)
{
	int		i;
	int		size;
	t_env	*tmp;
	t_env	**arr;

	i = 0;
	tmp = env;
	size = count_size_env(&tmp);
	arr = malloc_gc(sizeof(*arr) * (size + 1), MALLOC);
	if (!arr)
		return (NULL);
	while (tmp)
	{
		arr[i++] = tmp;
		tmp = tmp->next;
	}
	arr[i] = NULL;
	return (arr);
}

static void	print_export(t_env **arr)
{
	int	i;

	i = -1;
	while (arr && arr[++i])
	{
		if (arr[i]->value)
			printf("declare -x %s=\"%s\"\n", arr[i]->key, arr[i]->value);
		else if (arr[i]->key)
			printf("declare -x %s\n", arr[i]->key);
	}
}

static	void	add_key(char *key, t_env **env)
{
	t_env	*tmp;

	tmp = *env;
	if (check_arg(key))
	{
		print_invalid_identifier(key, 0);
		return ;
	}
	while (tmp)
	{
		if (!ft_strcmp(tmp->key, key))
			return ;
		tmp = tmp->next;
	}
	lst_addback_env(env, add_node_env(key));
}

int	ft_export(char **s, t_env **env)
{
	int		i;
	t_env	**arr;
	t_env	new;

	i = 0;
	if (!env || !*env)
		return (exit_status(1, 0));
	while (s && s[++i])
	{
		if (ft_strchr(s[i], '=') || ft_strnstr(s[i], "+=", ft_strlen(s[i])))
		{
			init_key_value(s[i], &new);
			if (check_arg(new.key))
				print_invalid_identifier(s[i], 0);
			else
				find_init_key(&new, env, s[i]);
		}
		else
			add_key(s[i], env);
	}
	arr = table_env_list(*env);
	sort_env_array(arr);
	if (s && !ft_strcmp(s[0], "export") && !s[1])
		print_export(arr);
	return (exit_status (1, 1));
}
