/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ast_exit_code.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/28 14:14:41 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 20:32:41 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

static char	*replace_exit_code(t_ms *ms, char *src, int pos, int *exit_code_len)
{
	char	*exit_code;
	char	*before;
	char	*after;
	char	*tmp;
	char	*dest;

	if (!ms)
		return (NULL);
	exit_code = ft_itoa(ms->e_c);
	if (!exit_code)
		return (NULL);
	*exit_code_len = ft_strlen(exit_code);
	before = ft_substr(src, 0, pos);
	after = ft_strdup(src + pos + 2);
	if (!before || !after)
		return (free(exit_code), free(before), free(after), NULL);
	tmp = ft_strjoin(before, exit_code);
	free(before);
	free(exit_code);
	if (!tmp)
		return (free(after), NULL);
	dest = ft_strjoin(tmp, after);
	free(tmp);
	free(after);
	return (dest);
}

static int	expand_exit_code_pos(t_ms *ms, char **pstr, int pos)
{
	char	*old;
	char	*new;
	int		len;

	if (!ms || !pstr || !*pstr)
		return (0);
	old = *pstr;
	len = 0;
	new = replace_exit_code(ms, old, pos, &len);
	if (!new)
		return (0);
	*pstr = new;
	free(old);
	return (len);
}

void	expand_exit_code_array(t_ms *ms, char **array, int *array_q)
{
	int	i;
	int	j;
	int	inc;

	if (!ms || !array)
		return ;
	i = 0;
	while (array[i])
	{
		if (array_q[i] != 1)
		{
			j = 0;
			while (array[i][j] && array[i][j + 1])
			{
				inc = 0;
				if (array[i][j] == '$' && array[i][j + 1] == '?')
					inc = expand_exit_code_pos(ms, &array[i], j);
				if (inc > 0)
					j += inc;
				else
					j++;
			}
		}
		i++;
	}
}

void	expand_exit_code_str(t_ms *ms, char *str)
{
	int	i;
	int	exit_code_len;

	if (!ms || !str)
		return ;
	i = 0;
	while (str[i] && str[i + 1])
	{
		if (str[i] == '$' && str[i + 1] == '?')
		{
			exit_code_len = 0;
			str = replace_exit_code(ms, str, i, &exit_code_len);
			i += exit_code_len;
			continue ;
		}
		i++;
	}
}

void	expand_exit_code(t_ms *ms, t_node *node)
{
	if (!ms || !node)
		return ;
	expand_exit_code_array(ms, node->cmd, node->cmd_q);
	expand_exit_code_str(ms, node->file);
	expand_exit_code(ms, node->left);
	expand_exit_code(ms, node->right);
}
