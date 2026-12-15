*This activity has been created as part of the 42 curriculum by kythu, bmin-nai.*

# push_swap

## Description

`push_swap` sorts a list of distinct integers using only two stacks (`a` and `b`) and a fixed set of 11 operations
(`sa sb ss pa pb ra rb rr rra rrb rrr`). The program prints the sequence of operations that sorts stack `a`
(smallest number on top, stack `b` empty at the end) and tries to keep that sequence as short as possible.

The goal of the activity is to experience algorithmic complexity concretely. The program therefore embeds
**four strategies**, selectable with a flag, plus an **adaptive** mode that measures how disordered the input is
and chooses a method accordingly:

| Flag | Strategy | Complexity (in number of push_swap operations) |
|---|---|---|
| `--simple` | Selection sort adaptation | O(n²) |
| `--medium` | Chunk (sliding window) sort | O(n√n) |
| `--complex` | LSD radix sort on ranks | O(n log n) |
| `--adaptive` (default) | Chooses a method from the measured disorder | O(n²) / O(n√n) / O(n log n) by regime |

An optional `--bench` flag prints a report on `stderr` (disorder, strategy and complexity class, total operations
and the count of each operation) without touching the operations written on `stdout`.

## Instructions

### Compilation

```sh
make        # builds ./push_swap  (cc -Wall -Wextra -Werror, no relink)
make clean  # removes object files
make fclean # removes object files and the binary
make re     # fclean + all
```

### Usage

```sh
./push_swap [flags] <integers...>
```

* Numbers can be separate arguments or quoted strings, and both can be mixed:
  `./push_swap 3 2 1`, `./push_swap "3 2 1"`, `./push_swap "3 2" 1`.
* The first number is the top of stack `a`.
* Flags can appear anywhere on the command line: `--simple`, `--medium`, `--complex`, `--adaptive`, `--bench`.
  If several strategy flags are given, the **last one wins**. `--bench` combines with any strategy.
* With no numbers the program prints nothing. On any error (non-integer, value outside the `int` range,
  duplicate, unknown `--flag`, empty argument) it prints `Error` followed by a newline on `stderr`.

```sh
$ ./push_swap 2 1 3 6 5 8 | wc -l
$ ./push_swap --complex 5 4 3 2 1
$ ARG="4 67 3 87 23"; ./push_swap --bench $ARG 2> bench.txt | ./checker_linux $ARG
$ cat bench.txt
[bench] disorder: 40.00%
[bench] strategy: Adaptive / O(n√n)
[bench] total_ops: 9
[bench] sa: 0 sb: 0 ss: 0 pa: 2 pb: 2
[bench] ra: 4 rb: 0 rr: 0 rra: 1 rrb: 0 rrr: 0
```

(With `zsh`, an unquoted `$ARG` is not split into words; `push_swap` handles that case because it splits
every argument on whitespace. Use `${=ARG}` if you want the shell to split it for the checker.)

## Algorithms

All strategies work on ranks: before sorting, every value is replaced by its rank (0 for the smallest, n-1 for
the largest). Ranks make negative numbers and large values trivial and let us use arithmetic on indices.

### Disorder metric

Disorder is computed once, **before any move**:

```
disorder = (number of pairs i < j with a[i] > a[j]) / (n·(n-1)/2)
```

It is 0 for a sorted list and 1 for a reversed one (a normalised inversion count). A random list has a disorder of about 0.5.
Computing it costs O(n²) CPU time but zero push_swap operations, which is the cost model of the activity.

### Simple strategy: selection sort, O(n²)

Repeat until one element is left in `a`: find the smallest element, bring it to the top with `ra` or `rra`
(whichever direction is shorter) and push it to `b` with `pb`. Then push everything back with `pa`;
because the smallest element was pushed first, `a` ends up sorted.
Each extraction costs at most ⌊size/2⌋ rotations plus one push, so the total is at most about n²/4 + 2n operations: **O(n²)**.
It is very cheap on nearly sorted lists, because the next minimum is almost always already on top.

### Medium strategy: chunk (sliding window) sort, O(n√n)

*Push phase.* The window size is `w = 1.5·⌈√n⌉`. We push to `b` every element of `a` whose rank is below a limit; the other
elements are skipped with `ra`. Each time `w` more elements have been pushed, the limit grows by `w`. A pushed element belonging to the lower half of
its window is sent to the bottom of `b` with `rb`, so `b` ends up roughly ordered by window.
*Pull phase.* Repeatedly find the largest rank in `b`, rotate `b` the shorter way (`rb` or `rrb`) and `pa` it.

*Why O(n√n):* there are about n/w ≈ √n windows. Finding the elements of one window needs at most one full turn of `a`
(≤ n `ra`), so the push phase costs O(n·√n). In the pull phase, `b` is organised by window, so the maximum is always within
O(w) = O(√n) positions of the top or bottom of `b`; n pulls of O(√n) rotations is again O(n√n). Extra space is O(1).

### Complex strategy: LSD radix sort, O(n log n)

A binary least-significant-digit radix sort on the ranks. For each bit from 0 to ⌈log₂ n⌉-1: look at the top of `a`; if the bit is 1
do `ra`, otherwise `pb`; after n elements, push everything back with `pa`. Every pass is stable, so after the last bit `a` is sorted.
A pass costs at most 2n operations and there are ⌈log₂ n⌉ passes: **O(n log n)** (at most 2·n·⌈log₂ n⌉).
The result does not depend on the input structure: it needs 1084 moves for 100 numbers and 6784 for 500, whatever their order.
The loop stops early if `a` becomes sorted.

