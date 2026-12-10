/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   alg_chooser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 01:18:53 by marvin            #+#    #+#             */
/*   Updated: 2026/12/10 01:18:53 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

static int	is_alg(char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	if (len1 != len2)
		return (0);
	return (ft_strncmp(s1, s2, len1) == 0);
}

void	adaptive_alg(t_stack *a, t_stack *b)
{
	double	disorder;

	disorder = get_stats()->disorder;
	if (a->size <= 5 || disorder < 0.2)
	{
		get_stats()->strategy_used = "O(n^2)";
		turk_full(a, b);
	}
	else if (disorder < 0.5)
	{
		get_stats()->strategy_used = "O(n sqrt(n))";
		o_nsqrtn_sort(a, b);
	}
	else
	{
		get_stats()->strategy_used = "O(n log n)";
		radix_all(a, b);
	}
}

static void	run_forced_alg(t_stack *a, t_stack *b, char *alg)
{
	if (is_alg(alg, "simple"))
	{
		get_stats()->strategy_used = "O(n^2)";
		turk_full(a, b);
	}
	else if (is_alg(alg, "medium"))
	{
		get_stats()->strategy_used = "O(n sqrt(n))";
		o_nsqrtn_sort(a, b);
	}
	else
	{
		get_stats()->strategy_used = "O(n log n)";
		radix_all(a, b);
	}
}

void	alg_chooser(t_stack *a, t_stack *b, t_config *cfg)
{
	if (!a || !b)
		return ;
	get_stats()->disorder = compute_disorder(a);
	if (is_sorted(a))
	{
		get_stats()->strategy_used = "O(1)";
		return ;
	}
	if (is_alg(cfg->alg, "adaptive"))
		adaptive_alg(a, b);
	else
		run_forced_alg(a, b, cfg->alg);
}

//small_sort = para ordenar stacks menores a 5 números
//force_alg = será una función int que será 1 sólo si se ha especificado una flag de ordenación concreta que NO sea adaptative
//o_n_sort = el que ordena en complejidad n
//o_nsqrtn_sort = el que ordena en complejidad n raiz2 n
//o_nlogn_sort = el que ordena en complejidad n log n