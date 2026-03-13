/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_redir.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 11:35:42 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 14:15:22 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

typedef struct s_redir_split
{
	char	**args;
	char	*str;
	int		state[4];
	char	buffer[4096];
}	t_redir_split;

static int	push_token(t_ms *ms, t_redir_split *d)
{
	char	*dup;

	if (d->state[2] <= 0)
		return (1);
	d->buffer[d->state[2]] = '\0';
	dup = ft_strdup_m(ms, d->buffer);
	if (!dup)
		return (0);
	d->args[d->state[1]++] = dup;
	d->state[2] = 0;
	return (1);
}

static void	handle_quote(t_redir_split *d)
{
	char	quote;

	quote = (char)d->state[3];
	if (!quote)
		quote = d->str[d->state[0]];
	else if (quote == d->str[d->state[0]])
		quote = 0;
	d->state[3] = quote;
	d->buffer[d->state[2]++] = d->str[d->state[0]++];
}

static int	push_operator(t_ms *ms, t_redir_split *d)
{
	char	op[3];
	char	*dup;

	if (d->str[d->state[0] + 1]
		&& d->str[d->state[0] + 1] == d->str[d->state[0]])
	{
		op[0] = d->str[d->state[0]];
		op[1] = d->str[d->state[0]];
		op[2] = '\0';
		d->state[0] += 2;
	}
	else
	{
		op[0] = d->str[d->state[0]];
		op[1] = '\0';
		d->state[0]++;
	}
	dup = ft_strdup_m(ms, op);
	if (!dup)
		return (0);
	d->args[d->state[1]++] = dup;
	return (1);
}

static int	split_for_redir_loop(t_ms *ms, t_redir_split *d)
{
	while (d->str[d->state[0]] && d->state[2] < 4095)
	{
		if (d->str[d->state[0]] == '"' || d->str[d->state[0]] == '\'')
			handle_quote(d);
		else if (!d->state[3] && ft_isspace(d->str[d->state[0]]))
		{
			if (!push_token(ms, d))
				return (0);
			d->state[0]++;
		}
		else if (!d->state[3] && is_operator_char(d->str[d->state[0]]))
		{
			if (!push_token(ms, d))
				return (0);
			if (!push_operator(ms, d))
				return (0);
		}
		else
			d->buffer[d->state[2]++] = d->str[d->state[0]++];
	}
	if (!push_token(ms, d))
		return (0);
	return (1);
}

char	**split_for_redir(t_ms *ms, char *str)
{
	t_redir_split	d;
	size_t			cap;

	if (!ms || !str)
		return (NULL);
	cap = ft_strlen(str) + 2;
	d.args = ft_malloc(&ms->mlc_tmp, T_CHAR_TAB, cap);
	if (!d.args)
		return (NULL);
	d.str = str;
	ft_bzero(d.state, sizeof(d.state));
	if (!split_for_redir_loop(ms, &d))
		return (NULL);
	d.args[d.state[1]] = NULL;
	return (d.args);
}
