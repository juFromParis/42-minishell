/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_append_str.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 14:49:48 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/24 17:53:36 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/libft.h"

int	ft_append_str(char **str, char *add)
{
	char	*tmp;

	if (!add)
		add = "";
	tmp = ft_strjoin(*str, add);
	if (!tmp)
	{
		free(*str);
		return (-1);
	}
	free(*str);
	*str = tmp;
	if (!*str)
		return (-1);
	return (1);
}
