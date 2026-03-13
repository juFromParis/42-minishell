/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/11 13:02:42 by vtaniga           #+#    #+#             */
/*   Updated: 2026/03/10 16:22:28 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXPANSION_H
# define EXPANSION_H
# define WILDCARD_LITERAL_MARKER '\1'
# include "../../inc/minishell.h"
# include <dirent.h>
# include <stdio.h>

typedef struct s_node	t_node;
typedef struct s_token	t_token;
typedef struct s_env	t_env;

typedef struct s_var_repl
{
	char	*var_name;
	char	*env_value;
}						t_var_repl;

typedef enum s_quote_state
{
	NONE,
	IN_SQUOTE,
	IN_DQUOTE
}						t_quote_state;

typedef struct s_expand_helper
{
	int					i;
	int					j;
	t_quote_state		state;
	char				*pattern;
	int					start_flag;
	size_t				len;
	char				**raw_list;
}						t_expand_helper;

typedef struct s_wildcard_opts
{
	int					start_flag;
	int					end_flag;
	int					include_dotfiles;
}						t_wildcard_opts;

typedef struct s_env	t_env;

t_quote_state			update_quote_state(t_quote_state state, char c);
void					free_split(char **split);
void					remove_outer_quotes(char *str);
void					init_helper(int err, DIR *d);
void					expand_redirs(t_ms *ms, t_redir *redir);
void					keep_first_arg_only(t_node *node);
void					copy_kept_args(t_node *node, int cmd_q_len);
void					init_expand_helper(t_expand_helper *h);
void					free_exp_helper(t_expand_helper *h);
char					**init_entries(char **dir_entries, DIR *d);
char					**get_directory_entries(void);
char					**pattern_split(char const *s);
char					**expand_array(t_ms *ms, char **arg);
char					**apply_pattern_filters(char **entries,
							char **split_pattern, t_wildcard_opts *opts);
char					**safe_malloc_entries(int count);
char					*process_line_expansions(t_ms *ms, char *input);
char					*dollar_scanner(char *str);
char					**expand_wildcard(char *pattern);
char					*safe_str_replace(t_ms *ms, char *original,
							char *dollar_pos, t_var_repl *var);
char					*expand_and_unquote(t_ms *ms, char *str, int unquote);
char					*replace_variable(t_ms *ms, char *str);
char					*get_home_directory(t_env *env);
char					**insert_wild_exp(t_ms *ms, char **old, int idx,
							char **new);
char					*handle_dollar_expansion(char **arg, int i, int *j,
							t_ms *ms);
char					*build_wildcard_pattern(const char *token);
int						filter_entries_dot_start(char **entries, char *rmv);
int						filter_entries_start(char **entries, char *rmv);
int						filter_entries(char **entries, const char *rmv);
int						count_dir_entries(void);
int						parse_pattern(char *pattern, int *start_flag,
							int *end_flag);
int						search_quote(const char *str, int pos, int var_len);
int						expand_node(t_ms *ms, t_node *node);
int						expand_ast(t_node *node, t_env *env);
int						check_quotes(t_ms *ms, char *str, int *i, char *quote);
int						check_tilde(t_ms *ms, char *str, int *i, char **out);
int						check_dollar(t_ms *ms, char *str, int *i, char **out);
int						should_keep_arg(t_node *node, int i, int cmd_q_len);
int						get_cmd_q_len(int *cmd_q);
int						split_expanded_arg(t_ms *ms, t_node *node, int i,
							int *added);
#endif