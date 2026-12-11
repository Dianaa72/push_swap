/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: fhidalgo <fhidalgo@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/20 01:29:27 by fhidalgo          #+#    #+#             */
/*   Updated: 2026/11/25 12:43:55 by fhidalgo         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

/* SYSTEM LIBRARIES */
# include <limits.h> //Para el valor máximo de int
# include <stddef.h>

/* OWN LIBRARIES */
# include "libft/libft.h"
# include "printf/ft_printf.h"

/* STRUCTS */

typedef struct s_node
{
	struct s_node	*prev;
	struct s_node	*next;
	struct s_node	*target;
	int				value;
	unsigned int	index;
	unsigned int	pos;
	unsigned int	cost;
}					t_node;

typedef struct s_stats
{
	double	disorder;
	char	*strategy_used;
	int		total;
	int		sa;
	int		sb;
	int		ss;
	int		pa;
	int		pb;
	int		ra;
	int		rb;
	int		rr;
	int		rra;
	int		rrb;
	int		rrr;
}			t_stats;

typedef struct s_stack
{
	t_node			*head;
	unsigned int	size;
	char			name;
}					t_stack;

typedef struct s_config
{
	char	*alg;       // "simple", "medium", "complex" o "adaptive" 
	//(por defecto)
	int	bench;      // 0 o 1 si aparece --bench
	int	alg_count;  // Contador de flags de algoritmo (máximo 1)
}					t_config;

t_stats	*get_stats(void);
void	print_bench(t_config *cfg);

/* LITTLE SORTING ALGORITHMS */

void 				sort_two(t_stack *a);
void 				sort_three(t_stack *a);
void 				sort_five(t_stack *a, t_stack *b);
int					little_sorters(t_stack *a, t_stack *b);

/* TURK */

t_node 				*cheapest(t_stack *a, t_stack *b);
void   				fill_tables(t_stack *b, t_node **i_table, t_node **target_of, unsigned int size);
t_node  			*pick_best(t_stack *a, t_stack *b, t_node **target_of);

unsigned int 		climb_cost(t_stack *src, t_stack *dst, t_node *candidate, t_node *target);
unsigned int   		how_many_r_to_climb(t_stack *mountain, t_node *traveler);
int    				climbs_stack(t_stack *mountain, t_node *traveler);

t_node  			*target_b(t_stack *b, t_node *candidate);
t_node  			*target_a(t_stack *a, t_node *candidate);
void    			rotate_both(t_stack *a, t_stack *b, t_node *climber, t_node *target);
void 				turk_them(t_stack *a, t_stack *b, t_node *candidate);

void				tk_phase_1(t_stack *a, t_stack *b);
void				tk_phase_2(t_stack *a, t_stack *b);
void				turk_full(t_stack *a, t_stack *b);

/* RADIX */

int is_sorted(t_stack *a);
int max_bits(t_stack *a);
void radix_pass(t_stack *a, t_stack *b, unsigned int bit);
void radix_all(t_stack *a, t_stack *b);

/* STACK UTILS*/

t_stack				*new_stack(char name);
void				free_stack(t_stack *victim);
unsigned int		stack_size_assigner(t_stack *stack);

void				print_stack(t_stack *src);

int					there_are_duplicates(t_stack *stack);
void 			 	assign_index_to_nodes(t_stack *stack);
void 				assign_positions_to_nodes(t_stack *stack);
void 				assign_positions_to_both(t_stack *a, t_stack *b);

/* LIST UTILS */

t_node				*new_node(int value);
t_node				*node_front(t_stack *stack, t_node *new);
t_node				*node_back(t_stack *stack, t_node *new);
t_node				*node_drag(t_stack *origin, t_node *victim);

t_node				*max_node(t_stack *src);
t_node 				*min_node(t_stack *src);

/* OPERATIONS */

int				swap(t_stack *src);
int				push(t_stack *src, t_stack *dst, t_node *node);
int				rotate(t_stack *src);
int				r_rotate(t_stack *src);

void				sa(t_stack *a);
void				pa(t_stack *a, t_stack *b);
void				ra(t_stack *a);
void				rra(t_stack *a);

void				sb(t_stack *b);
void				pb(t_stack *b, t_stack *a);
void				rb(t_stack *b);
void				rrb(t_stack *b);

void				ss(t_stack *a, t_stack *b);
void				rr(t_stack *a, t_stack *b);
void				rrr(t_stack *a, t_stack *b);

void				rotate_to_top(t_stack *src, t_node *climber);
unsigned	int		max(unsigned int n, unsigned int m);
void 				push_all_back(t_stack *a, t_stack *b);

/* FROM ARGV TO NODE FUNCTIONS */

int					num_to_node(t_stack *a, char *s);
int					string_to_node(t_stack *a, char *s);
int					file_to_node(t_stack *a, char *filepath);

int					is_too_much_for_int(char *s);
long				ft_atol(char *nptr);
int 				word_check(char *src, char *word);

/* PUSH SWAP MAIN CHECKER */

int					ft_istarget(int target, int c);
int					has_nulls(char **s);
int					has_morethan_digits(char *s);
int					has_spaces(char *s);

int					full_dash_check(char **argv);
int					is_flag_valid(char *argv);

int					is_valid_number_str(char *s);

void				init_config(t_config *cfg);
int					parse_flag(char *arg, t_config *cfg);
int					is_flag_valid(char *arg);

/* LIST UTILS*/

double				compute_disorder(t_stack *a);
int 				mistake_counter(t_node *to_check, unsigned int i, unsigned int size);

void				adaptive_alg(t_stack *a, t_stack *b);
void				alg_chooser(t_stack *a, t_stack *b, t_config *cfg);
void				o_nn_sort(t_stack *a, t_stack *b);
void				o_nsqrtn_sort(t_stack *a, t_stack *b);
int					file_to_node(t_stack *a, char *filename);

#endif