/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   variable2.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/21 17:15:10 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 16:40:22 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../env/env.h"
#include "../utils/utils.h"
#include "expansion.h"

static char	*replace_exit_code(t_ms *ms, char *str, char *dollar_pos)
{
	char		*val_str;
	char		*new_str;
	t_var_repl	var;

	if (!ms)
		return (NULL);
	val_str = ft_itoa_m(ms, ms->e_c);
	if (!val_str)
		return (NULL);
	var.var_name = "?";
	var.env_value = val_str;
	new_str = safe_str_replace(ms, str, dollar_pos, &var);
	return (new_str);
}

static int	var_repl(t_ms *ms, char *dollar_pos, t_var_repl *var, int *var_len)
{
	char	*var_name;
	char	*env_value;

	var_name = get_variable_name(ms, dollar_pos + 1, var_len);
	if (!var_name)
		return (0);
	env_value = get_env_value(ms->env, var_name);
	var->var_name = var_name;
	if (!env_value)
		var->env_value = "";
	else
		var->env_value = env_value;
	return (1);
}

char	*replace_variable(t_ms *ms, char *str)
{
	char		*dollar_pos;
	t_var_repl	var;
	int			var_len;

	if (!ms || !str || !ms->env)
		return (NULL);
	dollar_pos = dollar_scanner(str);
	if (!dollar_pos)
		return (NULL);
	if (*(dollar_pos + 1) == '\0')
		return (NULL);
	if (*(dollar_pos + 1) == '?')
		return (replace_exit_code(ms, str, dollar_pos));
	if (!ft_isalnum(*(dollar_pos + 1)) && *(dollar_pos + 1) != '_')
		return (NULL);
	if (!var_repl(ms, dollar_pos, &var, &var_len))
		return (NULL);
	return (safe_str_replace(ms, str, dollar_pos, &var));
}
