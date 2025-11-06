/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   build_commands.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/14 18:41:44 by asbouani          #+#    #+#             */
/*   Updated: 2025/07/03 15:36:58 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	is_redirection(int type)
{
	return (type == TOKEN_REDIR_IN || type == TOKEN_REDIR_OUT
		|| type == TOKEN_APPEND || type == TOKEN_HEREDOC);
}

t_mini	*init_command(void)
{
	t_mini	*new;

	new = malloc_gc(sizeof(t_mini), MALLOC);
	if (!new)
		return (NULL);
	new->in_fd = -2;
	new->out_fd = -2;
	new->ambiguous = 0;
	new->cmd = NULL;
	new->first_cmd = NULL;
	new->next = NULL;
	return (new);
}

t_mini	*new_cmd_node(t_mini **head, t_mini **current, t_list **tokens)
{
	t_token	*curr_token;
	t_mini	*new;

	curr_token = (t_token *)(*tokens)->content;
	if (curr_token->type == TOKEN_PIPE)
		(*tokens) = (*tokens)->next;
	new = init_command();
	if (!*head)
	{
		*current = new;
		*head = *current;
	}
	else
	{
		new->prev = *current;
		(*current)->next = new;
		*current = new;
	}
	return (new);
}

int	process_token(t_mini **current, t_list **tokens, t_env *env)
{
	t_token	*curr_token;

	curr_token = (t_token *)(*tokens)->content;
	if ((*current)->in_fd == -1 || (*current)->out_fd == -1)
		return (0);
	if (curr_token->type == TOKEN_WORD)
	{
		add_argument(&(*current)->cmd, curr_token->value);
		if (!(*current)->first_cmd)
			(*current)->first_cmd = (*current)->cmd[0];
	}
	else if (is_redirection(curr_token->type))
	{
		if (g_signal != CTRL_C && handle_redirection(*current, curr_token,
				(t_token *)(*tokens)->next->content, env))
			return (1);
		(*tokens) = (*tokens)->next;
	}
	return (0);
}

t_mini	*build_command(t_list *tokens, t_env *env)
{
	t_mini	*head;
	t_mini	*current;
	t_token	*curr_token;

	(1) && (head = NULL, current = NULL);
	if (!tokens || !env)
		return (NULL);
	while (tokens)
	{
		curr_token = (t_token *)tokens->content;
		if (!current || curr_token->type == TOKEN_PIPE)
		{
			new_cmd_node(&head, &current, &tokens);
			curr_token = (t_token *)tokens->content;
		}
		if (process_token(&current, &tokens, env))
			return (NULL);
		tokens = tokens->next;
	}
	return (head);
}
