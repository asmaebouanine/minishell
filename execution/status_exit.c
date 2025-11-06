/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   status_exit.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/20 11:47:10 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/03 11:27:35 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	exit_status(int status, int flag)
{
	static int	static_status;

	if (flag)
		return (static_status);
	static_status = status;
	return (static_status);
}

int	status_exit(int status)
{
	if (WIFSIGNALED(status))
	{
		if (WTERMSIG(status) == SIGINT)
		{
			write (1, "\n", 1);
			return (130);
		}
		if (WTERMSIG(status) == SIGQUIT)
		{
			write(1, "Quit: 3\n", 8);
			return (131);
		}
	}
	return (WEXITSTATUS(status));
}
