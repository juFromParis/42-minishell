/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   resolve_path.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 12:14:07 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/02 17:19:04 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "../exec/exec.h"
#include "../utils/utils.h"
#include "builtins.h"
#include <sys/wait.h>

char	**parse_parent_folder(char *path)
{
	char	**result;

	result = ft_split_path(path, '/');
	if (!path)
		return (NULL);
	return (result);
}

char	*resolve_parent_folder(void)
{
	char	*path;
	char	*tmp;
	int		size;

	path = getcwd(NULL, 0);
	if (!path || ft_strncmp(path, "/", 2) == 0)
		return (ft_strdup("/"));
	tmp = path;
	if (ft_strchr(path, '/') == NULL)
		return (free(tmp), ft_strdup("/"));
	size = 0;
	size = ft_strlen(path);
	while (size > 0 && path[size - 1] != '/')
		size--;
	if (size == 0)
		size = 1;
	path = ft_substr(tmp, 0, size);
	free(tmp);
	return (path);
}

void	remove_outer_quotes(char *str)
{
	size_t	len;

	if (!str)
		return ;
	len = ft_strlen(str);
	if (len >= 2 && str[0] == '\"' && str[len - 1] == '\"')
	{
		ft_memmove(str, str + 1, len - 2);
		str[len - 2] = '\0';
	}
}

char	*remove_quotes(char *str)
{
	char	*result;
	int		i;
	int		j;

	result = malloc(ft_strlen(str) + 1);
	if (!result)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] != '\'' && str[i] != '\"')
		{
			result[j] = str[i];
			j++;
		}
		i++;
	}
	result[j] = '\0';
	return (result);
}

char	*resolve_folder_path(t_node *node)
{
	char	*path;
	char	*tmp;

	path = NULL;
	if (node->cmd && node->cmd[1])
	{
		tmp = node->cmd[1];
		remove_outer_quotes(node->cmd[1]);
		path = node->cmd[1];
		if (!path)
			path = tmp;
	}
	else if (ft_strncmp(path, ".", 2) == 0)
		path = getcwd(NULL, 0);
	else if (ft_strncmp(path, "..", 2) == 0)
		path = resolve_parent_folder();
	return (path);
}
