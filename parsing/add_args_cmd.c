/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   add_args_cmd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/21 12:59:33 by asbouani          #+#    #+#             */
/*   Updated: 2025/07/03 15:36:04 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	handle_sig(int sig)
{
	(void)sig;
	g_signal = CTRL_C;
	ioctl(0, TIOCSTI, "\n");
}

int	handle_file_ambiguity(t_mini *cmd, t_token *file)
{
	if (file->ambiguous)
	{
		cmd->out_file = ft_strdup(file->value);
		cmd->ambiguous = 1;
		return (1);
	}
	return (0);
}

void	add_argument_init(char ***cmd, char *value)
{
	*cmd = malloc_gc(2 * sizeof(char *), MALLOC);
	if (!*cmd)
		return ;
	(*cmd)[0] = value;
	(*cmd)[1] = NULL;
}

void	add_argument(char ***cmd, char *value)
{
	char	**new_arg;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!*cmd)
	{
		add_argument_init(cmd, value);
		return ;
	}
	while ((*cmd)[i])
		i++;
	new_arg = malloc_gc((i + 2) * sizeof(char *), MALLOC);
	if (!new_arg)
		return ;
	while (j < i)
	{
		new_arg[j] = (*cmd)[j];
		j++;
	}
	new_arg[i] = value;
	new_arg[i + 1] = NULL;
	*cmd = new_arg;
}
