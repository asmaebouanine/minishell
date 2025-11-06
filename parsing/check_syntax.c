/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_syntax.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/24 15:53:46 by asbouani          #+#    #+#             */
/*   Updated: 2025/06/13 12:00:52 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_syntax_errors(t_token *curr, t_token *prev, t_list *current)
{
	if (curr->type == TOKEN_PIPE)
	{
		if (!prev || !current->next)
			return (printf("Syntax error: invalid pipe\n"), 1);
		if (prev->type == TOKEN_PIPE || is_redirection(prev->type))
			return (printf("syntax error: consecutive operators\n"), 1);
	}
	if (is_redirection(curr->type))
	{
		if (!current->next)
			return (printf("syntax error: invalid redirection\n"), 1);
		if (prev && is_redirection(prev->type))
			return (printf("syntax error: consecutive operators\n"), 1);
	}
	return (0);
}

int	validate_syntax(t_list *tokens)
{
	t_list	*current;
	t_token	*curr;
	t_token	*prev;

	if (!tokens)
		return (0);
	current = tokens;
	prev = NULL;
	while (current)
	{
		curr = (t_token *)current->content;
		if (check_syntax_errors(curr, prev, current))
			return (1);
		prev = curr;
		current = current->next;
	}
	return (0);
}
