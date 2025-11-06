/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write_error.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/01 09:30:04 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/02 11:39:34 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	print_invalid_identifier(char *s, int flag)
{
	if (!s)
		return (exit_status(1, 0));
	if (flag == 0)
		write(2, "minishell: export: `", 20);
	else
		write(2, "minishell: unset: `", 20);
	write(2, s, ft_strlen(s));
	write(2, "': not a valid identifier\n", 26);
	return (exit_status(1, 0));
}

int	check_is_directory(char *cmd, int flag)
{
	if (check_is_empty(cmd))
		return (exit_status(1, 0));
	if (flag)
	{
		write(2, "Minishell : ", 12);
		write(2, cmd, ft_strlen(cmd));
		write(2, " : No such file or directory\n", 30);
		return (exit_status(127, 0));
	}
	write(2, "Minishell : ", 12);
	write(2, cmd, ft_strlen(cmd));
	write(2, " : is a directory \n", 19);
	return (exit_status(126, 0));
}

int	permission_err(char *cmd, int flag)
{
	if (check_is_empty(cmd))
		return (exit_status(1, 0));
	write(2, "Minishell : ", 12);
	write(2, cmd, ft_strlen(cmd));
	write(2, " :Permission denied\n", 20);
	if (flag)
		return (exit_status(1, 0));
	else
		return (exit_status(126, 0));
}
