/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flag_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dde-luca <dde-luca@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/11 21:01:18 by dde-luca          #+#    #+#             */
/*   Updated: 2026/12/11 21:01:18 by dde-luca         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

include "../push_swap.h"

static int	is_exact_match(char *s1, char *s2)
{
	size_t	len1;
	size_t	len2;

	len1 = ft_strlen(s1);
	len2 = ft_strlen(s2);
	if (len1 != len2)
		return (0);
	if (ft_strncmp(s1, s2, len1) == 0)
		return (1);
	return (0);
}

int	is_flag_valid(char *arg)
{
	if (is_exact_match(arg, "--bench"))
		return (1);
	if (is_exact_match(arg, "--simple"))
		return (1);
	if (is_exact_match(arg, "--medium"))
		return (1);
	if (is_exact_match(arg, "--complex"))
		return (1);
	if (is_exact_match(arg, "--adaptive"))
		return (1);
	return (0);
}

void	init_config(t_config *cfg)
{
	cfg->alg = "adaptive";
	cfg->bench = 0;
	cfg->alg_count = 0;
}

int	parse_flag(char *arg, t_config *cfg)
{
	if (!is_flag_valid(arg))
		return (0);
	if (is_exact_match(arg, "--bench"))
	{
		if (cfg->bench == 1)
			return (0);
		cfg->bench = 1;
		return (1);
	}
	cfg->alg_count++;
	if (cfg->alg_count > 1)
		return (0);
	cfg->alg = arg + 2;
	return (1);
}
