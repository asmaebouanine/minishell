/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   split_and_retoken.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/19 16:52:07 by asbouani          #+#    #+#             */
/*   Updated: 2025/06/24 18:16:32 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_retoken(char *tmp)
{
	int	i;

	i = 0;
	while (tmp[i] && tmp[i] != '=')
	{
		if (tmp[i] == ' ' || tmp[i] == '\t')
			return (0);
		i++;
	}
	return (1);
}

char	**ft_retoken(char *str)
{
	char	*start;
	char	**av;
	int		j;

	start = str;
	j = 0;
	av = malloc_gc(sizeof(char *) * (ft_strlen(str) + 1), MALLOC);
	if (!av)
		return (NULL);
	while (*str)
	{
		if (*str == ' ' || *str == '\t')
		{
			if (start != str)
				av[j++] = ft_substr(start, 0, str - start);
			start = ++str;
		}
		else
			str++;
	}
	if (start != str)
		av[j++] = ft_substr(start, 0, str - start);
	av[j] = NULL;
	return (av);
}

int	handle_quote(char **token, char **start, char ***args, int *quote)
{
	if (*quote == 0)
	{
		if (**token == '"')
			*quote = 2;
		else
			*quote = 1;
		if (*start != *token)
			*(*args)++ = ft_substr(*start, 0, *token - *start);
		*start = *token;
		(*token)++;
		return (*quote);
	}
	else
	{
		if (*token - *start == 1)
			*start = *token;
		else
			*(*args)++ = ft_substr(*start, 0, (*token + 1) - *start);
		*start = ++(*token);
		*quote = 0;
		return (0);
	}
}

char	**split_by_quote(char *token)
{
	char	**args_start;
	char	**args;
	char	*start;
	int		quote;

	start = token;
	quote = 0;
	args_start = malloc_gc(sizeof(char *) * (ft_strlen(token) + 1), MALLOC);
	if (!args_start)
		return (NULL);
	args = args_start;
	while (*token)
	{
		if ((*token == '"' || *token == '\''))
			handle_quote(&token, &start, &args, &quote);
		else
			token++;
	}
	if (start != token)
		*args++ = ft_substr(start, 0, token - start);
	*args = NULL;
	return (args_start);
}
