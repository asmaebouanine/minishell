/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/09 11:06:38 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 12:54:41 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

static	long	ft_atoi(const char *str)
{
	int		i;
	long	s;
	long	res;

	s = 1;
	res = 0;
	i = 0;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '-' || str[i] == '+')
	{
		if (str[i] == '-')
			s = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + str[i] - 48;
		i++;
	}
	return (res * s);
}

static	void	exit_error(char *str)
{
	write(2, "exit\nminishell exit : ", 22);
	write(2, str, ft_strlen(str));
	write (2, " : numeric argument required \n", 30);
	exit_status(255, 0);
	exit(255);
}

static int	check_is_number(char *str)
{
	int	i;

	i = 0;
	if (check_is_empty(str))
		exit_error(str);
	while (str[i] == 32)
		i++;
	if (str[i] == '+' || str[i] == '-')
		i++;
	while (str && str[i])
	{
		if (!is_digit(str[i]))
			i++;
		else
			exit_error(str);
		while (str[i] == 32)
			i++;
	}
	return (exit_status(0, 0));
}

static int	count_size(char **arg)
{
	int	i;

	i = 0;
	while (arg && arg[i])
		i++;
	return (i);
}

int	ft_exit(char **str, t_mini *head)
{
	int	status;

	if (count_size(str) == 1)
	{
		if (!head->prev)
			write(1, "exit\n", 5);
		exit_status(0, 0);
		exit(0);
	}
	if (!check_is_number(str[1]) && !str[2])
	{
		status = ft_atoi(str[1]);
		if (!head->prev)
			write(1, "exit\n", 5);
		exit_status((unsigned char)status, 0);
		exit((unsigned char)status);
	}
	else
	{
		write(2, "exit\nminishell exit : too many arguments\n", 41);
		exit_status(1, 0);
		return (1);
	}
	return (0);
}
