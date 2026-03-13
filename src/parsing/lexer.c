/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/15 20:16:51 by jderachi          #+#    #+#             */
/*   Updated: 2026/03/04 14:24:24 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../utils/utils.h"

t_token	*check_operator(t_ms *ms, char *str, int *i)
{
	if (str[*i] == '&' && str[*i + 1] == '&')
		return (*i += 2, new_token(ms, T_AND, ft_strdup_m(ms, "&&")));
	if (str[*i] == '&')
		return ((*i)++, new_token(ms, T_CB, ft_strdup_m(ms, "&")));
	if (str[*i] == '|' && str[*i + 1] == '|')
		return (*i += 2, new_token(ms, T_OR, ft_strdup_m(ms, "||")));
	if (str[*i] == '|')
		return ((*i)++, new_token(ms, T_PIPE, ft_strdup_m(ms, "|")));
	if (str[*i] == '(')
		return ((*i)++, new_token(ms, T_PARENT_OPEN, ft_strdup_m(ms, "(")));
	if (str[*i] == ')')
		return ((*i)++, new_token(ms, T_PARENT_CLOSE, ft_strdup_m(ms, ")")));
	return (NULL);
}

static void	skip_quotes(char *str, int *i)
{
	char	quote;

	quote = str[*i];
	(*i)++;
	while (str[*i] && str[*i] != quote)
		(*i)++;
	if (str[*i] == quote)
		(*i)++;
}

t_token	*check_word(t_ms *ms, char *str, int *i)
{
	int		start;
	int		len;
	char	*word_str;

	start = *i;
	while (str[*i] && !ft_issign(str[*i]))
	{
		if (str[*i] == '"' || str[*i] == '\'')
			skip_quotes(str, i);
		else
			(*i)++;
	}
	len = *i - start;
	if (*i > 0 && str[*i - 1] == ' ')
		len--;
	word_str = ft_strndup_m(ms, str + start, len);
	if (!word_str)
		return (NULL);
	return (new_token(ms, T_CMD, word_str));
}

t_token	*lexer(t_ms *ms, char *str)
{
	t_token	*token_list;
	t_token	*token;
	int		i;

	if (!ms || !str)
		return (NULL);
	token_list = NULL;
	i = 0;
	while (str[i])
	{
		while (ft_isspace(str[i]))
			i++;
		if (!str[i])
			break ;
		if (ft_issign(str[i]))
			token = check_operator(ms, str, &i);
		else
			token = check_word(ms, str, &i);
		if (!token)
			return (NULL);
		token_push(&token_list, token, &i);
	}
	token_add_back(&token_list, new_token(ms, T_END, NULL));
	return (token_list);
}
