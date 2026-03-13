/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 11:41:00 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 13:55:20 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ENV_H
# define ENV_H
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct s_ms	t_ms;

typedef struct s_env
{
	char			*variable;
	char			*value;
	struct s_env	*next;
}					t_env;

t_env				*parse_env(t_ms *ms, char *envp[]);
char				**to_envp(t_env *env);
char				*get_variable_name(t_ms *ms, const char *str, int *len);
int					add_env(t_ms *ms, char *variable, char *value);
int					set_env(t_ms *ms, char *variable, char *value);
int					update_return_value_env(t_ms *ms, int return_value);
char				*get_env_value(t_env *env_list, char *variable);
int					env_var_exists(t_env *env_list, char *variable);
void				add_or_set(t_ms *ms, char *key, char *value);
void				free_env(t_env *env_list);
void				print_env_list(t_env *env_list);
void				print_env(char *envp[]);
void				sort_env_list(t_env **arr, int n);
void				print_export_list(t_env *env_list);

#endif