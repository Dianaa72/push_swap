/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple_and_chunks.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 01:21:33 by marvin            #+#    #+#             */
/*   Updated: 2026/12/10 01:21:33 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	o_nn_sort(t_stack *a, t_stack *b)
{
	if (!a || !b || is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		little_sorters(a, b);
		return ;
	}
	while (a->size > 3)
	{
		assign_positions_to_nodes(a);
		rotate_to_top(a, min_node(a));
		pb(a, b);
	}
	sort_three(a);
	push_all_back(a, b);
}

static unsigned int	get_chunk_size(unsigned int size)
{
	unsigned int	i;

	i = 1;
	while (i * i < size)
		i++;
	return (i);
}

static void	push_chunks_to_b(t_stack *a, t_stack *b, unsigned int chunk)
{
	unsigned int	limit;

	limit = chunk;
	while (a->size > 0)
	{
		if (a->head->index < limit)
		{
			pb(a, b);
			if (b->head->index < limit - (chunk / 2) && b->size > 1)
				rb(b);
			if (b->size == limit)
				limit += chunk;
		}
		else
			ra(a);
	}
}

void	o_nsqrtn_sort(t_stack *a, t_stack *b)
{
	if (!a || !b || is_sorted(a))
		return ;
	if (a->size <= 5)
	{
		little_sorters(a, b);
		return ;
	}
	push_chunks_to_b(a, b, get_chunk_size(a->size));
	while (b->size > 0)
	{
		assign_positions_to_nodes(b);
		rotate_to_top(b, max_node(b));
		pa(b, a);
	}
}
