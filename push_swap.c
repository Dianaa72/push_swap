/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fhidalgo <fhidalgo@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 01:23:27 by fhidalgo          #+#    #+#             */
/*   Updated: 2026/11/25 13:10:49 by fhidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	exit_error(t_stack *a, t_stack *b)
{
	free_stack(a);
	free_stack(b);
	write(2, "Error\n", 6);
	return (1);
}

static int	parse_args(char **argv, t_stack *a, t_config *cfg)
{
	while (*argv)
	{
		if ((*argv)[0] == '-' && (*argv)[1] == '-')
		{
			if (!parse_flag(*argv, cfg))
				return (0);
		}
		else if (is_valid_number_str(*argv))
		{
			if (has_spaces(*argv) && !string_to_node(a, *argv))
				return (0);
			else if (!has_spaces(*argv) && !num_to_node(a, *argv))
				return (0);
		}
		else if (!file_to_node(a, *argv))
			return (0);
		argv++;
	}
	return (1);
}

int	main(int argc, char *argv[])
{
	t_stack		*a;
	t_stack		*b;
	t_config	cfg;

	if (argc < 2)
		return (write(2, "\tArgumentos insuficientes\n", 26), 1);
	argv++;
	if (has_nulls(argv))
		return (1);
	a = new_stack('a');
	b = new_stack('b');
	init_config(&cfg);
	if (!parse_args(argv, a, &cfg) || a->size == 0 || there_are_duplicates(a))
		return (exit_error(a, b));
	assign_index_to_nodes(a);
	assign_positions_to_nodes(a);
	ft_printf("Flag alg: %s | Bench: %d\n", cfg.alg, cfg.bench);
	print_stack(a);
	free_stack(a);
	free_stack(b);
	return (0);
}

/*int	main(int argc, char *argv[])
{
	t_stack	*a;
	t_stack	*b;

	if (argc < 2)
		return (write(2, "\tArgumentos insuficientes\n", 26), 0);
	argv++;
	if (has_nulls(argv))
		return (write(2, "\tArgumento nulo\n", 16), 0);
	a = new_stack('a');
	b = new_stack('b');
	while (*argv)
	{
		if (has_spaces(*argv))
		{
			if (!has_morethan_digits(*argv))
				string_to_node(a, *argv);
			//write(2, "\tEl argumento tiene espacios\n", 30);
		}
		else if (full_dash_check(argv) && !is_flag_valid(*argv))
			num_to_node(a, *argv);
		argv++;
	}
	stack_size_assigner(a);
	if (there_are_duplicates(a))
	{
		free_stack(a);
		return (write(2, "\tError: duplicates found\n", 26), 0);
	}
	assign_index_to_nodes(a);
	assign_positions_to_nodes(a);
	print_stack(a);
	ft_printf("\nOrdenando...\n");
	//turk_full(a, b);
	radix_all(a, b);
	//print_stack(a);
	return (0);
}*/