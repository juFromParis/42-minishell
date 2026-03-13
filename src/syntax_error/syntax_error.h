/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_error.h                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/26 19:15:00 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/26 19:10:13 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SYNTAX_ERROR_H
# define SYNTAX_ERROR_H

typedef struct s_token	t_token;

/* syntax_error.c */
int						return_error(char *str, char **array);
int						is_error_type(t_token *node);
int						is_error_nosub(t_token *node);
int						is_syntax_error(t_token *node);

/* syntax_ope.c */
int						is_error_ope(t_token *token);

/* syntax_cmd.c */
int						is_error_cmd(t_token *token);

/* syntax_quotes.c */
int						is_error_quote(char *str);

/* syntax_redir.c */
char					**split_redirections(const char *str);
int						is_error_redir(char *str);
char					*extract_redir_token(const char *str, int *i);

/* syntax_sub.c */
char					**gen_sub_array_str(t_token *node, int count);
char					**gen_sub_array(t_token *node, int count);

/* syntax_sub2.c */
int						is_error_between_ope(char **array, char **array_str);
int						is_error_sub(t_token *node);

#endif
