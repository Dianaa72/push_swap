/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_phases.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:59:52 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 20:59:52 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

void	tk_phase_1(t_stack *a, t_stack *b)
{
	if (!a || !b)
		return ;
	if (a->size > 3)
	{
		pb(a, b);
		pb(a, b);
	}
	while (a->size > 3)
	{
		assign_positions_to_both(a, b);
		turk_them(a, b, cheapest(a, b));
	}
	sort_three(a);
}

void	tk_phase_2(t_stack *a, t_stack *b)
{
	t_node	*target;

	if (!a || !b)
		return ;
	assign_positions_to_nodes(b);
	rotate_to_top(b, max_node(b));
	while (b->size > 0)
	{
		assign_positions_to_both(a, b);
		target = target_a(a, b->head);
		rotate_to_top(a, target);
		pa(b, a);
	}
	assign_positions_to_nodes(a);
	rotate_to_top(a, min_node(a));
}

void	turk_full(t_stack *a, t_stack *b)
{
	if (!a || !b)
		return ;
	if (a->size > 5)
	{
		tk_phase_1(a, b);
		tk_phase_2(a, b);
	}
	else
		little_sorters(a, b);
}
