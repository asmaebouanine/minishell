/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/06 19:50:34 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 14:56:29 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	check_is_empty(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (exit_status(1, 0));
	while (str[i] && str[i] == 32)
		i++;
	if (str[i] == '\0')
		return (exit_status(1, 0));
	return (exit_status(0, 0));
}

static int	check_n(char *str)
{
	int	i;

	i = 0;
	if (str && str[i] == '-')
	{
		if (str[i + 1] && str[i + 1] == 'n')
		{
			i++;
			while (str[i] && str[i] == 'n')
				i++;
		}
	}
	if (str && str[i] == '\0')
		return (exit_status(0, 0));
	return (exit_status(1, 0));
}

int	ft_echo(char **str)
{
	int		i;
	int		n;
	char	*buf;

	i = 0;
	n = 1;
	buf = NULL;
	while (str && str[++i] && !check_n(str[i]) && !check_is_empty(str[i]))
		n = 0;
	while (str && str[i])
	{
		if (str[i + 1])
		{
			buf = ft_strjoin(buf, str[i]);
			buf = ft_strjoin(buf, " ");
		}
		else
			buf = ft_strjoin (buf, str[i]);
		i++;
	}
	if (n)
		buf = ft_strjoin(buf, "\n");
	write(1, buf, ft_strlen(buf));
	return (0);
}
