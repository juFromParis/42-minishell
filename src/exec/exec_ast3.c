/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_ast3.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:02:27 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/03 16:53:26 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "../expansion/expansion.h"
#include "../utils/utils.h"
#include "exec.h"
#include <fcntl.h>

char	*build_candidate(char *dir, char *cmd)
{
	char	*tmp;
	char	*candidate;

	if (!dir || !cmd)
		return (NULL);
	tmp = ft_strjoin(dir, "/");
	if (!tmp)
		return (NULL);
	candidate = ft_strjoin(tmp, cmd);
	free(tmp);
	return (candidate);
}

char	*find_executable_in_paths(char **paths, char *cmd)
{
	int		i;
	char	*candidate;

	if (!paths || !cmd)
		return (NULL);
	i = 0;
	while (paths[i])
	{
		candidate = build_candidate(paths[i], cmd);
		if (!candidate)
			return (NULL);
		if (path_check(candidate) == 1)
			return (candidate);
		free(candidate);
		i++;
	}
	return (NULL);
}
