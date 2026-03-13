/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   splitting.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jderachi <jderachi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/02/20 22:51:38 by vtaniga           #+#    #+#             */
/*   Updated: 2026/02/25 15:59:11 by jderachi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../inc/minishell.h"
#include "../expansion/expansion.h"

static void	line_splitting_init(int *i, int *j, int *state, int *prev_space)
{
	*i = 0;
	*j = 0;
	*state = NONE;
	*prev_space = 0;
}

static char	*trim_spaces(char *input)
{
	int	start;
	int	end;
	int	i;
	int	j;

	if (!input || input[0] == '\0')
		return (input);
	start = 0;
	while (input[start] == ' ')
		start++;
	end = ft_strlen(input) - 1;
	while (end > start && input[end] == ' ')
		end--;
	i = start;
	j = 0;
	while (i <= end)
		input[j++] = input[i++];
	input[j] = '\0';
	return (input);
}

static int	write_split_char(char *input, char c, int *j, int prev_space)
{
	if (c == ' ' || c == '\t')
	{
		if (!prev_space)
		{
			input[(*j)++] = ' ';
			return (1);
		}
		return (1);
	}
	input[(*j)++] = c;
	return (0);
}

char	*process_line_splitting(char *input)
{
	int	i;
	int	j;
	int	state;
	int	prev_space;

	if (!input)
		return (NULL);
	line_splitting_init(&i, &j, &state, &prev_space);
	while (input[i])
	{
		state = update_quote_state(state, input[i]);
		if ((input[i] == ' ' || input[i] == '\t') && state == NONE)
			prev_space = write_split_char(input, input[i], &j, prev_space);
		else
			prev_space = write_split_char(input, input[i], &j, 0);
		i++;
	}
	input[j] = '\0';
	return (trim_spaces(input));
}
