/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_append_str_m.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 20:42:20 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 16:10:46 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	ft_append_str_m(t_ms *ms, char **str, const char *add)
{
	char	*tmp;
	size_t	len1;
	size_t	len2;

	if (!ms || !str)
		return (-1);
	if (!add)
		add = "";
	if (!*str)
		*str = "";
	len1 = ft_strlen(*str);
	len2 = ft_strlen(add);
	tmp = ft_malloc(&ms->mlc_tmp, T_CHAR, len1 + len2 + 1);
	if (!tmp)
		return (-1);
	ft_memcpy(tmp, *str, len1);
	ft_memcpy(tmp + len1, add, len2);
	tmp[len1 + len2] = '\0';
	*str = tmp;
	return (1);
}
