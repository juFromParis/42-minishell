/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/16 15:10:55 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/12 10:31:37 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

typedef struct s_ms		t_ms;
typedef struct s_node	t_node;
typedef struct s_env	t_env;
int						is_builtin_command(char *cmd);
int						cd_handle_absolute_path(char *path,
							char **resolved_path);
int						cd_build_combined_path(t_ms *ms, char **combined);
int						cd_handle_relative_path(t_ms *ms, char *path,
							char **resolved_path);
int						cd_change_directory(t_ms *ms, char *resolved_path);
int						resolve_dotdot_process_parts(char **parts, int *count,
							int i);
char					*resolve_dotdot_append_part(char *result,
							const char *part, int add_slash);
char					*resolve_dotdot_build_result(char **parts, int count);
char					*resolve_dotdot(const char *path);
char					*cd_resolve_path(t_node *node, t_env *env);
int						builtin_cd(t_ms *ms, t_node *node);
int						builtin_pwd(t_ms *ms);
int						builtin_echo(t_ms *ms, t_node *node);
int						builtin_env(t_ms *ms);
int						builtin_exit(t_ms *ms, t_node *node);
int						builtin_export(t_ms *ms, t_node *node);
int						builtin_unset(t_ms *ms, t_node *node);
int						execute_builtin_command(t_ms *ms, t_node *node);
int						return_b_error(char *type, char *value, char *error,
							int exp);
int						src_len(char *src);
char					*expand_var(char *str, t_env *env);
char					*resolve_folder_path(t_node *node);
char					*remove_quotes(char *str);

#endif