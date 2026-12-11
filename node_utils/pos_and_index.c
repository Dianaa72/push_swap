/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pos_and_index.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:00:22 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 21:00:22 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	assign_positions_to_nodes(t_stack *stack)
{
	t_node			*checker;
	unsigned int	i;

	if (!stack || !stack->head)
		return ;
	i = 0;
	checker = stack->head;
	while (i < stack->size)
	{
		checker->pos = i;
		i++;
		checker = checker->next;
	}
}

void	assign_positions_to_both(t_stack *a, t_stack *b)
{
	assign_positions_to_nodes(a);
	assign_positions_to_nodes(b);
}

t_node	*max_node(t_stack *src)
{
	t_node			*finder;
	t_node			*max;
	unsigned int	i;

	if (!src || !src->head)
		return (NULL);
	i = 1;
	max = src->head;
	finder = src->head->next;
	while (i < src->size)
	{
		if (finder->index > max->index)
			max = finder;
		finder = finder->next;
		i++;
	}
	return (max);
}

t_node	*min_node(t_stack *src)
{
	t_node			*finder;
	t_node			*min;
	unsigned int	i;

	if (!src || !src->head)
		return (NULL);
	i = 1;
	min = src->head;
	finder = src->head->next;
	while (i < src->size)
	{
		if (finder->index < min->index)
			min = finder;
		finder = finder->next;
		i++;
	}
	return (min);
}
