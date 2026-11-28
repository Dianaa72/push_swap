#include "../push_swap.h"

t_node find_target_b(t_stack *b, t_node *candidate)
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
        if (finder->index < candidate->index && (!target || finder->index > target->index))
        {
            target = finder;
            finder = finder->next;
            i++;
        }
    }
}