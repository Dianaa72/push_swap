/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: marvin <marvin@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/10 02:07:58 by marvin            #+#    #+#             */
/*   Updated: 2026/12/10 02:07:58 by marvin           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../push_swap.h"

t_stats	*get_stats(void)
{
	static t_stats	stats;

	return (&stats);
}

static void	putnbr_err(int n)
{
	char	c;

	if (n >= 10)
		putnbr_err(n / 10);
	c = (n % 10) + '0';
	write(2, &c, 1);
}

static void	print_disorder_err(double d)
{
	int	int_part;
	int	dec_part;

	int_part = (int)(d * 100);
	dec_part = (int)((d * 10000) + 0.5) % 100;
	write(2, "[bench] disorder: ", 18);
	putnbr_err(int_part);
	write(2, ".", 1);
	if (dec_part < 10)
		write(2, "0", 1);
	putnbr_err(dec_part);
	write(2, "%\n", 2);
}

static void	print_ops_err(t_stats *s)
{
	write(2, "[bench] total_ops: ", 19);
	putnbr_err(s->total);
	write(2, "\n[bench] sa: ", 13);
	putnbr_err(s->sa);
	write(2, " sb: ", 5);
	putnbr_err(s->sb);
	write(2, " ss: ", 5);
	putnbr_err(s->ss);
	write(2, " pa: ", 5);
	putnbr_err(s->pa);
	write(2, " pb: ", 5);
	putnbr_err(s->pb);
	write(2, "\n[bench] ra: ", 13);
	putnbr_err(s->ra);
	write(2, " rb: ", 5);
	putnbr_err(s->rb);
	write(2, " rr: ", 5);
	putnbr_err(s->rr);
	write(2, " rra: ", 6);
	putnbr_err(s->rra);
	write(2, " rrb: ", 6);
	putnbr_err(s->rrb);
	write(2, " rrr: ", 6);
	putnbr_err(s->rrr);
	write(2, "\n", 1);
}

void	print_bench(t_config *cfg)
{
	t_stats	*s;

	if (!cfg->bench)
		return ;
	s = get_stats();
	print_disorder_err(s->disorder);
	write(2, "[bench] strategy: ", 18);
	write(2, cfg->alg, ft_strlen(cfg->alg));
	write(2, " / ", 3);
	if (s->strategy_used)
		write(2, s->strategy_used, ft_strlen(s->strategy_used));
	write(2, "\n", 1);
	print_ops_err(s);
}
