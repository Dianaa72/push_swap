/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index_assigner.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:00:13 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 21:00:13 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	inner_index_loop(t_stack *stack, t_node *a)
{
	t_node			*b;
	unsigned int	j;
	unsigned int	n_index;

	b = stack->head;
	j = 0;
	n_index = 0;
	while (j < stack->size)
	{
		if (b->value < a->value)
			n_index++;
		b = b->next;
		j++;
	}
	a->index = n_index;
}

void	assign_index_to_nodes(t_stack *stack)
{
	t_node			*a;
	unsigned int	i;

	if (!stack || !stack->head || !stack->size)
		return ;
	a = stack->head;
	i = 0;
	while (i < stack->size)
	{
		inner_index_loop(stack, a);
		i++;
		a = a->next;
	}
}
