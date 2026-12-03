#include "../push_swap.h"

int is_sorted(t_stack *a)
{
    t_node *checker;
    unsigned int i;

    if (!a || a->size < 2)
        return (1);
    checker = a->head;
    i = 0;
    while (i < a->size - 1)
    {
        if (checker->index > checker->next->index)
            return (0);
        checker = checker->next;
        i++;
    }
    return (1);
}

int max_bits(t_stack *a)
{
    unsigned int num;
    unsigned int bits;

    num = a->size - 1;
    bits = 0;
    while (num)
    {
        num = num >> 1;
        bits++;
    }
    return (bits);
}

void radix_pass(t_stack *a, t_stack *b, unsigned int bit)
{
    unsigned int i;
    unsigned int size;
    int bit_value;

    if (!a || !b)
        return ;
    i = 0;
    size = a->size;
    while (i < size)
    {
        bit_value = (a->head->index >> bit) & 1;
        if (a->head->index == bit_value)
            ra(a);
        else
            pb(a, b);
        i++;   
    }
}

void radix_all(t_stack *a, t_stack *b)
{
    int max;
    int bit;


    if (!a || !b || is_sorted(a) || a->size < 5) //probablemnte lo del 5 no hace falta se comprueba antes
        return ;
    max = max_bits(a);
    bit = 0;
    while (bit < max_bits)
    {
        radix_pass(a, b, bit);
        push_all_back(a, b);
        bit++;
    }
}
