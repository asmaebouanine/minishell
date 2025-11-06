/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gc_fds.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/30 16:37:31 by wikhamli          #+#    #+#             */
/*   Updated: 2025/06/20 16:31:45 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static	void	close_all_fds(t_fds **head)
{
	if (!head || !*head)
		return ;
	while (*head)
	{
		close((*head)->fd);
		if ((*head)->type == HER_DOC)
			unlink((*head)->name);
		(*head) = (*head)->next;
	}
}

static t_fds	*new_fds(int fd, char *name, int type)
{
	t_fds	*new;

	new = malloc_gc(sizeof(t_fds), MALLOC);
	if (!new)
		return (NULL);
	new->fd = fd;
	new->type = type;
	new->name = name;
	new->next = NULL;
	return (new);
}

static	void	last_add_back_fs(t_fds **lst, t_fds *new)
{
	t_fds	*node;

	if (!lst)
		return ;
	if (!(*lst))
	{
		*lst = new;
		return ;
	}
	node = (*lst);
	while (node && node->next)
		node = node->next;
	node->next = new;
}

int	f_open(char *name, int flag, int option, int type)
{
	int				fd;
	static t_fds	*head;
	t_fds			*node;

	fd = -1;
	if (type == CLOSE)
		close_all_fds(&head);
	else
	{
		if (option != -1)
			fd = open(name, flag, option);
		else
			fd = open(name, flag);
		node = new_fds(fd, name, type);
		last_add_back_fs(&head, node);
	}
	return (fd);
}
