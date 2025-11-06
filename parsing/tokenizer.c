/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   tokenizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/12 19:16:08 by asbouani          #+#    #+#             */
/*   Updated: 2025/06/23 13:30:04 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	add_token(t_list **tokens, t_token_type type, char *start, char *end)
{
	t_token	*new_token;
	char	*value;

	value = ft_substr(start, 0, end - start);
	if (!value)
		return ;
	new_token = malloc_gc(sizeof(t_token), MALLOC);
	if (!new_token)
		return ;
	new_token->type = type;
	new_token->value = value;
	new_token->no_quote = 0;
	new_token->ambiguous = 0;
	ft_lstadd_back(tokens, ft_lstnew(new_token));
}

void	handle_operator(char **line, t_list **tokens)
{
	if (**line == '|')
		add_token(tokens, TOKEN_PIPE, *line, *line + 1);
	else if (**line == '<' && *(*line + 1) == '<')
		add_token(tokens, TOKEN_HEREDOC, *line, *line + 2);
	else if (**line == '<')
		add_token(tokens, TOKEN_REDIR_IN, *line, *line + 1);
	else if (**line == '>' && *(*line + 1) == '>')
		add_token(tokens, TOKEN_APPEND, *line, *line + 2);
	else if (**line == '>')
		add_token(tokens, TOKEN_REDIR_OUT, *line, *line + 1);
	if ((**line == '<' || **line == '>') && *(*line + 1) == (**line))
		*line += 2;
	else
		(*line)++;
}

char	*skip_quote(char *line)
{
	char	quote;

	if (!*line)
		return (line);
	quote = *line++;
	while (*line && *line != quote)
		line++;
	if (*line == quote)
		line++;
	return (line);
}

void	check_whitespace(char **line, char **start, t_list **tokens)
{
	if (*start != *line)
		add_token(tokens, TOKEN_WORD, *start, *line);
	(*line)++;
	*start = *line;
}

t_list	*tokenize(char *line)
{
	t_list	*tokens;
	char	*start;

	tokens = NULL;
	start = line;
	while (*line)
	{
		if (*line == '\'' || *line == '"')
			line = skip_quote(line);
		else if (ft_strchr("|<>", *line))
		{
			if (start != line)
				add_token(&tokens, TOKEN_WORD, start, line);
			handle_operator(&line, &tokens);
			start = line;
		}
		else if (*line == ' ' || *line == '\t')
			check_whitespace(&line, &start, &tokens);
		else
			line++;
	}
	if (start != line)
		add_token(&tokens, TOKEN_WORD, start, line);
	return (tokens);
}
