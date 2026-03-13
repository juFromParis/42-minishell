/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/17 17:39:17 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/11 15:21:33 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "builtins.h"
#include <limits.h>

char	*epur_exit(char *src)
{
	char	*epur;
	int		len;
	int		i;
	int		j;

	i = 0;
	j = 0;
	if (!src)
		return (NULL);
	len = src_len(src);
	epur = malloc(len + 1);
	if (!epur)
		return (NULL);
	while (src[i])
	{
		if (src[i] == '\'' || src[i] == '\"')
			i++;
		else
			epur[j++] = src[i++];
	}
	epur[j] = '\0';
	return (epur);
}

int	char_count(char *s, char c)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	if (!s)
		return (0);
	while (s[i])
	{
		if (s[i] == c)
			count++;
		i++;
	}
	return (count);
}

static int	init_exit_parse(const char *s, int *i, int *sign,
		unsigned long long *limit)
{
	*i = 0;
	*sign = 1;
	if (!s || !*s)
		return (0);
	if (s[*i] == '+' || s[*i] == '-')
	{
		if (s[*i] == '-')
			*sign = -1;
		(*i)++;
	}
	if (!s[*i])
		return (0);
	*limit = (unsigned long long)LLONG_MAX;
	if (*sign < 0)
		*limit = (unsigned long long)LLONG_MAX + 1ULL;
	return (1);
}

static int	parse_exit_value(const char *s, long long *out)
{
	unsigned long long	acc;
	unsigned long long	limit;
	int					i;
	int					sign;
	int					d;

	if (!out || !init_exit_parse(s, &i, &sign, &limit))
		return (0);
	acc = 0;
	while (s[i])
	{
		if (!ft_isdigit((unsigned char)s[i]))
			return (0);
		d = s[i] - '0';
		if (acc > (limit - (unsigned long long)d) / 10ULL)
			return (0);
		acc = acc * 10ULL + (unsigned long long)d;
		i++;
	}
	if (sign < 0 && acc == (unsigned long long)LLONG_MAX + 1ULL)
		*out = LLONG_MIN;
	else
		*out = (long long)acc * sign;
	return (1);
}

int	builtin_exit(t_ms *ms, t_node *node)
{
	long long	value;

	if (!ms || !node || !node->cmd)
		return (6);
	if (node->cmd[1] && !parse_exit_value(node->cmd[1], &value))
	{
		write(2, "exit\n", 5);
		return_b_error("exit", node->cmd[1], "numeric argument required", 0);
		return (ms->e_b = 1, ms->e_c = 2, 7);
	}
	if (ft_arrlen(node->cmd) > 2)
	{
		ft_putendl_fd("exit: too many arguments", 2);
		return (ms->e_b = 1, ms->e_c = 1, 7);
	}
	if (node->cmd[1])
	{
		ms->e_c = ((value % 256) + 256) % 256;
		return (7);
	}
	return (7);
}