### Adaptive strategy

1. Measure the disorder before any move.
2. If the stack has **5 numbers or fewer**, use a dedicated routine (`sort_small`): `sa` for 2 numbers, a 6-case table for 3,
   and for 4 or 5 push the smallest one or two to `b`, sort the remaining three, push back. At most 10 moves; constant cost.
3. Otherwise:

| Disorder | Method | Class | Reason |
|---|---|---|---|
| < 0.2 | selection sort | O(n²) | nearly sorted: the minimum is almost always on top, about 2n moves (220 moves for 100 numbers with 2 swapped pairs, against 1084 for radix) |
| 0.2 ≤ d < 0.5 | chunk sort | O(n√n) | partially ordered input; the window sort is faster than radix here (see benchmarks) |
| ≥ 0.5 | radix sort | O(n log n) | strongly disordered input: radix gives a guaranteed bound that does not depend on the shape of the input |

The thresholds 0.2 and 0.5 are the ones fixed by the subject. Already sorted input always produces no output.

### Complexity summary

Time is counted in push_swap operations; space is the memory used by the program.

| Strategy | Operations (upper bound) | Extra space |
|---|---|---|
| Simple | ≈ n²/4 + 2n = O(n²) | O(1) besides the 2 stacks |
| Medium | O(n√n) | O(1) |
| Complex | ≤ 2·n·⌈log₂ n⌉ = O(n log n) | O(1) |
| Adaptive | the bound of the selected regime; ≤ 10 for n ≤ 5 | O(1) |

The stacks are doubly linked lists of n nodes (value, rank, two pointers): O(n) memory for every strategy.

## Benchmarks

Average over 20 random lists (all outputs verified sorted):

| | 100 numbers | 500 numbers |
|---|---|---|
| `--simple` | 1475 | 32016 |
| `--medium` | 685 | 6225 |
| `--complex` | 1084 | 6784 |
| default (adaptive) | 864 (688 below 0.5 disorder, 1084 above) | 6527 |

Small inputs: at most 2 moves for 3 numbers, 6 for 4, 10 for 5.

## Project structure

| File | Content |
|---|---|
| `main.c`, `flags.c` | entry point, flag parsing (flags may appear anywhere) |
| `parse.c`, `parse_utils.c` | argument splitting, integer validation, duplicate check, `Error` handling |
| `stack_utils.c`, `rank.c` | stack creation/freeing, `is_sorted`, rank assignment |
| `swap.c`, `push.c`, `rotate.c`, `reverse_rotate.c` | the 11 operations |
| `log_op.c` | prints each operation on `stdout` and counts it |
| `disorder.c` | disorder metric |
| `simple.c`, `medium.c`, `sort_radix.c`, `sort_small.c` | the sorting strategies |
| `adaptive.c`, `run.c` | adaptive choice and strategy dispatch |
| `bench.c`, `bench_utils.c` | `--bench` report on `stderr` |

## Contributions

Both of us read, tested and can explain every file; this table shows who wrote the first version of each part.

| | Parts |
|---|---|
| **bmin-nai** | argument parsing and validation (`parse.c`, `parse_utils.c`), stack utilities and ranking (`stack_utils.c`, `rank.c`), selection sort (`simple.c`), chunk sort (`medium.c`), `push.c`, `swap.c`, first version of `main.c` |
| **kythu** | project structure and header, `rotate.c`, `reverse_rotate.c`, radix sort (`sort_radix.c`), disorder metric (`disorder.c`), adaptive strategy and dispatch (`adaptive.c`, `run.c`), small-input sorter (`sort_small.c`), operation log and benchmark mode (`log_op.c`, `bench*.c`), Makefile, Norm and final integration |

## Resources

* Donald E. Knuth, *The Art of Computer Programming*, vol. 3: Sorting and Searching (radix sort, selection sort).
* Cormen, Leiserson, Rivest, Stein, *Introduction to Algorithms*: chapter on sorting in linear time (radix sort).
* Wikipedia: *Selection sort*, *Radix sort*, *Big O notation*, *Inversion (discrete mathematics)*, *Kendall tau distance* (disorder metric).
* The 42 `push_swap` subject (version 1.2) and its evaluation sheet; the 42 Norm.

### Use of AI

An AI assistant (Claude, by Anthropic) was used as a reviewer and pair-programmer. Everything it produced was read, compiled,
tested and discussed by both of us before being kept.

* **Code review and debugging:** reviewing the stack operations and parsing; finding that the first chunk sort failed when `n` was not a
  multiple of the chunk size, and that sorted inputs still produced moves.
* **Code written with AI assistance:** `sort_small.c` (small-input sorter), whitespace splitting of arguments in `parse.c`, and
  position-independent flag parsing in `flags.c`.
* **Testing:** Python scripts that simulate the operations and check every permutation of 2 to 7 numbers in every mode, count operations on
  random lists, and AddressSanitizer / `norminette` runs.
* **Documentation:** help drafting this README and the complexity arguments.

The algorithm choices, the thresholds and the final code were decided and verified by us.
