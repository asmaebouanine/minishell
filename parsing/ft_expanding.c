/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_expanding.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/13 12:38:25 by asbouani          #+#    #+#             */
/*   Updated: 2025/06/23 18:14:50 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_new_token(char *value, t_list **prev)
{
	t_token	*new_token;
	t_list	*new_node;

	new_token = malloc_gc(sizeof(t_token), MALLOC);
	new_token->value = ft_strdup(value);
	new_token->type = TOKEN_WORD;
	new_node = ft_lstnew(new_token);
	new_node->next = (*prev)->next;
	(*prev)->next = new_node;
	*prev = new_node;
}

void	handle_split_value(char *expanded, t_list *tokens)
{
	t_list	*prev;
	char	**split;
	int		j;

	split = ft_retoken(expanded);
	if (!split || !split[0])
		return ;
	prev = tokens;
	j = 1;
	while (split[j])
		add_new_token(split[j++], &prev);
}

char	*process_token_part(char *token_part, t_env *env, t_token *prev,
		t_expand exp_info)
{
	size_t	len;
	char	*tmp;

	len = ft_strlen(token_part);
	if (token_part[0] == '\'' && token_part[len - 1] == '\'')
		tmp = ft_substr(token_part, 1, len - 2);
	else if (token_part[0] == '"' && token_part[len - 1] == '"')
		tmp = quoted_token_part(token_part, env, prev);
	else
		tmp = unquoted_token_part(token_part, env, exp_info);
	return (tmp);
}

void	expand_token_part(t_token *curr, t_env *env, t_token **prev,
		t_list *tokens)
{
	t_expand	exp_info;
	char		**args;
	char		*new;
	char		*tmp;

	new = NULL;
	exp_info.prev = *prev;
	exp_info.curr = curr;
	exp_info.tokens = tokens;
	args = split_by_quote(curr->value);
	if (!args)
		return ;
	while (*args)
	{
		tmp = process_token_part(*args, env, *prev, exp_info);
		new = ft_strjoin(new, tmp);
		free(tmp);
		args++;
	}
	curr->value = new;
	*prev = curr;
}

void	ft_expanding(t_list *tokens, t_env *env)
{
	t_token	*prev;
	t_token	*curr;

	prev = NULL;
	while (tokens)
	{
		curr = (t_token *)tokens->content;
		if (!curr->value || !ft_strcmp(curr->value, "\"\"")
			|| !ft_strcmp(curr->value, "\'\'"))
		{
			tokens = tokens->next;
			continue ;
		}
		if (curr->value && !ft_strchr(curr->value, '"')
			&& !ft_strchr(curr->value, '\''))
			curr->no_quote = 1;
		else
			curr->no_quote = 0;
		expand_token_part(curr, env, &prev, tokens);
		tokens = tokens->next;
	}
}
