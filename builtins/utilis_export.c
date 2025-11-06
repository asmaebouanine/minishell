/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilis_export.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 18:23:04 by wikhamli          #+#    #+#             */
/*   Updated: 2025/06/26 15:09:53 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_arg(char *arg)
{
	int	i;

	i = 0;
	if (!arg)
		return (exit_status(1, 0));
	if (arg[0] != '_' && is_alpha(arg[0]))
		return (exit_status(1, 0));
	while (arg[i])
	{
		if (!ft_alpha_digit(arg[i]) || arg[i] == '=' || arg[i] == '_'
			|| (arg[i] == '+' && arg[i + 1] && arg[i + 1] == '='))
			i++;
		else
			return (exit_status(1, 0));
	}
	return (exit_status(0, 0));
}

void	init_key_value(char *str, t_env *new)
{
	int	i;

	i = -1;
	new->flag = 0;
	while (str && str[++i])
	{
		if (str[i] == '+' && str[i + 1] == '=')
		{
			new->flag = 1;
			new->key = ft_substr(str, 0, i);
			new->value = ft_substr(str, i + 2, ft_strlen(str));
			if (!new->value)
				new->value = ft_strdup("\0");
			return ;
		}
		else if (str[i] == '=')
		{
			new->key = ft_substr(str, 0, i);
			new->value = ft_substr(str, i + 1, ft_strlen(str));
			if (!new->value)
				new->value = ft_strdup("\0");
			return ;
		}
	}
	new->key = ft_substr(str, 0, i);
}

t_env	*add_node_env(char *content)
{
	t_env	*new;

	new = malloc_gc(sizeof(t_env), MALLOC);
	if (!new)
		return (NULL);
	new->key = NULL;
	new->value = NULL;
	init_key_value(content, new);
	new->next = NULL;
	return (new);
}

void	find_init_key(t_env *new, t_env **head, char *content)
{
	t_env	*tmp;

	if (!head || !*head)
		return ;
	tmp = *head;
	while (tmp)
	{
		if (new && ft_strcmp(new->key, tmp->key) == 0)
		{
			if (new->flag == 1)
				tmp->value = ft_strjoin(tmp->value, new->value);
			else
			{
				free(tmp->value);
				tmp->value = NULL;
				tmp->value = ft_strdup(new->value);
			}
			return ;
		}
		tmp = tmp->next;
	}
	lst_addback_env(head, add_node_env(content));
}

void	lst_addback_env(t_env **lst, t_env *new)
{
	t_env	*node;

	if (!lst)
		return ;
	if (!(*lst))
	{
		*lst = new;
		return ;
	}
	node = (*lst);
	while (node->next)
		node = node->next;
	node->next = new;
}
