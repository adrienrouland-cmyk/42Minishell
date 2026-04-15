/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ymoumene <ymoumene@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/11 14:45:23 by arouland          #+#    #+#             */
/*   Updated: 2026/03/01 14:37:40 by ymoumene         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H

# define MINISHELL_H

# include "libft/libft.h"
# include <dirent.h>
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum e_token_type
{
	WORD = 0,
	REDIR = 1 << 8,
	REDIR_IN = (REDIR | 1),
	REDIR_OUT = (REDIR | 2),
	REDIR_APPEND = (REDIR | 3),
	REDIR_HEREDOC = (REDIR | 4),
	OPERATOR = 1 << 16,
	PIPE = (OPERATOR | 1),
	ANDIF = (OPERATOR | 2),
	ORIF = (OPERATOR | 3),
	SUBSHELL = 1 << 24,
	IN_PARENTHESES = (SUBSHELL | 1),
	OUT_PARENTHESES = (SUBSHELL | 2),
	END = 1
}						t_token_type;

typedef struct s_token
{
	t_token_type		type;
	char				*content;
}						t_token;

typedef struct s_env_node
{
	char				*key;
	char				*value;
	struct s_env_node	*next;
	int					is_export;
}						t_env_node;

typedef struct s_env
{
	int					size;
	t_env_node			*head;
	t_env_node			*tail;
}						t_env;

typedef struct s_redir
{
	t_token_type		type;
	char				*file;
	int					heredoc_fd;
	struct s_redir		*next;
}						t_redir;

typedef struct s_argslist
{
	char				*arg;
	struct s_argslist	*next;
}						t_argslist;

typedef struct s_cmd_node
{
	t_argslist			*argslist;
	struct s_cmd_node	*next;
	t_redir				*redirs;
	t_token_type		right_sep;
	int					is_subshell;
}						t_cmd_node;

typedef struct s_cmd
{
	t_cmd_node			*head;
	t_cmd_node			*tail;
	int					size;
}						t_cmd;

typedef struct s_garbage
{
	struct s_garbage	*next;
	void				*memory;
}						t_garbage;

typedef struct s_garbage_fd
{
	struct s_garbage_fd	*next;
	int					fd;
}						t_garbage_fd;

/* main */
void					ft_minishell(char *line, t_env *env);

/* signals */
void					ft_initiaze_signals_child(void);
void					ft_initialize_signals_main(void);
void					ft_initialize_signals_heredoc(void);

/* signals_utils */
int						ft_quit(int exit_status, t_cmd_node *cmd);
void					ft_quit_heredoc(char *file);
void					ft_quit_main_multilines(char *line);
char					*ft_search_matching(char *line);

/* env */
void					ft_add_back_env(t_env *dest, t_env_node *new);
t_env					ft_initialize_env(char **envp);
void					ft_update_env(t_env *env, char *key, char *value,
							int i);
t_env_node				*ft_create_node_env(char *key, char *value, int i);

/* env_utils */
char					**ft_split_env(char const *s);
char					*ft_strdup_env(const char *s);
char					*ft_strdup_env(const char *s);

/*need_new_line*/
int						ft_need_new_line(char *line);

/* multi_lines */
char					*ft_multi_lines(char *line, t_env *env);
char					*ft_multi_lines(char *line, t_env *env);
char					*ft_read_new_line(char *read_name);

/*utils*/
char					*ft_strjoin_readline(char const *s1, char const *s2);
int						is_empty(t_env *env, char *line);

/* lexer */
t_token					**tokenize_line(char *line);
char					**ft_split_token(char const *s, char c);

/* lexer_utils */
int						ft_tab_size(char **tab);

/* split_token_utils */
int						is__quote(char c);
int						is_spe(const char *str, int i);
void					ft_free_tab(char **tab, int n);
void					ft_add_inword(int i[3], int d);

/* check_syntax */
int						check_syntax(t_token **tokens);
void					free_toktab(t_token **tokens);

/* check_syntax_utils */
int						print_syntax_error(char *token);
int						check_operator(t_token **tokens, int i);
int						check_out_paren(t_token **tokens, int i);
int						check_in_paren(t_token **tokens, int i);
int						check_redir(t_token **tokens, int i);

/* parsing */
t_cmd					*ft_parsing(char *line);

/* parsing_utils */
int						ft_toktab_size(t_token **tab);
void					ft_inialize_cmd(t_cmd *cmd);
int						ft_initialize_cmd_node(t_cmd_node **node);
void					ft_add_argslist_cmd_node(t_cmd_node *node,
							t_argslist *dest);
t_argslist				*ft_new_argslist(char *arg);

/*parsing_utils_2*/
int						ft_create_subshell(t_cmd *cmd, t_token **tokens,
							int *i);
char					*ft_get_subshell(t_token **tab, int *i);
void					ft_add_redir(t_cmd_node *node, t_token **tokens,
							int *i);
