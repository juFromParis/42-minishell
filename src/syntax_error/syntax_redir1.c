/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   syntax_redir1.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/15 14:58:27 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/26 19:10:06 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "syntax_error.h"

static int	is_redir_in_out(char c)
{
	return (c == '<' || c == '>');
}

static int	is_space_str(const char *s)
{
	int	i;

	if (!s)
		return (0);
	i = 0;
	while (s[i])
	{
		if (s[i] != ' ' && s[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

static char	*extract_word_until_redir(const char *str, int *i)
{
	int		start;
	char	quote;
	char	*tok;

	start = *i;
	quote = 0;
	while (str[*i])
	{
		if (!quote && (str[*i] == '\'' || str[*i] == '"'))
			quote = str[*i];
		else if (quote && str[*i] == quote)
			quote = 0;
		if (!quote && is_redir_in_out(str[*i]))
			break ;
		(*i)++;
	}
	tok = ft_substr(str, start, *i - start);
	if (!tok)
		return (NULL);
	if (is_space_str(tok))
	{
		free(tok);
		tok = ft_strdup(" ");
	}
	return (tok);
}

char	*extract_redir_token(const char *str, int *i)
{
	char	c;

	if (!is_redir_in_out(str[*i]))
		return (extract_word_until_redir(str, i));
	c = str[*i];
	if (str[*i + 1] == c)
	{
		*i += 2;
		return (ft_substr(str, *i - 2, 2));
	}
	(*i)++;
	return (ft_substr(str, *i - 1, 1));
}
