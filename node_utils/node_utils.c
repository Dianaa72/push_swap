/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   list_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fhidalgo <fhidalgo@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/22 01:52:55 by fhidalgo          #+#    #+#             */
/*   Updated: 2026/11/24 23:13:06 by fhidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_node	*new_node(int value)
{
	t_node	*node;

	node = malloc(sizeof(t_node));
	if (!node)
		return (NULL);
	node->prev = node;
	node->next = node;
	node->target = NULL;
	node->value = value;
	node->index = 0;
	node->pos = 0;
	node->cost = 0;
	return (node);
}

t_node	*node_front(t_stack *stack, t_node *new)
{
	t_node	*stack_front;
	t_node	*stack_back;

	if (!stack || !new)
		return (NULL);
	if (!stack->head)
	{
		new->next = new;
		new->prev = new;
		stack->head = new;
	}
	else
	{
		stack_front = stack->head;
		stack_back = stack->head->prev;
		new->next = stack->head;
		new->prev = stack_back;
		stack_front->prev = new;
		stack_back->next = new;
		stack->head = new;
	}
	stack->size++;
	return (new);
}

t_node	*node_back(t_stack *stack, t_node *new)
{
	t_node	*stack_tail;
	t_node	*stack_head;

	if (!stack || !new)
		return (NULL);
	if (!stack->head)
	{
		new->next = new;
		new->prev = new;
		stack->head = new;
	}
	else
	{
		stack_tail = stack->head->prev;
		stack_head = stack->head;
		new->next = stack_head;
		new->prev = stack_tail;
		stack_tail->next = new;
		stack_head->prev = new;
	}
	stack->size++;
	return (new);
}

t_node	*node_drag(t_stack *origin, t_node *victim)
{
	t_node	*prev;
	t_node	*next;

	if (!victim || !origin || !origin->head)
		return (NULL);
	prev = victim->prev;
	next = victim->next;
	if (origin->size == 1)
		origin->head = NULL;
	else
	{
		prev->next = victim->next;
		next->prev = victim->prev;
		if (origin->head == victim)
			origin->head = next;
	}
	victim->next = NULL;
	victim->prev = NULL;
	origin->size--;
	return (victim);
}
