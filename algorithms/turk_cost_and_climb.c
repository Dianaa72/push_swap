/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk_cost_and_climb.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 20:59:29 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 20:59:29 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

unsigned int	climb_cost(t_stack *src, t_stack *dst, t_node *candidate,
		t_node *target)
{
	unsigned int	cost_src;
	unsigned int	cost_dst;

	cost_src = how_many_r_to_climb(src, candidate);
	cost_dst = how_many_r_to_climb(dst, target);
	if (climbs_stack(src, candidate) == climbs_stack(dst, target))
		return (max(cost_src, cost_dst));
	else
		return (cost_src + cost_dst);
}

unsigned int	how_many_r_to_climb(t_stack *mountain, t_node *traveler)
{
	if (traveler->pos <= (mountain->size / 2))
		return (traveler->pos);
	return (mountain->size - traveler->pos);
}

int	climbs_stack(t_stack *mountain, t_node *traveler)
{
	if (traveler->pos <= (mountain->size / 2))
		return (1);
	return (0);
}
