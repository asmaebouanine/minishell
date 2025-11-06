/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand_tokens.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 10:25:11 by asbouani          #+#    #+#             */
/*   Updated: 2025/07/03 15:29:38 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*search_value(t_env *env, char *key)
{
	while (env)
	{
		if (ft_strcmp(env->key, key) == 0)
		{
			if (env->value)
				return (ft_strdup(env->value));
			return (NULL);
		}
		env = env->next;
	}
	return (NULL);
}

char	*extract_variable(char *token, int *i, int start, t_env *env)
{
	char	*key;
	char	*value;
	int		len;

	len = 0;
	while (token[*i + len] && (!is_alpha(token[*i + len])
			|| token[*i + len] == '_'))
		len++;
	if (len > 0)
	{
		key = ft_substr(token, start, len);
		value = search_value(env, key);
		free(key);
		*i += len;
	}
	else
		value = ft_strdup("$");
	return (value);
}

char	*get_variable_value(char *token, int *i, t_env *env)
{
	char	*value;
	int		start;

	value = NULL;
	start = *i;
	if (token[*i] == '?')
	{
		(*i)++;
		value = ft_itoa(exit_status(1, 1));
	}
	else
		value = extract_variable(token, i, start, env);
	return (value);
}

void	expand_variables(int *i, char *token, t_env *env, char **result)
{
	char	*value;
	char	*new_result;

	(*i)++;
	value = get_variable_value(token, i, env);
	new_result = ft_strjoin(*result, value);
	free(value);
	free(*result);
	*result = new_result;
}

char	*expand_token(char *token, t_env *env)
{
	char	*new_result;
	char	*result;
	char	str[2];
	int		i;

	result = NULL;
	i = 0;
	while (token[i])
	{
		if (token[i] == '$' && token[i + 1] && (token[i + 1] == '?'
				|| !is_alpha(token[i + 1]) || token[i + 1] == '_'))
		{
			expand_variables(&i, token, env, &result);
		}
		else
		{
			str[0] = token[i];
			str[1] = '\0';
			new_result = ft_strjoin(result, str);
			free(result);
			result = new_result;
			i++;
		}
	}
	return (result);
}
