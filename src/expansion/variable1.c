/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 12:56:10 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 16:40:18 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "../utils/utils.h"
#include "expansion.h"

#define SQ_START 0
#define SQ_END 1
#define DQ_START 2
#define DQ_END 3

char	*dollar_scanner(char *str)
{
	while (*str)
	{
		if (*str == '$')
			return (str);
		str++;
	}
	return (NULL);
}

char	*safe_str_replace(t_ms *ms, char *original, char *dollar_pos,
		t_var_repl *var)
{
	size_t	prefix_len;
	size_t	suffix_len;
	size_t	new_str_len;
	char	*new_str;
	size_t	var_len;

	if (!ms || !original || !dollar_pos || !var || !var->var_name
		|| !var->env_value)
		return (NULL);
	prefix_len = (size_t)(dollar_pos - original);
	var_len = ft_strlen(var->var_name);
	suffix_len = ft_strlen(dollar_pos + 1 + var_len);
	new_str_len = prefix_len + ft_strlen(var->env_value) + suffix_len + 1;
	new_str = ft_malloc(&ms->mlc_tmp, T_CHAR, new_str_len);
	if (!new_str)
		return (NULL);
	ft_strlcpy(new_str, original, prefix_len + 1);
	ft_strlcpy(new_str + prefix_len, var->env_value, ft_strlen(var->env_value)
		+ 1);
	ft_strlcpy(new_str + prefix_len + ft_strlen(var->env_value), dollar_pos + 1
		+ var_len, suffix_len + 1);
	return (new_str);
}
