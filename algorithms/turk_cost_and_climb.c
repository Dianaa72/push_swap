#include "../push_swap.h"

//This function assumes that you applied "assign_position_to_nodes" in a and b, before calling

t_node *cheapest(t_stack *a, t_stack *b)
{
    unsigned int size;
    t_node **i_table;
    t_node **target_of;
    t_node *best;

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

void    fill_tables(t_stack *b, t_node **i_table, t_node **target_of, unsigned int size)
{
    t_node *finder;
    t_node *last;
    unsigned int   i;
    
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

t_node  *pick_best(t_stack *a, t_stack *b, t_node **target_of)
{
    t_node *best;
    t_node *finder;
    t_node *max_b;
    unsigned int    i;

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

unsigned int climb_cost(t_stack *src, t_stack *dst, t_node *candidate, t_node *target)
{
    unsigned int cost_src;
    unsigned int cost_dst;

    cost_src = how_many_r_to_climb(src, candidate);
    cost_dst = how_many_r_to_climb(dst, target);
    if (climbs_stack(src, candidate) == climbs_stack(dst, target))
        return(max(cost_src, cost_dst));
    else
        return(cost_src + cost_dst);
}

unsigned int    how_many_r_to_climb(t_stack *mountain, t_node *traveler)
{
    if (traveler->pos <= (mountain->size / 2))
        return (traveler->pos);
    return (mountain->size - traveler->pos);
}

int    climbs_stack(t_stack *mountain, t_node *traveler)
{
    if (traveler->pos <= (mountain->size / 2))
        return (1);
    return (0);
}

