/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand4.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vtaniga <vtaniga@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/25 18:11:34 by jderachi          #+#    #+#             */
/*   Updated: 2026/02/25 18:20:44 by vtaniga          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../parsing/parsing.h"
#include "expansion.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct s_pattern_ctx
{
	const char		*token;
	char			*pattern;
	int				i;
	int				j;
	t_quote_state	state;
}					t_pattern_ctx;

void	init_expand_helper(t_expand_helper *h)
{
	h->i = 0;
	h->j = 0;
	h->state = NONE;
	h->pattern = NULL;
	h->start_flag = 0;
	h->len = 0;
	h->raw_list = get_directory_entries();
}

void	free_exp_helper(t_expand_helper *h)
{
	if (h->pattern)
		free(h->pattern);
	if (h->raw_list)
		free_split(h->raw_list);
}

static void	init_pattern_ctx(t_pattern_ctx *ctx, const char *token,
		char *pattern)
{
	ctx->token = token;
	ctx->pattern = pattern;
	ctx->i = 0;
	ctx->j = 0;
	ctx->state = NONE;
}

static void	process_pattern_char(t_pattern_ctx *ctx)
{
	if ((ctx->token[ctx->i] == '\'' && ctx->state != IN_DQUOTE)
		|| (ctx->token[ctx->i] == '"' && ctx->state != IN_SQUOTE))
	{
		ctx->state = update_quote_state(ctx->state, ctx->token[ctx->i]);
		ctx->i++;
		return ;
	}
	if (ctx->token[ctx->i] == '*' && ctx->state != NONE)
		ctx->pattern[ctx->j++] = WILDCARD_LITERAL_MARKER;
	else
		ctx->pattern[ctx->j++] = ctx->token[ctx->i];
	ctx->i++;
}

char	*build_wildcard_pattern(const char *token)
{
	char			*pattern;
	t_pattern_ctx	ctx;

	if (!token)
		return (NULL);
	pattern = malloc(sizeof(char) * (ft_strlen(token) + 1));
	if (!pattern)
		return (NULL);
	init_pattern_ctx(&ctx, token, pattern);
	while (ctx.token[ctx.i])
		process_pattern_char(&ctx);
	pattern[ctx.j] = '\0';
	return (pattern);
}
