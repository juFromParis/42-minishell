/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/06 13:49:12 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/02 20:18:27 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSING_H
# define PARSING_H
# include <unistd.h>

typedef struct s_token	t_token;
typedef struct s_node	t_node;

char					**insert_arg(char **old_list, size_t wild_index,
							char **new_args);
void					free_str_array_partial(char **arr, size_t n);
int						copy_new_args(char **new_list, char **new_args,
							size_t start_index);
int						gen_new_list(char **new_list, char **old_list,
							size_t wild_index, char **new_args);
#endif