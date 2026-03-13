/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_append_char_m.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/02 20:42:45 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 20:42:48 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"

int	ft_append_char_m(t_ms *ms, char **str, char c)
{
	char	buf[2];

	buf[0] = c;
	buf[1] = '\0';
	return (ft_append_str_m(ms, str, buf));
}
