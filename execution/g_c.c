/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   g_c.c.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/06 14:43:07 by wikhamli          #+#    #+#             */
/*   Updated: 2025/06/20 11:39:51 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	ft_lstsize(t_mini *lst)
{
	int	i;

	i = 0;
	while (lst)
	{
		i++;
		lst = lst->next;
	}
	return (i);
}

void	ft_lstclear(t_gc **head, int flag)
{
	t_gc	*tmp;

	if (flag == FREE)
	{
		while (*head)
		{
			tmp = (*head)->next;
			free((*head)->ptr);
			(*head)->ptr = NULL;
			free(*head);
			*head = NULL;
			(*head) = tmp;
		}
		head = NULL;
	}
}

t_gc	*add_node(void *s)
{
	t_gc	*new;

	new = malloc(sizeof(t_gc));
	if (!new)
		return (NULL);
	new->ptr = s;
	new->next = NULL;
	return (new);
}

void	add_lst_back(t_gc **head, t_gc *new)
{
	t_gc	*node;

	if (!head || !new)
		return ;
	if (!(*head))
	{
		*head = new;
		return ;
	}
	node = *head;
	while (node->next)
		node = node->next;
	if (node)
		node->next = new;
}

void	*malloc_gc(size_t size, int flag)
{
	static t_gc	*head;
	t_gc		*node;
	void		*ptr;

	ptr = NULL;
	if (flag == MALLOC)
	{
		ptr = malloc(size);
		if (!ptr)
			exit(1);
		node = add_node(ptr);
		add_lst_back(&head, node);
	}
	else
		ft_lstclear(&head, flag);
	return (ptr);
}
