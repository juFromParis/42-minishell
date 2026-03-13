/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/27 11:24:45 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 16:38:36 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef INIT_H
# define INIT_H
# include "../inc/minishell.h"
# include "./env/env.h"
# include "./exec/exec.h"
# include "./expansion/expansion.h"

void	clean_from_gnl(char *s);
char	*rl_or_gnl(void);
void	init_ms(t_ms *ms, char **envp_raw);
void	init_shlvl(t_ms *ms);

#endif