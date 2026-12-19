# DSA in C

My DSA practice implementations in C, written while learning data
structures and algorithms in my BTech (AI & ML) coursework.

Each file is a small, self-contained program with built-in demo data —
no input needed. Just compile and run to see the operations in action.
The code is commented to explain *why* each step works, not just what it does.

## Topics covered

| File | What it covers |
|---|---|
| [`arrays.c`](arrays.c) | Array traversal, insert/delete by index, linear search, binary search |
| [`linked_list.c`](linked_list.c) | Singly linked list: insert at head/tail/position, delete by value, search, traverse, free memory |
| [`stack.c`](stack.c) | Stack (array-based): push/pop/peek, plus a balanced-parentheses checker |
| [`queue.c`](queue.c) | Circular queue: enqueue/dequeue with wrap-around indices |
| [`bst.c`](bst.c) | Binary search tree: insert, search, in-order & pre-order traversal, height, free memory |
| [`sorting.c`](sorting.c) | Bubble, insertion, merge and quick sort, with comparison counts on the same input |

## How to compile and run

You need a C compiler such as `gcc` (or `clang` — the commands are the same).

```bash
gcc -std=c11 -Wall -Wextra arrays.c -o arrays
./arrays
```

Replace `arrays` with any of the other files:

```bash
gcc -std=c11 -Wall -Wextra linked_list.c -o linked_list && ./linked_list
gcc -std=c11 -Wall -Wextra stack.c       -o stack       && ./stack
gcc -std=c11 -Wall -Wextra queue.c       -o queue       && ./queue
gcc -std=c11 -Wall -Wextra bst.c         -o bst         && ./bst
gcc -std=c11 -Wall -Wextra sorting.c     -o sorting     && ./sorting
```

`-Wall -Wextra` turns on extra compiler warnings — useful for catching
mistakes early. All programs here compile warning-free with those flags.

On Windows, the binary will be named e.g. `arrays.exe`; run it as
`.\arrays.exe` in PowerShell.

## Time complexity cheat sheet

`n` = number of elements. "Average" assumes typical/random data.

### Searching and data-structure operations

| Operation | Best | Average | Worst | Notes |
|---|---|---|---|---|
| Array access by index | O(1) | O(1) | O(1) | Direct address calculation |
| Array insert/delete (middle) | O(1) | O(n) | O(n) | Elements after the index must shift |
| Linear search | O(1) | O(n) | O(n) | Works on unsorted data |
| Binary search | O(1) | O(log n) | O(log n) | Array must be sorted |
| Linked list insert at head | O(1) | O(1) | O(1) | No shifting needed |
| Linked list insert at tail / position | O(1) | O(n) | O(n) | Must walk from the head first |
| Linked list delete / search by value | O(1) | O(n) | O(n) | Walk until the value is found |
| Stack push / pop / peek | O(1) | O(1) | O(1) | Only the top is touched |
| Queue enqueue / dequeue (circular) | O(1) | O(1) | O(1) | Indices wrap with modulo |
| BST search / insert | O(log n) | O(log n) | O(n) | Worst case when insertions arrive sorted, making a chain |
| BST in-order traversal | O(n) | O(n) | O(n) | Visits every node; output is sorted |

### Sorting

| Algorithm | Best | Average | Worst | Extra space | Stable? |
|---|---|---|---|---|---|
| Bubble sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Insertion sort | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Merge sort | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |
| Quick sort | O(n log n) | O(n log n) | O(n²) | O(log n) stack | No |

Notes:

- Bubble sort's O(n) best case comes from the early exit when a pass
  makes no swaps (input already sorted).
- Insertion sort is fast on nearly-sorted data, which is why it's
  still used for small inputs inside larger sorting routines.
- Quick sort's worst case here is already-sorted input, because this
  implementation picks the last element as the pivot.
- "Stable" means equal elements keep their original relative order.

## What I'm learning from this

- When an array beats a linked list (random access) and when it
  doesn't (frequent inserts/deletes).
- How divide and conquer (merge/quick sort, binary search) turns
  O(n²) or O(n) work into O(n log n) or O(log n).
- Manual memory management in C: every `malloc` needs a matching
  `free` (see `linked_list.c` and `bst.c`).
