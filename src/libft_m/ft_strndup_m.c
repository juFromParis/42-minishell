/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strndup_m.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 15:22:59 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 15:23:05 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

char	*ft_strndup_m(t_ms *ms, const char *s, size_t n)
{
	size_t	i;
	char	*dst;

	if (!s)
		return (NULL);
	dst = ft_malloc(&ms->mlc, T_CHAR, n + 1);
	if (!dst)
		return (NULL);
	i = 0;
	while (i < n && s[i])
	{
		dst[i] = s[i];
		i++;
	}
	dst[i] = '\0';
	return (dst);
}
