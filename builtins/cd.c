/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wikhamli <wikhamli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/04/08 16:06:41 by wikhamli          #+#    #+#             */
/*   Updated: 2025/07/02 12:07:18 by wikhamli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../minishell.h"

int	get_home(char **arg, t_env *env)
{
	char	*home;

	if (!env)
		return (exit_status(1, 0));
	if (!arg[1] || (!ft_strcmp(arg[1], "~") && !arg[2]))
	{
		home = get_value_env(env, "HOME");
		if (!home)
			return (write(2, "cd: HOME not set\n", 17), exit_status(1, 0));
		if (chdir(home) != 0)
			return (check_is_directory(home, 1));
		return (exit_status(0, 0));
	}
	return (exit_status(1, 0));
}

int	get_oldpwd(char **arg, t_env *env)
{
	char	*oldpwd;
	t_env	*curr;

	if (arg && arg[1] && !ft_strcmp(arg[1], ".") && !arg[2])
	{
		curr = env;
		while (curr)
		{
			if (!ft_strcmp(curr->key, "OLDPWD"))
				curr->value = ft_strdup(get_value_env(env, "PWD"));
			curr = curr->next;
		}
	}
	else if (arg && arg[1] && !ft_strcmp(arg[1], "-") && !arg[2])
	{
		oldpwd = get_value_env(env, "OLDPWD");
		if (!oldpwd)
			return (write(2, "cd: OLDPWD not set\n", 17), exit_status(1, 0));
		if (chdir(oldpwd) != 0)
			return (check_is_directory(oldpwd, 1));
		return (printf("%s\n", oldpwd), exit_status(0, 0));
	}
	return (exit_status(1, 0));
}

int	update_pwd(char *old, t_env *env)
{
	char	*pwd;
	char	*new;
	t_env	*curr;

	new = getcwd(NULL, 0);
	if (!new)
	{
		write(2, "chdir: error retrieving current directory: getcwd: ", 51);
		write(2, "cannot access parent directories\n", 33);
		pwd = get_value_env(env, "PWD");
		pwd = ft_strjoin(pwd, "/..");
		curr = env;
		while (curr)
		{
			if (ft_strcmp(curr->key, "PWD") == 0)
				curr->value = ft_strdup(pwd);
			curr = curr->next;
		}
		update_oldpwd(env, pwd, old, 0);
		return (exit_status(0, 0));
	}
	free(new);
	update_oldpwd(env, NULL, old, 1);
	return (exit_status(0, 0));
}

int	chdir_failed(char *newchdir, char *pwd)
{
	struct stat	st;
	int			lenght;
	char		*arg;
	char		*search_last_slash;

	arg = newchdir;
	if (ft_strcmp(newchdir, "..") == 0)
	{
		search_last_slash = ft_strrchr(pwd, '/');
		lenght = ft_strlen (pwd) - ft_strlen(search_last_slash);
		newchdir = ft_strndup(pwd, lenght);
		if (chdir(newchdir) != 0)
			return (permission_err(arg, 1));
	}
	else if (stat(arg, &st) == 0)
	{
		if (access(arg, X_OK) != 0)
			return (permission_err(arg, 1));
	}
	else
		return (check_is_directory(newchdir, 1));
	return (exit_status(0, 0));
}

int	ft_cd(char **arg, t_env *env)
{
	char	*newchdir;
	char	*pwd;

	if (!env)
		return (exit_status(1, 0));
	pwd = get_value_env(env, "PWD");
	if (arg && arg[0] && arg[1] && arg[2])
	{
		write(2, "minishell :cd : too many arguments \n", 36);
		return (exit_status(1, 0));
	}
	if (!get_home(arg, env))
		return (update_pwd(pwd, env), exit_status(0, 0));
	else if (!get_oldpwd(arg, env))
		return (update_pwd(pwd, env), exit_status(0, 0));
	else if (arg && arg[1])
	{
		newchdir = arg[1];
		if (chdir(newchdir) != 0)
			return (chdir_failed(newchdir, pwd));
	}
	return (exit_status(update_pwd(pwd, env), 0));
}
