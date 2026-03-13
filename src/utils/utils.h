/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 12:03:39 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/06 09:48:22 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H
# include <stddef.h>
# include <stdlib.h>

size_t	ft_strcpy(char *dest, char *src);
int		ft_revstrncmp(const char *s1, const char *s2, size_t n);
char	**ft_split_path(const char *s, char c);

#endif