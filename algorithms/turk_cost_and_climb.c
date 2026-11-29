#include "../push_swap.h"

//This function assumes that you applied "assign_position_to_nodes" in a and b, before calling
t_node *cheapest(t_stack *a, t_stack *b)
{
    unsigned int i;
    t_node  *finder;
    t_node *target;
    t_node *best;

    if (!a || !a->head)
        return (NULL);
    i = 0;
    finder = a->head;
    best = NULL;
    while (i < a->size)
    {
        target = target_b(b, finder);
        finder->cost = climb_cost(a, b, finder, target);
        if (!best || finder->cost < best->cost)
            best = finder;
        i++;
        finder = finder->next;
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

