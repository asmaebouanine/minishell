/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utilis_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/15 14:36:06 by wikhamli          #+#    #+#             */
/*   Updated: 2025/06/21 18:28:07 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

char	*ft_substr(char *s, unsigned int start, size_t len)
{
	size_t	j;
	char	*a;

	j = 0;
	if (!s)
		return (NULL);
	if (start >= ft_strlen(s) || len == 0)
		return (NULL);
	if (len + start > ft_strlen(s))
		len = ft_strlen(s) - start;
	a = malloc_gc((len + 1) * sizeof(char *), MALLOC);
	if (!a)
		return (NULL);
	while (j < len)
		a[j++] = s[start++];
	a[j] = '\0';
	return (a);
}

static int	ft_countword(char *s_word, char c)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (s_word[i])
	{
		while (s_word[i] && s_word[i] == c)
			i++;
		if (s_word[i] && !(s_word[i] == c))
			j++;
		while (s_word[i] && !(s_word[i] == c))
			i++;
	}
	return (j);
}

static	int	ft_lenword(char *s_len, int start, char c)
{
	int	count;

	count = 0;
	while (s_len[start] && !(s_len[start] == c))
	{
		start++;
		count++;
	}
	return (count);
}

static	char	**ft_word(char *s, char **words, char c, int n_word)
{
	int		i;
	int		j;
	int		size_w;
	int		k;
	char	*wo_rd;

	i = 0;
	size_w = 0;
	k = 0;
	while (size_w < n_word)
	{
		while (s[i] && s[i] == c)
			i++;
		wo_rd = malloc_gc((ft_lenword(s, i, c) + 1 * sizeof(char *)), MALLOC);
		if (!wo_rd)
			return (NULL);
		j = 0;
		while (s[i] && s[i] != c)
			wo_rd[j++] = s[i++];
		wo_rd[j] = '\0';
		words[k++] = wo_rd;
		size_w++;
	}
	words[k] = NULL;
	return (words);
}

char	**ft_split(char *s, char c)
{
	char	**str;
	int		num_word;

	if (s == NULL)
		return (NULL);
	num_word = ft_countword((char *)s, c);
	str = malloc_gc((sizeof(char *) * (num_word + 1)), MALLOC);
	if (!str)
		return (NULL);
	str = ft_word((char *)s, str, c, num_word);
	return (str);
}
