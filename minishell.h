/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asbouani <asbouani@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/23 18:20:24 by asbouani          #+#    #+#             */
/*   Updated: 2025/07/03 15:42:31 by asbouani         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# include <stdio.h> 
# include <stdlib.h>
# include <string.h>
# include <signal.h>
# include <fcntl.h>
# include <unistd.h>
# include <limits.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <termios.h>
# include <sys/stat.h>
# include <errno.h>
# include <dirent.h>
# include <sys/ioctl.h>

extern int	g_signal;

typedef enum e_token_type
{
	TOKEN_WORD,
	TOKEN_PIPE,
	TOKEN_REDIR_IN,
	TOKEN_REDIR_OUT,
	TOKEN_APPEND,
	TOKEN_HEREDOC,
}	t_token_type;

typedef enum e_fd_collector
{
	OPEN,
	CLOSE,
	HER_DOC,
	ALL,
	CMD,
	ENV,
	FREE,
	MALLOC,
	EXPORT,
	CTRL_C,
}	t_fd_collector;

typedef struct s_gc
{
	int			type;
	void		*ptr;
	struct s_gc	*next;
}	t_gc;

typedef struct s_token
{
	int				no_quote;
	int				ambiguous;
	char			*value;
	t_token_type	type;
}	t_token;

typedef struct s_list
{
	char			*content;
	struct s_list	*next;
}	t_list;

typedef struct s_expand
{
	t_token	*prev;
	t_token	*curr;
	t_list	*tokens;
}	t_expand;

typedef struct s_fds
{
	int				fd;
	int				type;
	char			*name;
	struct s_fds	*next;
}	t_fds;

typedef struct s_env
{
	int				flag;
	char			*content;
	char			*key;
	char			*value;
	struct s_env	*next;
}	t_env;

typedef struct mini
{
	pid_t			id;
	int				in_fd;
	int				out_fd;
	char			*in_file;
	char			*out_file;
	char			*first_cmd;
	int				ambiguous;
	char			**cmd;
	struct mini		*prev;
	struct mini		*next;
}	t_mini;

typedef struct pipex
{
	int		save_in;
	int		save_out;
	int		old_fd;
	int		size_head;
	int		pipe_fd[2];
	char	*path;
}	t_pipex;

void	handle_sigint(int sig);
int		is_digit(int c);
int		is_alpha(int c);
int		ft_isalnum(int c);
int		ft_alpha_digit(int c);
int		ft_strcmp(char *s1, char *s2);
char	*ft_strjoin(char *s1, char *s2);
char	**ft_split(char *s, char c);
char	*ft_strnstr(const char *haystack, const char *needle, size_t len);
char	*ft_strdup(char *s1);
char	*ft_substr(char *s, unsigned int start, size_t len);
char	*ft_strchr(char *s, int c);
char	*ft_itoa(int n);
char	*ft_strrchr(const char *s, int c);
char	*ft_strndup(char *s, size_t n);
void	*malloc_gc(size_t size, int flag);
void	lst_addback_env(t_env **lst, t_env *new);
void	execve_commands(t_pipex *pip, t_mini *head, t_env *n_env);
char	**split_commands(char **commands, t_pipex *pip, t_env *n_env);
int		execution(t_mini *head, t_env *n_env);
int		is_builtin(char *cmd);
int		exec_builtin(t_mini *head, t_env *new_env);
int		ft_echo(char **str);
int		ft_pwd(t_env *env, int flag);
int		ft_exit(char **str, t_mini *head);
int		ft_export(char **s, t_env **new_env);
t_env	*add_node_env(char *content);
int		check_arg(char *arg);
void	init_key_value(char *str, t_env *new);
void	find_init_key(t_env *new, t_env **head, char *content);
int		ft_unset(char **arg, t_env **env);
int		ft_cd(char **arg, t_env *envs);
void	print_new_env(char **arr);
char	*get_value_env(t_env *env, char *key);
void	ft_remove(t_env **head, char *key);
t_env	*make_new_env(char **env);
int		ft_env(char **arg, t_env **new_env);
int		handle_redirections(t_mini *head, t_pipex *pip);
void	ft_lstadd_back(t_list **lst, t_list *new);
t_mini	*build_command(t_list *tokens, t_env *env);
void	add_argument(char ***cmd, char *value);
void	add_redirection(t_mini *cmd, t_token *redir, t_token *file);
int		handle_file_ambiguity(t_mini *cmd, t_token *file);
t_list	*ft_lstnew(void *content);
void	skip_spaces(char **line);
t_list	*tokenize(char *line);
int		is_redirection(int type);
int		validate_syntax(t_list *tokens);
size_t	ft_strlen(char *str);
int		handle_heredoc(t_token *limiter, t_env *env);
int		handle_redirection(t_mini *cmd, t_token *redir, t_token *file,
			t_env *env);
char	*unquoted_token_part(char *part, t_env *env, t_expand exp_info);
void	handle_split_value(char *expanded, t_list *tokens);
char	*quoted_token_part(char *token_part, t_env *env, t_token *prev);
char	*expand_token(char *token, t_env *env);
void	ft_expanding(t_list *tokens, t_env *env);
char	**split_by_quote(char *token);
char	**ft_retoken(char *str);
int		check_retoken(char *tmp);
void	run_all_cmd(t_mini *head, t_env *env, t_pipex *pip);
int		status_exit(int status);
int		print_invalid_identifier(char *s, int x);
void	unset_old_pwd(t_env *env);
char	**convert_env_to_arr(t_env *env);
int		count_size_env(t_env **env);
void	rl_replace_line(const char *text, int clear_undo);
void	update_oldpwd(t_env *env, char *pwd, char *old, int flag);
int		f_open(char *name, int flag, int option, int f);
int		check_is_directory(char *cmd, int flag);
int		permission_err(char *cmd, int flag);
int		ft_lstsize(t_mini *lst);
int		check_is_empty(char *str);
void	handle_sig(int sig);
int		exit_status(int status, int flag);
int		execute_one_builtin(t_mini *head, t_env *env, t_pipex *pip);

#endif