void					ft_add_back_cmd_node(t_cmd *cmd, t_cmd_node *dest);

/* expand */
void					ft_expand(t_cmd_node *node, t_env *env);
char					*ft_get_env_value(char *key_start, t_env *env,
							int *key_len);
char					*ft_delete_quotes(char *arg);

/* expand_redir*/

void					ft_expand_redirs(t_cmd_node *node, t_env *env,
							int dollar_lvl);
/* expand_utils */
char					*ft_pos_expand(char *arg, int dollar_lvl);
char					*ft_delete_quotes(char *arg);
int						ft_expand_is_in_quote(char *arg, int i, int quote_lvl);
void					ft_dispatch_arg(int i, t_argslist *arg, int out);
void					ft_dispatch_arg_expand(int i, t_argslist *arg, int out);
char					*ft_get_key(int *key_len, char *key_start);
char					*ft_join_expand(char *expand_arg, int i, int key_len,
							char *arg);

/*wildcards*/
void					ft_wildcards(t_argslist *arg, t_env *env);

/*wildcards utils*/
char					*ft_add_wildcards(char **files, char **split, int len,
							int i[2]);
void					ft_determine_wildcards(int *i, char *arg, char *pos);
char					**ft_add_file(char **files, char *file, int i);
void					ft_sort_files(char **files);
int						init_ft_get_files_directory(int *i, char ***files,
							DIR **dir, struct dirent **file);

/* exec */
int						exec_minishell(t_cmd *top_cmd, t_env *env);
int						exec_simple(t_cmd_node *cmd, t_env *env, int *last_fd);
void					exec_pipe(t_cmd_node *cmd, t_env *env, int *last_fd);
int						exec_built_in(t_cmd_node *cmd, t_env *env);

/* exec_2 */
int						exec_make_built_in(t_cmd_node *cmd, t_env *env);
void					exec_subshell(t_cmd_node *cmd, t_env *env);
void					exec_cmd(t_cmd_node *cmd, t_env *env);
void					exec_child_pipe(t_cmd_node *cmd, t_env *env,
							int *last_fd, int pipefd[2]);
void					exec_child_simple(t_cmd_node *cmd, t_env *env,
							int *last_fd);

/* exec_utils */
int						is_make_built_in(t_cmd_node *cmd);
int						is_read_built_in(t_cmd_node *cmd);
char					**argslist_to_args(t_argslist *argslist);
void					cmd_not_found(char *cmd, char **args);
void					free_tab(char **tab);

/* exec_utils_2 */
char					**t_env_to_char(t_env *env_list);
void					close_both_pipes(int pipefd[2]);
int						get_exit_status(int status);
int						skip_if_should(t_cmd_node **cmd, t_token_type *last_sep,
							int *exit_status, int *last_fd);

/* exec_utils_3 */
void					close_heredoc(t_cmd *top_cmd);
int						apply_redirections(t_redir *redirs);

/* exec_utils_4 */
int						init_exec_minishell(int *last_fd,
							t_token_type *last_sep, int *exit_status);
void					close_both_pipes_exit(int pipefd[2]);
void					wait_all_children(int wpid, int pid, int *final_status,
							int status);
t_env_node				*ft_create_node_exit_env(char *exit_status);
void					good_exec_cmd(t_cmd_node *cmd, t_env *env, int *last_fd,
							int *exit_status);

/* execve_cmd */
void					execve_cmd(char **args, char **envp, t_env *env);

/* heredoc */
int						handle_heredoc(t_cmd *cmd_list, t_env *env);
void					expand_heredoc(char **file, char **line, t_env *env);

/* expand_heredoc */
int						is_quoted(char *line);
void					ft_expand_heredoc(char **line, t_env *env);

/* built_in */
int						ft_echo(char **args);
int						ft_cd(char **args, t_env *env);
int						ft_unset(char **args, t_env *env);
int						ft_export(t_env *env, char **args);
int						ft_exit(t_env *env, char **args);
int						ft_env(t_env *env);
int						ft_pwd(void);

/*ft_export_utils*/
int						ft_is_valid_key(const char *s);
int						ft_export_error(char *arg);

/* ft_cd_utils */
void					ft_update_env_cd(t_env *env, char *key,
							char *new_value);
char					*ft_find_env_value(char *key, t_env *env);

/* ft_exec_utils */
int						tab_size(char **args);
int						ft_is_overflow(long nb, int next_nb, int negative);
int						ft_is_space(char c);

/* free */
void					ft_free_env(t_env *env);
void					ft_free_gc(void);
void					ft_free_gc_fd(void);

void					ft_child_exit(t_env *env, int status);
/* garbage_collector */
t_garbage				**ft_gc_list(void);
void					*ft_gc_malloc(size_t size, size_t nbytes);
t_garbage_fd			**ft_gc_list_fd(void);
t_garbage_fd			*ft_new_node_gc_fd(int fd);
void					ft_gc_fd(int fd);

#endif