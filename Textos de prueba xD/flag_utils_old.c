/*int is_flag_valid(char *argv)
{
	//ft_printf("\t\tEntramos en is_flag_valid\n");
	if (word_check(argv, "--bench"))
		return (1);
	else if (word_check(argv, "--simple"))
		return (1);
	else if (word_check(argv, "--medium"))
		return (1);
	else if (word_check(argv, "--complex"))
		return (1);
	else if (word_check(argv, "--adaptive"))
		return (1);
	//ft_printf("\t\tFlag = %s\n", argv);
	return (0);
}*/

// char    *complexity_flag(char *arg)
// {
//     char *c_flag;

//     if (there_are_complexity_flags(argv))
//     {
//         extraer flag y guardarla en variable c_flag
//         return (c_flag);
//     }
//     else
//         return (NULL);
// }

// void   is_flag_for_alg(char *c_flag)
// {
//     if (flag != "bench")
//         force_alg(a, b, c_flag);
//     else
//         benchmark (????)
// }

// int     there_are_complexity_flags(char **arg)
// {
//     int c_flag_count;

//     c_flag_count = 0;
//     while (argv)
//     {
//         if (word_check(arg, "bench"))
//             activar benchmark
//         if (flag_count < 1 && ())
//             return (1)
//     }
//     return (0)
// }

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