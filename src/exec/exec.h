/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 12:13:14 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/12 10:40:33 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXEC_H
# define EXEC_H
# include "../../inc/minishell.h"
# include <errno.h>
# include <fcntl.h>
# include <stddef.h>
# include <stdlib.h>
# include <unistd.h>

typedef struct s_env	t_env;
typedef struct s_node	t_node;

/* exec_ast1.c */
char					*resolve_path(char *cmd, t_env *env);
int						execute_ast(t_ms *ms, t_node *node);

/* exec_ast2.c */
int						execute_and_node(t_ms *ms, t_node *node);
int						execute_or_node(t_ms *ms, t_node *node);
int						path_check(char *pathname);

/* exec_ast3.c */
char					*build_candidate(char *dir, char *cmd);
char					*find_executable_in_paths(char **paths, char *cmd);

/* exec_command.c */
int						execute_command_node(t_ms *ms, t_node *node);

/* exec_command2.c */
int						exec_command(t_ms *ms, char *pathname, t_node *node);
int						is_dir(const char *path);

/* exec_permissions.c */
int						check_redir_out_permissions(const char *file);

/* exec_pipe.c */
int						execute_pipe_node(t_ms *ms, t_node *node);

/* exec_redir_type.c */
int						apply_redirs(t_redir *r);
int						execute_builtin_with_redir(t_ms *ms, t_node *node);

/* exec_redir1.c */
int						redir_only_input(t_ms *ms, t_node *node);
void					apply_redirs_or_exit(t_ms *ms, t_node *node);
void					check_cmd_or_exit(t_ms *ms, t_node *node);
void					execute_or_exit(char *path, t_node *node, char **envp);

/* exec_redir2.c */
int						execute_redir_node(t_ms *ms, t_node *node);

#endif