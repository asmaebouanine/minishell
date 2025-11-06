/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 15:53:24 by wikhamli          #+#    #+#             */
/*   Updated: 2025/06/28 16:20:31 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*get_value_env(t_env *env, char *key)
{
	if (!env)
		return (NULL);
	while (env)
	{
		if (env->key && key && ft_strcmp(env->key, key) == 0)
			return (env->value);
		env = env->next;
	}
	return (NULL);
}

void	ft_remove(t_env **head, char *key)
{
	t_env	*curr;
	t_env	*prev;

	if (!head || !*head)
		return ;
	curr = *head;
	prev = NULL;
	while (curr)
	{
		if (ft_strcmp(key, curr->key) == 0)
		{
			if (prev)
				prev->next = curr->next;
			else
				*head = curr->next;
			free(curr->key);
			curr->key = NULL;
			free(curr->value);
			curr->value = NULL;
			return ;
		}
		prev = curr;
		curr = curr->next;
	}
}

int	ft_unset(char **arg, t_env **env)
{
	int	i;

	i = 0;
	if (!env || !*env)
		return (exit_status(1, 0));
	while (arg && arg[++i])
	{
		if (check_arg(arg[i]))
			return (print_invalid_identifier(arg[i], 1));
		if (ft_strcmp(arg[i], "_") != 0)
			ft_remove(env, arg[i]);
	}
	return (exit_status(0, 0));
}
