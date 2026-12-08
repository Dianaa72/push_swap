#include "../push_swap.h"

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
      //ft_printf("\t\tEntramos en is_flag_valid\n");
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
    //ft_printf("\t\tFlag = %s\n", argv);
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