/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_redir2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 14:58:27 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/26 19:09:06 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "syntax_error.h"

static void	free_partial(char **array, int j)
{
	int	k;

	k = 0;
	while (k < j)
	{
		free(array[k]);
		k++;
	}
	free(array);
}

char	**split_redirections(const char *str)
{
	char	**array;
	int		i;
	int		j;
	size_t	len;

	if (!str)
		return (NULL);
	len = ft_strlen(str);
	array = malloc(sizeof(char *) * (len * 2 + 1));
	if (!array)
		return (NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		array[j] = extract_redir_token(str, &i);
		if (!array[j])
		{
			free_partial(array, j);
			return (NULL);
		}
		j++;
	}
	array[j] = NULL;
	return (array);
}

int	is_error_redir(char *str)
{
	char	**a;
	int		i;

	a = split_redirections(str);
	if (!str || !a)
		return (0);
	i = 0;
	while (a[i])
	{
		if (!ft_strcmp(a[i], "<") && a[i + 1] && !ft_strcmp(a[i + 1], ">"))
			return (return_error("newline", a));
		if (!ft_strcmp(a[i], "<<") && a[i + 1] && !ft_strcmp(a[i + 1], "<"))
			return (return_error("newline", a));
		else if (ft_isredir(a[i]) && !a[i + 1])
			return (return_error("newline", a));
		else if (ft_isredir(a[i]) && a[i + 1] && !ft_strcmp(a[i + 1], " ")
			&& a[i + 2] && ft_isredir(a[i + 2]))
			return (return_error(a[i + 2], a));
		else if (ft_isredir(a[i]) && a[i + 1] && ft_isredir(a[i + 1]))
			return (return_error(a[i + 1], a));
		else if (ft_isredir(a[i]) && a[i + 1] && !ft_strcmp(a[i + 1], " "))
			return (return_error(a[i], a));
		i++;
	}
	return (free_array(a), 0);
}
