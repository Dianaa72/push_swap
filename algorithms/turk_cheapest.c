/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_cheapest.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:59:21 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 20:59:21 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_node	*cheapest(t_stack *a, t_stack *b)
{
	unsigned int	size;
	t_node			**i_table;
	t_node			**target_of;
	t_node			*best;

	if (!a || !a->head || !b || !b->head)
		return (NULL);
	size = a->size + b->size;
	i_table = ft_calloc(size, sizeof(t_node *));
	target_of = ft_calloc(size, sizeof(t_node *));
	if (!i_table || !target_of)
	{
		free(i_table);
		free(target_of);
		return (NULL);
	}
	fill_tables(b, i_table, target_of, size);
	best = pick_best(a, b, target_of);
	free(i_table);
	free(target_of);
	return (best);
}

void	fill_tables(t_stack *b, t_node **i_table, t_node **target_of,
		unsigned int size)
{
	t_node			*finder;
	t_node			*last;
	unsigned int	i;

	if (!b || !i_table || !target_of)
		return ;
	finder = b->head;
	i = 0;
	while (i < b->size)
	{
		i_table[finder->index] = finder;
		finder = finder->next;
		i++;
	}
	i = 0;
	last = NULL;
	while (i < size)
	{
		target_of[i] = last;
		if (i_table[i])
			last = i_table[i];
		i++;
	}
}

t_node	*pick_best(t_stack *a, t_stack *b, t_node **target_of)
{
	t_node			*best;
	t_node			*finder;
	t_node			*max_b;
	unsigned int	i;

	if (!a || !b || !b->head || !target_of)
		return (NULL);
	best = NULL;
	max_b = max_node(b);
	finder = a->head;
	i = 0;
	while (i < a->size)
	{
		finder->target = target_of[finder->index];
		if (!finder->target)
			finder->target = max_b;
		finder->cost = climb_cost(a, b, finder, finder->target);
		if (!best || finder->cost < best->cost)
			best = finder;
		finder = finder->next;
		i++;
	}
	return (best);
}
