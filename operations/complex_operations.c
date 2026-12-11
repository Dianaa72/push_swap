/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_operations.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:00:56 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 21:00:56 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static void	do_rotate(t_stack *src, int reverse)
{
	if (!reverse && src->name == 'a')
		ra(src);
	else if (!reverse && src->name == 'b')
		rb(src);
	else if (reverse && src->name == 'a')
		rra(src);
	else if (reverse && src->name == 'b')
		rrb(src);
}

void	rotate_to_top(t_stack *src, t_node *climber)
{
	unsigned int	i;

	i = 0;
	if (climber->pos <= (src->size / 2))
	{
		while (i < climber->pos)
		{
			do_rotate(src, 0);
			i++;
		}
	}
	else
	{
		while (i < src->size - climber->pos)
		{
			do_rotate(src, 1);
			i++;
		}
	}
}

void	push_all_back(t_stack *a, t_stack *b)
{
	if (!a || !b || !b->head)
		return ;
	while (b->size)
		pa(b, a);
}

unsigned int	max(unsigned int n, unsigned int m)
{
	if (n > m)
		return (n);
	return (m);
}
