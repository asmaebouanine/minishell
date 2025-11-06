/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   handle_redirection.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/03 20:48:44 by asbouani          #+#    #+#             */
/*   Updated: 2025/07/03 15:39:58 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

void	write_heredoc_content(int fd, t_token *limiter, char *line, t_env *env)
{
	char	*expanded;

	if (limiter->no_quote && ft_strchr(line, '$'))
	{
		expanded = expand_token(line, env);
		write(fd, expanded, ft_strlen(expanded));
	}
	else
		write(fd, line, ft_strlen(line));
	write(fd, "\n", 1);
}

void	process_heredoc_lines(int fd, t_token *limiter, t_env *env)
{
	char	*line;
	char	*read_line;

	signal(SIGINT, handle_sig);
	while (1)
	{
		read_line = readline("> ");
		line = ft_strdup(read_line);
		free(read_line);
		if (!ft_strcmp(limiter->value, "\"\""))
			limiter->value = ft_strdup("");
		if (!line || !ft_strcmp(line, limiter->value) || g_signal == CTRL_C)
		{
			if (g_signal == CTRL_C)
			{
				fd = f_open("/tmp/.heredoc_tmp", O_TRUNC, -1, HER_DOC);
				exit_status(130, 0);
			}
			break ;
		}
		write_heredoc_content(fd, limiter, line, env);
	}
}

int	handle_heredoc(t_token *limiter, t_env *env)
{
	int	fd;

	if (access("/tmp/.heredoc_tmp", F_OK) == 0)
		unlink("/tmp/.heredoc_tmp");
	fd = f_open("/tmp/.heredoc_tmp", O_WRONLY | O_CREAT | O_TRUNC,
			0644, HER_DOC);
	if (fd < 0)
		return (-1);
	process_heredoc_lines(fd, limiter, env);
	fd = f_open("/tmp/.heredoc_tmp", O_RDONLY, -1, HER_DOC);
	unlink("/tmp/.heredoc_tmp");
	return (fd);
}

int	open_redirection_file(t_token *redir, t_token *file, t_env *env)
{
	if (redir->type == TOKEN_REDIR_IN)
		return (f_open(file->value, O_RDONLY, -1, OPEN));
	else if (redir->type == TOKEN_REDIR_OUT && ft_strcmp(file->value, "\"\""))
		return (f_open(file->value, O_WRONLY | O_CREAT | O_TRUNC,
				0644, OPEN));
	else if (redir->type == TOKEN_APPEND && ft_strcmp(file->value, "\"\""))
		return (f_open(file->value, O_WRONLY | O_CREAT | O_APPEND,
				0644, OPEN));
	else if (redir->type == TOKEN_HEREDOC)
		return (handle_heredoc(file, env));
	return (-1);
}

int	handle_redirection(t_mini *cmd, t_token *redir, t_token *file, t_env *env)
{
	int				fd;
	struct stat		st;

	if (handle_file_ambiguity(cmd, file))
		return (0);
	if (stat(file->value, &st) == 0 && !(st.st_mode & S_IRUSR))
		return (permission_err(file->value, 1));
	if (redir->type == TOKEN_REDIR_IN || redir->type == TOKEN_APPEND)
		cmd->in_file = ft_strdup(file->value);
	else if (redir->type == TOKEN_REDIR_OUT)
		cmd->out_file = ft_strdup(file->value);
	fd = open_redirection_file(redir, file, env);
	if (redir->type == TOKEN_REDIR_IN || redir->type == TOKEN_HEREDOC)
	{
		if (cmd->in_fd != -2)
			close(cmd->in_fd);
		cmd->in_fd = fd;
	}
	else if (redir->type == TOKEN_REDIR_OUT || redir->type == TOKEN_APPEND)
	{
		if (cmd->out_fd != -2)
			close(cmd->out_fd);
		cmd->out_fd = fd;
	}
	return (0);
}
