## Table of contents (algorithm chapters)

- [Theory](#theory)
  - [The stacks and the nodes](#the-stacks-and-the-nodes)
  - [Index, position and target](#index-position-and-target)
  - [The cost of a move](#the-cost-of-a-move)
  - [The Turk algorithm](#the-turk-algorithm)
- [Explaining functions](#explaining-functions)
  - [The small sorters](#the-small-sorters)
    - [sort_two](#sort_two)
    - [sort_three](#sort_three)
    - [sort_five](#sort_five)
    - [little_sorters](#little_sorters)
  - [The targets](#the-targets)
    - [target_b](#target_b)
    - [target_a](#target_a)
  - [The cost](#the-cost)
    - [how_many_r_to_climb](#how_many_r_to_climb)
    - [climbs_stack](#climbs_stack)
    - [climb_cost](#climb_cost)
    - [fill_tables](#fill_tables)
    - [pick_best](#pick_best)
    - [cheapest](#cheapest)
  - [The movements](#the-movements)
    - [rotate_both](#rotate_both)
    - [turk_them](#turk_them)
  - [The phases](#the-phases)
    - [tk_phase_1](#tk_phase_1)
    - [tk_phase_2](#tk_phase_2)
    - [turk_full](#turk_full)
- [The journey of the numbers](#the-journey-of-the-numbers)

## Theory

### The stacks and the nodes

```c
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

typedef struct s_stack
{
	t_node			*head;
	unsigned int	size;
	char			name;
}					t_stack;
```

| Field | Meaning |
|-------|---------|
| `prev` / `next` | Neighbours. The list is circular: the code walks `size` nodes with `next` and never looks for `NULL`. |
| `value` | The number the user gave us. |
| `index` | The place the number will have once everything is sorted (`0` the smallest, `N - 1` the biggest). |
| `pos` | Current position in its stack (`0` = top). It changes with every move, so we recalculate it before using it. |
| `target` | The node of the other stack next to which this node will be placed. |
| `cost` | How many moves we need to push this node. |

`head` is the top of the stack, `size` the number of nodes and `name` is `'a'` or `'b'`.

### Index, position and target

We never compare `value`s, only `index`es. They are consecutive numbers from `0` to `N - 1`, so comparing is trivial and, as we will see in `fill_tables`, they can also be used as positions of an array.

The **target** is where a node will land in the other stack. The rule depends on the direction:

- **A → B (phase 1):** the target is the node of B with the **biggest index that is still smaller** than ours. This keeps B in **descending** order. If no node is smaller, the target is the **maximum** of B.
- **B → A (phase 2):** the target is the node of A with the **smallest index that is still bigger** than ours. This keeps A in **ascending** order. If no node is bigger, the target is the **minimum** of A.

We always bring the target to the top of its stack and push our node on top of it.

```
A -> B, node 5, B = [8, 6, 3, 1] (top first)

smaller than 5: 3 and 1  ->  the biggest is 3  ->  target = 3
we bring 3 to the top and push 5:  B = [5, 3, 1, 8, 6]   (cyclically still descending: 8 6 5 3 1)
```

### The cost of a move

To push a node, the node must be on top of its stack and its target on top of the other. Each node can go up with a rotate (`ra`, `rb`) or down with a reverse rotate (`rra`, `rrb`). We choose the shortest way:

```
size = 5      pos:    0  1  2  3  4
cost to top:          0  1  2  2  1
direction:            -  r  r  rr rr
```

If both nodes move in the **same direction**, we can do both at once with `rr` or `rrr`, so the cost is the **bigger** of the two. If they go in different directions, the cost is the **sum**. The final push counts 1 for every node, so we don't add it.

### The Turk algorithm

1. **Phase 1.** We push two nodes to B. Then, while A has more than 3 nodes, we push the **cheapest** one to B (see above). We finish by sorting the 3 left in A.
2. **Phase 2.** We rotate B to leave its maximum on top. Then we push everything back to A. The top of B is always the biggest one left, because B is descending. Every node goes next to its target, so A grows already sorted. At the end we rotate A to leave the minimum on top.

For 5 numbers or fewer we don't use all this: it has less overhead to use the small sorters.

## Explaining functions

### The small sorters

Used when A has 2 to 5 nodes.

#### sort_two

If the top node has a bigger index than the second one, we swap them with `sa`.

#### sort_three

- We find the maximum of A.
- If it is on top, we do `ra` and it goes to the bottom. If it is in the middle, we do `rra` and it also goes to the bottom.
- With the maximum at the bottom, only the first two may be swapped, so we do `sa` if the top is bigger than the second.

```
3 1 2  ->  ra       ->  1 2 3
2 3 1  ->  rra      ->  1 2 3
2 1 3  ->  sa       ->  1 2 3
3 2 1  ->  ra, sa   ->  1 2 3
1 3 2  ->  rra, sa  ->  1 2 3
```

#### sort_five

It also works for 4 nodes.

- While A has more than 3 nodes: we recalculate the positions, bring the **minimum** to the top and push it to B.
- We sort the 3 left with `sort_three`.
- We push everything back with `pa`. B has the two smallest numbers with the bigger one on top (it was pushed last... in reverse order), so after the pushes they land in the right order.

```
A = [4, 1, 3, 0, 2]

push 0 -> B = [0]        push 1 -> B = [1, 0]
A = [4, 3, 2] -> sort_three -> [2, 3, 4]
pa -> [1, 2, 3, 4]       pa -> [0, 1, 2, 3, 4]
```

#### little_sorters

It chooses the sorter according to the size of A and returns `1` if it handled it, `0` if not.

`return (sort_two(a), 1);` uses the comma operator: it runs the function first and then returns `1`.

### The targets

#### target_b

It finds the target in B for a node coming from A (rule of phase 1).

- We reset `candidate->target` and walk B node by node (counting `size`).
- If the node is smaller than the candidate, it is a possible target. We keep it if we don't have one yet, or if its index is bigger than the one we have.
- If there is none, the target is the maximum of B.

It is the slow version (it walks B for each node). `cheapest` uses a faster way with tables, explained below.

#### target_a

It finds the target in A for a node coming from B (rule of phase 2). The same as `target_b` but mirrored: we look for the **smallest index bigger** than the candidate, and the fallback is the **minimum** of A.

### The cost

#### how_many_r_to_climb

It tells how many rotations the node `traveler` needs to get to the top of the stack `mountain`.

- If `pos <= size / 2`, it is closer to the top: we return `pos` rotations.
- If not, it is closer to the bottom: we return `size - pos` reverse rotations.

#### climbs_stack

It tells the direction we use for that node: `1` if it goes up (`r`) and `0` if it goes down (`rr`). It uses the same condition as `how_many_r_to_climb`.

#### climb_cost

It gives the cost of pushing `candidate` to its `target`.

- We get both costs with `how_many_r_to_climb`.
- If they go in the same direction, they share moves with `rr` or `rrr`, so we return the `max`.
- If not, we return the sum.

#### fill_tables

It prepares two arrays so we find every target without walking B each time.

- `i_table[k]` holds the node of B that has index `k`, or `NULL` if that index is not in B.
- `target_of[k]` holds the node of B with the **biggest index smaller than `k`**. To get it we walk from `0` to `size - 1` keeping the last node of B we saw (`last`). Before updating `last` with the current index, we save it in `target_of[i]`. That way it only counts indexes **strictly before**.

```
N = 10, B has the indexes 2, 5 and 8

i_table:   [-, -, B2, -, -, B5, -, -, B8, -]
target_of: [-, -, -,  B2, B2, B2, B5, B5, B5, B8]
```

So target of the index 5 is B2 and the target of the index 9 is B8. With this we go from walking B for every node of A to just two walks in total.

#### pick_best

It chooses the cheapest node of A.

- We get the maximum of B for the case without target.
- For each node of A: its target is `target_of[index]`, or the maximum of B if it is `NULL`. We save the target in the node, calculate its `cost` with `climb_cost` and keep it as `best` if it is cheaper than the best one so far.
- We return `best`. If there is a tie, the first one wins.

#### cheapest

It is the entry point of the cost part.

- If A or B are empty, we return `NULL`.
- We reserve the two tables with `ft_calloc`. Their size is `a->size + b->size`, which is always **N** (the total of numbers). If any fails, we free both and return `NULL`.
- We call `fill_tables` and `pick_best`, free the tables and return the best node.

The positions (`pos`) must be calculated before calling it, as the comment of the file says.

### The movements

#### rotate_both

It does the moves that A and B can share.

- We calculate the cost of `climber` in A and of `target` in B, and the direction of the climber.
- If the directions are different, we can't share anything, so we return.
- While both costs are bigger than 0, we do `rr` (up) or `rrr` (down) and subtract 1 from both. It stops when the smaller one reaches 0. The rest is left to `rotate_to_top`.

```
cost_a = 3 (up)   cost_b = 1 (up)

rr -> cost_a = 2, cost_b = 0  ->  it stops. 2 ra are left
```

#### turk_them

It moves a node from A to B in the cheapest way.

- We take the target saved in the node.
- We do the shared moves with `rotate_both`.
- We recalculate the positions of both stacks, because `rr` and `rrr` changed them.
- We bring the candidate to the top of A and the target to the top of B with `rotate_to_top`.
- We push with `pb`.

### The phases

#### tk_phase_1

- We push two nodes to B (only if A has more than 3).
- While A has more than 3 nodes: we calculate the positions of both stacks and call `turk_them` with the node chosen by `cheapest`.
- We sort the 3 left in A with `sort_three`.

#### tk_phase_2

- We calculate the positions of B and bring its maximum to the top. Since B is descending, its top is always the biggest node left.
- While B is not empty: we recalculate the positions (A changes every round), find the target of the top of B in A with `target_a`, bring it to the top of A and push with `pa`.
- At the end A is sorted but maybe rotated, so we bring its minimum to the top.

We never rotate B in the loop: after each `pa` its new top is already the next biggest one.

#### turk_full

It is the function we call from `main` to sort.

- If A has more than 5 nodes, we do phase 1 and phase 2.
- If not, we use `little_sorters`.

## The journey of the numbers

We follow 7 numbers. We write the **indexes**, top first:

```
A = [3, 6, 0, 5, 1, 4, 2]     B = []
```

**Phase 1**

```
pb, pb            A = [0, 5, 1, 4, 2]     B = [6, 3]
```

Round 1: the node 0 has no smaller one in B, so its target is the maximum (6), which is already on top. Cost 0.

```
pb                A = [5, 1, 4, 2]        B = [0, 6, 3]
```

Round 2: the node 5 has the target 3 (the biggest smaller than 5). It is at the bottom of B, so 1 reverse rotation. Cost 1 (it is tied with other nodes, and the first one wins).

```
rrb, pb           A = [1, 4, 2]           B = [5, 3, 0, 6]
```

A has 3 nodes. We sort them:

```
rra, sa           A = [1, 2, 4]           B = [5, 3, 0, 6]
```

**Phase 2**

We bring the maximum of B to the top:

```
rrb               B = [6, 5, 3, 0]
```

| Node of B | Target in A | Moves | Result in A |
|-----------|-------------|-------|-------------|
| 6 | none bigger -> minimum (1) | none | `[6, 1, 2, 4]` |
| 5 | 6 | none | `[5, 6, 1, 2, 4]` |
| 3 | 4 | `rra` | `[3, 4, 5, 6, 1, 2]` |
| 0 | 1 | `rra, rra` | `[0, 1, 2, 3, 4, 5, 6]` |

Every row ends with `pa`. The minimum (0) is already on top, so we don't rotate more. A is sorted in 15 moves.

Summary of the flow:

```
turk_full
   |
   |-- A <= 5 ──> little_sorters ──> sort_two / sort_three / sort_five
   |
   '-- A > 5
         |
         v
     tk_phase_1:  pb, pb
         |        repeat while A > 3:
         |            cheapest ──> fill_tables + pick_best ──> best node
         |            turk_them ──> rotate_both + rotate_to_top + pb
         |        sort_three
         v
     tk_phase_2:  max of B on top
                  repeat while B is not empty:
                      target_a ──> rotate_to_top(A) ──> pa
                  min of A on top
```

The algorithm in one sentence: **push to B the node that is cheapest to move, leaving B in descending order, sort the last three, and bring everything back placing every node right before its target, so A ends sorted.**