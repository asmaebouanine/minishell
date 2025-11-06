/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_token_part.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 21:44:26 by asbouani          #+#    #+#             */
/*   Updated: 2025/06/23 17:25:11 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*quoted_token_part(char *token_part, t_env *env, t_token *prev)
{
	char	*tmp;
	char	*expanded;
	size_t	len;

	len = ft_strlen(token_part);
	tmp = ft_substr(token_part, 1, len - 2);
	if (token_part[0] == '"' && ft_strchr(tmp, '$')
		&& (!prev || prev->type != TOKEN_HEREDOC))
	{
		expanded = expand_token(tmp, env);
		free(tmp);
		return (expanded);
	}
	return (tmp);
}

char	*handle_ambiguous(char *expanded, char *seg, t_token *prev,
		t_token *curr)
{
	if (prev && is_redirection(prev->type)
		&& (!expanded || ft_strchr(expanded, ' ')))
	{
		curr->ambiguous = 1;
		return (ft_strdup(seg));
	}
	return (NULL);
}

char	*unquoted_token_part(char *part, t_env *env, t_expand exp_info)
{
	char	*tmp;
	char	*expanded;
	char	**split;
	char	*ambiguous;

	tmp = ft_strdup(part);
	if (!ft_strchr(tmp, '$')
		|| (exp_info.prev && exp_info.prev->type == TOKEN_HEREDOC))
		return (tmp);
	expanded = expand_token(tmp, env);
	free (tmp);
	ambiguous = handle_ambiguous(expanded, part, exp_info.prev, exp_info.curr);
	if (ambiguous)
		return (ambiguous);
	if (expanded && (ft_strchr(expanded, ' ') || ft_strchr(expanded, '\t'))
		&& !check_retoken(expanded))
	{
		handle_split_value(expanded, exp_info.tokens);
		split = ft_retoken(expanded);
		return (free(expanded), ft_strdup(split[0]));
	}
	return (expanded);
}
