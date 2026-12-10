*This project has been created as part of the 42's curriculum by fhidalgo and dde-luca*

# Push Swap

## Table of contents

- [Push Swap](#push-swap)
  - [Description](#description)
  - [Instructions](#instructions)
    - [Compiling](#compiling)
    - [Usage](#usage)
    - [Flags](#flags)
    - [Bench output](#bench-output)
  - [Recursos](#recursos)
    - [References](#references)
    - [Use of AI](#use-of-ai)
- [Explaining the code](#explaining-the-code)
  - [Data structures](#data-structures)
  - [Program flow](#program-flow)
  - [Parsing](#parsing)
  - [Operations](#operations)
  - [Index and disorder](#index-and-disorder)
  - [Algorithm chooser](#algorithm-chooser)
  - [Little sorters (2 to 5 numbers)](#little-sorters-2-to-5-numbers)
  - [Simple: Turk algorithm](#simple-turk-algorithm)
  - [Medium: chunks](#medium-chunks)
  - [Complex: radix](#complex-radix)

## Description

Push Swap sorts a stack of integers using only a limited set of operations and a second auxiliary stack. The goal is to print the **shortest possible list of operations** that leaves stack `a` sorted in ascending order (smallest on top) and stack `b` empty.

Available operations:

| Operation | Effect |
|-----------|--------|
| `sa` / `sb` / `ss` | Swap the first two elements of `a` / `b` / both |
| `pa` / `pb` | Push the top of `b` to `a` / the top of `a` to `b` |
| `ra` / `rb` / `rr` | Rotate up (first element goes last) `a` / `b` / both |
| `rra` / `rrb` / `rrr` | Reverse rotate (last element goes first) `a` / `b` / both |

The program implements **three strategies** plus an **adaptive** mode that picks one depending on how disordered the input is:

| Flag | Algorithm | Complexity |
|------|-----------|------------|
| `--simple` | Turk algorithm | O(n²) |
| `--medium` | Chunks | O(n√n) |
| `--complex` | Radix sort (LSD, binary) | O(n log n) |
| `--adaptive` (default) | Chooses one of the above | - |

## Instructions

### Compiling

```bash
make all
```

It builds the executable `push_swap` using the `libft` and `printf` libraries included in the project.

### Usage

Numbers can be given in three ways, even mixed:

```bash
./push_swap 3 2 1                 # separated arguments
./push_swap "3 2 1"               # one string with spaces
./push_swap numbers.txt           # a file containing the numbers
```

The operations are printed to `stdout`, one per line. On invalid input (non-numeric, out of `int` range, duplicates, no numbers) it prints `Error` to `stderr`.

### Flags

- Only **one** algorithm flag is allowed: `--simple`, `--medium`, `--complex` or `--adaptive`.
- `--bench` (only once) prints statistics to `stderr`.

```bash
./push_swap --medium --bench 5 4 3 2 1
```

### Bench output

Written to `stderr` so it doesn't mix with the operations:

```
[bench] disorder: 100.00%
[bench] strategy: medium / O(n sqrt(n))
[bench] total_ops: 12
[bench] sa: 0 sb: 0 ss: 0 pa: 4 pb: 4
[bench] ra: 2 rb: 1 rr: 0 rra: 1 rrb: 0 rrr: 0
```

It shows the disorder, the flag used / the strategy that actually ran, and the count of every operation.

## Recursos

### References
- [Push Swap - Turk Algorithm explained in 6 steps](https://pure-forest.medium.com/push-swap-turk-algorithm-explained-in-6-steps-4c6650a458c0)
- [Push Swap video explanation (YouTube)](https://www.youtube.com/watch?v=wRvipSG4Mmk)

### Use of AI
AI was used for:
- **Mentoring**: understanding the algorithms (Turk, chunks, radix) and how they work.
- **Debugging**: finding specific errors in the code.
- **README.md**: writing and structuring this file.

No AI-generated code was submitted without being understood and reviewed.

# Explaining the code

## Data structures

- `t_node`: node of a **circular doubly linked list**. Fields: `value`, `index` (rank in the sorted order), `pos` (current position in its stack), `target` and `cost` (used by Turk).
- `t_stack`: `head`, `size` and `name` (`'a'` or `'b'`).
- `t_config`: chosen algorithm (`alg`), `bench` flag and `alg_count`.
- `t_stats`: disorder, strategy used and a counter per operation. It is a `static` inside `get_stats()`, so it's reachable from anywhere without global variables.

## Program flow

```
main
 ├─ parse_args        → fills stack a and the config
 ├─ error checks      → empty, duplicates → "Error"
 ├─ assign_index      → rank of every number
 ├─ alg_chooser       → computes disorder and runs the algorithm
 ├─ print_bench       → only with --bench
 └─ free stacks
```

## Parsing

For each argument, `parse_args` decides:

1. Starts with `--` → it's a flag (`parse_flag`). Repeated or unknown flags are errors.
2. It's a valid number string (`is_valid_number_str`) → converted with `num_to_node` (single number) or `string_to_node` (several numbers separated by spaces, via `ft_split`).
3. Anything else → treated as a file path (`file_to_node`). The file is read, tabs and line breaks are turned into spaces, validated and converted like a string.

`is_too_much_for_int` uses `ft_atol` to reject values outside `INT_MIN`/`INT_MAX`.

## Operations

Low level functions (`swap`, `push`, `rotate`, `r_rotate`) only move nodes and return `1` if something changed. The public ones (`sa`, `pb`, `rra`...) call them and, **only if the operation really happened**, update the counters and print its name. That way the output and the stats are always consistent.

`ss`, `rr` and `rrr` only execute if both stacks can do it.

## Index and disorder

**Index**: each node's `index` is the number of values smaller than it. It turns any set of numbers into `0..n-1`, which simplifies every algorithm (compare indexes, not values).

**Disorder** (`compute_disorder`): fraction of pairs that are out of order.

```
disorder = inverted pairs / (n * (n - 1) / 2)
```

`0.0` is already sorted, `1.0` is fully reversed.

## Algorithm chooser

`alg_chooser` computes the disorder and, if `a` is already sorted, prints nothing (`O(1)`). Otherwise:

- A forced flag runs its algorithm (`simple`, `medium`, anything else → `complex`).
- **Adaptive** decides by size and disorder:

| Condition | Algorithm |
|-----------|-----------|
| `size <= 5` or disorder `< 0.2` | Turk (simple) |
| disorder `< 0.5` | Chunks (medium) |
| otherwise | Radix (complex) |

## Little sorters (2 to 5 numbers)

- `sort_two`: `sa` if the first is bigger.
- `sort_three`: locates the max; if it's first → `ra`, if it's second → `rra`. Then `sa` if the first two are inverted.
- `sort_five`: pushes the minimum to `b` until 3 remain, `sort_three`, and pushes everything back (the minimums return in order).

## Simple: Turk algorithm

Used for `--simple`. For stacks of 5 or fewer it calls the little sorters. Otherwise:

**Phase 1** (`tk_phase_1`): `a → b`

1. Push two numbers to `b`.
2. While `a` has more than 3 elements:
   - For every node in `a`, find its **target** in `b`: the biggest index in `b` smaller than it (if none, the max of `b`). This keeps `b` sorted in descending order. `fill_tables` precomputes the targets of all indexes in O(n).
   - Compute its **cost** (`climb_cost`): rotations needed to bring the node to the top of `a` and its target to the top of `b`. Each stack goes up (`r`) or down (`rr`) depending on which side is closer to the top. If both go in the same direction, the common rotations are shared (`rr`/`rrr`), so cost = `max(a, b)`; otherwise cost = `a + b`.
   - Pick the cheapest node (`cheapest`) and move it (`turk_them`): common rotations, remaining rotations, `pb`.
3. `sort_three` on `a`.

**Phase 2** (`tk_phase_2`): `b → a`

1. Rotate the max of `b` to the top.
2. While `b` has elements: find the target in `a` (the smallest index bigger than the one on top of `b`, or the min of `a`), rotate `a` to put it on top and `pa`.
3. Rotate the min of `a` to the top.

### Flow

```mermaid
flowchart TD
    A["turk_full"] --> B{"size <= 5?"}
    B -- yes --> L["little_sorters"]
    B -- no --> P1["tk_phase_1"]
    P1 --> P2["tk_phase_2"]

    subgraph Phase1 ["Phase 1: a to b"]
        P1 --> I["pb, pb"]
        I --> C{"a size > 3?"}
        C -- yes --> POS["assign_positions_to_both"]
        POS --> CH["cheapest"]
        CH --> FT["fill_tables: target of every index"]
        FT --> PB["pick_best: target + cost per node"]
        PB --> CC["climb_cost"]
        CC --> HM["how_many_r_to_climb / climbs_stack"]
        HM --> TT["turk_them(best node)"]
        TT --> RB["rotate_both: rr / rrr"]
        RB --> RT["rotate_to_top a and b"]
        RT --> PUSH["pb"]
        PUSH --> C
        C -- no --> S3["sort_three"]
    end

    subgraph Phase2 ["Phase 2: b to a"]
        P2 --> M["rotate_to_top(b, max_node)"]
        M --> D{"b size > 0?"}
        D -- yes --> POS2["assign_positions_to_both"]
        POS2 --> TA["target_a(b head)"]
        TA --> RA["rotate_to_top(a, target)"]
        RA --> PA["pa"]
        PA --> D
        D -- no --> MIN["rotate_to_top(a, min_node)"]
    end
```

## Medium: chunks

Used for `--medium` (O(n√n)). Chunk size = `⌈√n⌉`.

1. **Push to `b`**: with a growing `limit` (starts at one chunk), if the top of `a` has `index < limit` it goes to `b` (`pb`). If it also belongs to the lower half of the chunk, `rb` sends it to the bottom of `b`, so `b` ends up roughly grouped. Otherwise `ra`. When `b` reaches `limit` elements, `limit` grows by one chunk.
2. **Back to `a`**: while `b` has elements, rotate its max to the top and `pa`. `a` receives the numbers from biggest to smallest, so it ends sorted.

### Flow

```mermaid
flowchart TD
    A["o_nsqrtn_sort"] --> B{"size <= 5?"}
    B -- yes --> L["little_sorters"]
    B -- no --> G["get_chunk_size: ceil of sqrt n"]
    G --> PC["push_chunks_to_b"]
    PC --> W{"a size > 0?"}
    W -- yes --> Q{"top index < limit?"}
    Q -- no --> RA["ra"]
    RA --> W
    Q -- yes --> PB["pb"]
    PB --> LOW{"index in lower half of chunk?"}
    LOW -- yes --> RB["rb"]
    LOW -- no --> FULL
    RB --> FULL{"b size == limit?"}
    FULL -- yes --> UP["limit += chunk"]
    FULL -- no --> W
    UP --> W
    W -- no --> BACK{"b size > 0?"}
    BACK -- yes --> POS["assign_positions_to_nodes(b)"]
    POS --> MX["rotate_to_top(b, max_node)"]
    MX --> PA["pa"]
    PA --> BACK
    BACK -- no --> END["a sorted"]
```

## Complex: radix

Used for `--complex` (O(n log n)). It's a binary **LSD radix sort** applied to the **indexes** (that's why they exist: no negatives, and consecutive values).

- `max_bits`: number of bits needed to represent `size - 1`.
- For each bit, from the least significant (`radix_pass`): if the bit of the top index is `1` → `ra` (stays in `a`), if `0` → `pb`. Then everything in `b` returns to `a` (`push_all_back`).

After the last bit, `a` is sorted. For stacks smaller than 5 it does nothing.

### Flow

```mermaid
flowchart TD
    A["radix_all"] --> G{"sorted or size < 5?"}
    G -- yes --> END["return"]
    G -- no --> MB["max_bits"]
    MB --> L{"bit < max?"}
    L -- yes --> RP["radix_pass(bit)"]
    RP --> E{"elements left to check?"}
    E -- yes --> BV{"bit of top index == 1?"}
    BV -- yes --> RA["ra"]
    BV -- no --> PB["pb"]
    RA --> E
    PB --> E
    E -- no --> PAB["push_all_back: pa until b is empty"]
    PAB --> INC["bit++"]
    INC --> L
    L -- no --> DONE["a sorted"]
```
