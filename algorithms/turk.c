#include "../push_swap.h"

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

unsigned int climb_cost(t_stack *a, t_stack *b, t_node *candidate, t_node *target)
{
    unsigned int cost_a;
    unsigned int cost_b;

    cost_a = how_many_r_to_climb(a, candidate);
    cost_b = how_many_r_to_climb(b, target);
    if (climbs_stack(a, candidate) == climbs_stack(b, target))
        return (max(cost_a, cost_b))
    else
        return (cost_a + cost_b);
}

t_node *target_b(t_stack *b, t_node *candidate)
{
    t_node *finder;
    t_node *target;
    unsigned int i;

    if (!b || !b->head)
        return (NULL);
    i = 0;
    target = NULL;
    finder = b->head;
    while (i < b->size)
    {
        if (finder->index < candidate->index)
        {
            if (!target || finder->index > target->index)
                target = finder;
        }
        finder = finder->next;
        i++;
    }
    if (!target)
        target = max_node(b);
    return (target);
}