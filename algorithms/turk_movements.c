/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_movements.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:59:43 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 20:59:43 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_node	*target_b(t_stack *b, t_node *candidate)
{
	t_node			*finder;
	unsigned int	i;

	if (!b || !b->head || !candidate)
		return (NULL);
	i = 0;
	finder = b->head;
	candidate->target = NULL;
	while (i < b->size)
	{
		if (finder->index < candidate->index)
		{
			if (!candidate->target || finder->index > candidate->target->index)
				candidate->target = finder;
		}
		finder = finder->next;
		i++;
	}
	if (!candidate->target)
		candidate->target = max_node(b);
	return (candidate->target);
}

t_node	*target_a(t_stack *a, t_node *candidate)
{
	t_node			*finder;
	unsigned int	i;

	if (!a || !a->head || !candidate)
		return (NULL);
	i = 0;
	finder = a->head;
	candidate->target = NULL;
	while (i < a->size)
	{
		if (finder->index > candidate->index)
		{
			if (!candidate->target || finder->index < candidate->target->index)
				candidate->target = finder;
		}
		finder = finder->next;
		i++;
	}
	if (!candidate->target)
		candidate->target = min_node(a);
	return (candidate->target);
}

void	rotate_both(t_stack *a, t_stack *b, t_node *climber, t_node *target)
{
	unsigned int	cost_a;
	unsigned int	cost_b;
	int				up;

	cost_a = how_many_r_to_climb(a, climber);
	cost_b = how_many_r_to_climb(b, target);
	up = climbs_stack(a, climber);
	if (climbs_stack(a, climber) != climbs_stack(b, target))
		return ;
	while (cost_a > 0 && cost_b > 0)
	{
		if (up)
			rr(a, b);
		else if (!up)
			rrr(a, b);
		cost_a--;
		cost_b--;
	}
}

void	turk_them(t_stack *a, t_stack *b, t_node *candidate)
{
	t_node	*target;

	target = candidate->target;
	rotate_both(a, b, candidate, target);
	assign_positions_to_nodes(a);
	assign_positions_to_nodes(b);
	rotate_to_top(a, candidate);
	rotate_to_top(b, target);
	pb(a, b);
}
