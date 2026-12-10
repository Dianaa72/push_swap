#include "../push_swap.h"

t_node *cheapest_old(t_stack *a, t_stack *b)
{
    unsigned int i;
    unsigned int size;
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