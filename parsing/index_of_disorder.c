/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   index_of_disorder.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fhidalgo <fhidalgo@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 21:56:12 by dde-luca          #+#    #+#             */
/*   Updated: 2026/11/24 23:52:56 by fhidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

double	compute_disorder(t_stack *a)
{
	int				mistakes;
	unsigned int	i;
	unsigned long	total_pairs;
	t_node			*to_check;

	if (!a || !a->head || a->size < 2)
		return (0.0);
	i = 0;
	mistakes = 0;
	to_check = a->head;
	while (i < a->size - 1)
	{
		mistakes += mistake_counter(to_check, i, a->size);
		to_check = to_check->next;
		i++;
	}
	total_pairs = (unsigned long)a->size * (a->size - 1) / 2;
	if (total_pairs == 0)
		return (0.0);
	return ((double)mistakes / total_pairs);
}

int	mistake_counter(t_node *to_check, unsigned int i, unsigned int size)
{
	unsigned int	j;
	int				mistakes;
	t_node			*checker;

	mistakes = 0;
	checker = to_check->next;
	j = i + 1;
	while (j < size)
	{
		if (to_check->value > checker->value)
			mistakes++;
		checker = checker->next;
		j++;
	}
	return (mistakes);
}
