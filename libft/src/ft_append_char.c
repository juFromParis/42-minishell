/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_append_char.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/29 14:50:29 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/10 13:59:43 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/libft.h"

int	ft_append_char(char **str, char c)
{
	char	buf[2];

	buf[0] = c;
	buf[1] = '\0';
	return (ft_append_str(str, buf));
}
