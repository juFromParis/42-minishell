/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_clean_space_fd.c                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/16 12:00:32 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/25 17:52:33 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/libft.h"

void	ft_putstr_clean_space_fd(char *s, int fd)
{
	int	i;
	int	space;

	if (!s)
		return ;
	i = 0;
	space = 0;
	while (s[i])
	{
		if (s[i] == ' ')
		{
			if (!space)
				write(fd, " ", 1);
			space = 1;
		}
		else
		{
			write(fd, &s[i], 1);
			space = 0;
		}
		i++;
	}
}
