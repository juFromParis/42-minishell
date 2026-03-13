/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_exit2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 16:12:44 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 17:17:21 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/minishell.h"
#include "../env/env.h"
#include "builtins.h"
#include <limits.h>
#include <sys/wait.h>

int	src_len(char *src)
{
	int	i;
	int	len;

	i = 0;
	len = 0;
	if (!src)
		return (0);
	while (src[i])
	{
		if (src[i] != '\'' && src[i] != '\"')
			len++;
		i++;
	}
	return (len);
}
