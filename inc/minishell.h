/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 15:06:35 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/12 10:43:48 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H
# define MINISHELL_H

# define PROMPT "minishell$ "
# define EP "minishell: "
# define SYNTAX_ERROR "syntax error near unexpected token `"

# include "../get_next_line/get_next_line.h"
# include "../libft/inc/libft.h"
# include <ctype.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

extern volatile sig_atomic_t	g_sig;

typedef struct s_env			t_env;

typedef enum e_mtype
{
	T_CHAR,
	T_CHAR_TAB,
	T_INT,
	T_INT_TAB,
	T_MAIN,
	T_TOKEN,
	T_ENV,
	T_NODE,
	T_REDIR,
	T_SPLIT
}								t_mtype;

typedef enum e_token_type
{
	T_WORD,
	T_CMD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_HEREDOC,
	T_APPEND,
	T_PARENT_OPEN,
	T_PARENT_CLOSE,
	T_AND,
	T_OR,
	T_CB,
	T_END
}								t_token_type;

typedef enum e_node_type
{
	N_CMD,
	N_PIPE,
	N_REDIR_IN,
	N_REDIR_OUT,
	N_HEREDOC,
	N_APPEND,
	N_AND,
	N_OR,
	N_SUB
}								t_node_type;

typedef struct s_token
{
	t_token_type				type;
	char						*value;
	struct s_token				*prev;
	struct s_token				*next;
}								t_token;

typedef struct s_redir
{
	char						*type;
	char						*file;
	char						*delimiter;
	char						*content;
	int							quote;
	struct s_redir				*next;
}								t_redir;

typedef struct s_node
{
	t_node_type					type;
	char						**cmd;
	int							*cmd_q;
	char						*file;
	t_redir						*redirs;
	struct s_node				*parent;
	struct s_node				*left;
	struct s_node				*right;
}								t_node;

typedef struct s_split
{
	char						**args;
	int							*quotes;
}								t_split;

typedef struct s_malloc
{
	void						*address;
	struct s_malloc				*next;
}								t_malloc;

typedef struct s_ms
{
	struct s_env				*env;
	struct s_node				*ast;
	struct s_malloc				*mlc;
	struct s_malloc				*mlc_tmp;
	int							e_b;
	int							e_c;
}								t_ms;

// GNL
char							*get_next_line(int fd);

// MALLOC
void							*ft_malloc(t_malloc **list, t_mtype type,
									size_t nb);
void							print_all_malloc(t_malloc *list);
void							free_all(t_malloc **list);
char							*ft_strdup_m(t_ms *ms, const char *s);
char							*ft_strndup_m(t_ms *ms, const char *s,
									size_t n);
char							*ft_itoa_m(t_ms *ms, int n);
char							**ft_split_m(t_ms *ms, char const *s, char c);
int								ft_append_char_m(t_ms *ms, char **str, char c);
int								ft_append_str_m(t_ms *ms, char **str,
									const char *add);

// LEXER & PARSING
t_token							*lexer(t_ms *ms, char *str);
t_token							*new_token(t_ms *ms, t_token_type type,
									char *value);
t_token							*check_operator(t_ms *ms, char *str, int *i);
t_token							*check_word(t_ms *ms, char *str, int *i);
void							token_add_back(t_token **list, t_token *new);
void							token_push(t_token **list, t_token *token,
									int *i);
void							redir_node(t_node *cmd, t_token *cur);
char							*process_line_splitting(char *input);
char							*word_splitting(char *input);
int								ft_issign(char c);
int								ft_isoperator(t_token_type type);
int								ft_isredir(char *str);
int								is_operator_char(char c);
int								ft_isws(char c);
int								is_cmd_token(t_token_type type);
int								is_redir_prefix(char *str);
int								add_redir_sub(t_ms *ms, t_node *node,
									t_token **cur);
int								check_quotes2(char *str);
int								attach_parent_redirs(t_ms *ms, t_node *node,
									t_token **cur);

// AST
t_node							*parse(t_ms *ms, t_token *cur);
t_node							*parse_logical(t_ms *ms, t_token **cur);
t_node							*parse_cmd(t_ms *ms, t_token **cur);
t_node							*parse_left(t_token **cur);
t_node							*new_node(t_ms *ms, t_node_type type,
									t_node *left, t_node *right);
t_node							*parse_left(t_token **cur);
t_redir							*redir_new(t_ms *ms, char *type, char *arg);

void							clean_expansion(t_node *node, t_env *envp);
void							redir_add_back(t_redir **list, t_redir *new);
void							clean_from_gnl(char *s);
char							**split_for_redir(t_ms *ms, char *str);

char							**split_for_arg(char const *s);
char							**add_arg(t_ms *ms, char **old_list, int size,
									char *new_arg);
char							*remove_grouping_quotes(t_ms *ms,
									const char *str);
char							*rl_or_gnl(void);
int								parse_cmd_value_into_node(t_ms *ms,
									t_node *node, char *value);
int								*add_int(t_ms *ms, int *old_list, int size,
									int new_val);
int								quote_type(const char *s);
int								ft_arrlen_int(int *arr);

// EXPAND
void							expand_exit_code(t_ms *ms, t_node *node);

// SYNTAX ERROR
void							print_tree(t_node *root);
void							print_tree_debug(t_node *root);
void							print_lexer(t_token *token);
char							**split_redirections(const char *str);
int								is_syntax_error(t_token *node);
int								is_error_ope(t_token *node);
int								is_error_cmd(t_token *node);
int								is_error_redir(char *str);
int								is_error_sub(t_token *node);
int								is_error_quote(char *str);
int								return_error(char *str, char **array);

// HEREDOC INIT
void							hd_parent_signals(void);
void							hd_restore_signals(void);
void							hd_setup_child_signals(void);
void							close_heredoc_fd(int sig);
char							*read_all_fd(int fd);
char							*collect_one_heredoc(t_ms *ms, t_redir *r,
									int *interrupted);
int								heredoc_init(t_ms *ms, t_node *node);
int								hd_interrupted(int status);
int								heredoc_pipe(t_ms *ms, t_redir *r, int fd[2],
									pid_t *pid);
int								hd_handle_line(t_redir *r, int fd_write,
									char *line);

// SIGNALS
void							sig_start(int signum, void (*handler)(int));
void							sigint_prompt(int sig);
void							sigint_exec(int sig);
void							sigquit_ignore(int sig);
void							sig_execve(void);
void							disable_echoctl(void);
int								handle_wait_status(t_ms *ms, int status);

// EXIT
void							print_exit_status(void);
void							free_lexer(t_token **token);
void							free_ast(t_node *node);
void							free_array(char **arr);
void							free_redirs(t_redir *node);
void							free_ms(t_ms *ms);
// CLEANUP
void							cleanup_readline(void);
void							cleanup_heredoc_fd(void);
void							set_heredoc_fd(int fd);

#endif