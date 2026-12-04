# TO DO
* Review the AI-generated explanations carefully and do not assume they are correct.
* Include at least one documented example where:
    * The AI explanation was incorrect, incomplete, or misleading.
    * You explain why it was wrong and how you corrected it.

Addresses are illustrative, and I(Claude) assume 64-bit Linux, 4-byte int, 8-byte pointers and a downward-growing stack.

## Memory map: stack_example
There is no heap use in this program. I assume -O0 on x86-64, where walk_stack frames are 0x30 bytes apart.

Frame layouts
A walk_stack frame holds, from the top, the return address, the saved frame pointer, marker (an int), and the arguments depth and max_depth.

A dump_frame frame holds, from the top, the return address, the saved frame pointer, p_local (an int *), local_int (an int), local_buf[16], and the arguments label and depth.

Step 1: main starts
main has no locals. The string literals live in static read-only storage for the whole run.

Step 2: walk_stack(0, 3) is called
One walk_stack frame (#0) sits below main's with depth = 0, max_depth = 3 and marker = 0 at about 0x7ffc0fdc.

Step 3: dump_frame("enter", 0)
A temporary frame is pushed below walk_stack #0. It holds depth = 0, local_int = 100 at about 0x7ffc0fa8, and p_local holding 0x7ffc0fa8, so it points back at local_int in the same frame. local_buf sits at about 0x7ffc0f88 and starts with "A" followed by a null byte. The other 14 bytes are indeterminate and never read.

- p_local and &local_int are the same address, so *p_local and local_int name the same object. That is an alias.
- When dump_frame returns, all of this dies.

walk_stack then prints &marker=0x7ffc0fdc marker=0.

Step 4: recursion goes down
Each level pushes another walk_stack frame, runs dump_frame("enter", d), prints its marker and recurses.

| Call    | marker | &marker      | dump local_int | dump &local_int | dump local_buf[0] |
|---------|--------|--------------|----------------|-----------------|-------------------|
| depth 0 | 0      | 0x7ffc0fdc   | 100            | 0x7ffc0fa8      | A                 |
| depth 1 | 10     | 0x7ffc0fac   | 101            | 0x7ffc0f78      | B                 |
| depth 2 | 20     | 0x7ffc0f7c   | 102            | 0x7ffc0f48      | C                 |
| depth 3 | 30     | 0x7ffc0f4c   | 103            | 0x7ffc0f18      | D                 |

Every address is 0x30 lower than the previous depth, because each call pushes one constant-size walk_stack frame.

Step 5: deepest point (depth == 3)
Four walk_stack frames are live at once, stacked from main downward: #0 with marker = 0, #1 with 10, #2 with 20 and #3 with 30. Below #3, a temporary dump_frame appears and disappears. Each marker is a separate object with its own address and lifetime. It is the same name but a different variable per call.

Step 6: base case and unwind
depth < max_depth is false at depth 3, so recursion stops. Then:
- dump_frame("exit", 3) is pushed and popped. It uses the same addresses as the enter call, because it sits below the same frame.
- walk_stack prints &marker=0x7ffc0f4c marker=30. The address and value match the enter print, which shows the frame stayed alive across the recursive call.
- walk_stack #3 returns and its frame dies.

The same three actions repeat for depths 2, 1 and 0. After walk_stack #0 returns, main returns 0.

### Lifetime summary
| Object | Storage | Born | Dies |
|---|---|---|---|
| String literals | Static (`.rodata`) | Program start | Program end |
| `marker` (depth d) | Stack | Entry to `walk_stack()` #d | Return from `walk_stack()` #d |
| `depth`, `max_depth` (depth d) | Stack | Same | Same |
| `local_int`, `local_buf`, `p_local` | Stack | Each of 8 `dump_frame()` calls | That call's return |

walk_stack frames are born in the order 0, 1, 2, 3 and die in the order 3, 2, 1, 0. That last-in, first-out order is the stack discipline.

### Pointer and alias log
| Pointer | Value | Points to | Valid? |
|---|---|---|---|
| `p_local` (any call) | `&local_int` of that call | `local_int` in the same frame | Yes, until that `dump_frame()` returns |
| `&marker` (printed) | `0x7ffc0fdc`, `0x7ffc0fac`, `0x7ffc0f7c`, `0x7ffc0f4c` | Each depth's `marker` | Yes, only while the corresponding `walk_stack()` call is active |
| `(void *)local_buf` | `0x7ffc0f88`, `0x7ffc0f58`, `0x7ffc0f28`, `0x7ffc0ef8` | Array decays to a pointer to element 0 | Yes, until that `dump_frame()` returns |

No pointer outlives its frame, so nothing dangles.

## Memory map: heap_example
Struct layout
Person is 16 bytes. The 8-byte name pointer sits at offset 0, the 4-byte age at offset 8, and 4 bytes of tail padding fill offsets 12 to 15 so the struct size is a multiple of the pointer alignment.

Step 1: main starts
main's frame has two uninitialized slots, alice and bob. The heap is empty.

Step 2: initializers run
alice = NULL, bob = NULL. The banner printf changes no memory.

Step 3: person_new("Alice", 30) is called
A frame is pushed below main's with the return address, p, len = 0, i = 0, name and age = 30. The name argument points into the read-only string literal "Alice". That literal lives in static storage, not on the stack or heap.

Step 4: p = malloc(sizeof(Person))
Block A1 (16 B) is allocated at about 0x6b0, and p holds its address. Its name and age fields are indeterminate.

Step 5: length loop
len counts up to 5. The literal is only read.

Step 6: p->name = malloc(len + 1)
Block A2 (6 B) is allocated at about 0x6d0. A1's name field now points to A2, which is six uninitialized bytes.

Step 7: copy loop, terminator, age
A2 now holds 'A' 'l' 'i' 'c' 'e' '\0', and A1 holds name = 0x6d0, age = 30.

Step 8: return p, then alice is assigned
The person_new frame is popped and all its locals die. A1 and A2 survive. In main, alice points at A1, and A1's name field points at A2 ("Alice"). bob is still NULL.

Step 9: person_new("Bob", 41)
The same sequence as steps 3 to 8 produces B1 (16 B at about 0x6f0) and B2 (4 B at about 0x710, "Bob\0"). Now alice leads to A1 and then A2, and bob leads to B1 and then B2. Four heap blocks are live, forming two two-block chains. Real addresses will differ, and glibc rounds each request up to a 16-byte-aligned chunk.

Step 10: NULL check
Both pointers are non-NULL, so the early-exit path is skipped.

Step 11: two printf calls
Valid reads only. Nothing changes in memory.

Step 12: free(bob->name)
B2's lifetime ends. B1's name field is unchanged, so it now dangles, but B1 is still live.

Step 13: free(bob)
B1's lifetime ends. Bob's whole record is gone with no leak, because B2 was freed first. Freeing bob first would have lost the only route to B2. bob in main now dangles.

Step 14: person_free_partial(alice)
A frame is pushed with p = 0x6b0, and free(p) releases A1 only. This is the deliberate leak. alice and bob in main both dangle, and A2 ("Alice") is still allocated with no pointer to it anywhere. Its only pointer lived in A1's name field, and A1's memory has been returned to the allocator.

Step 15: return 0
main's frame is popped. A2 stays allocated until the process exits.

### Lifetime summary
| Object | Storage | Born | Dies |
|---|---|---|---|
| `alice`, `bob` | Stack (`main`) | Step 1 | Step 15 |
| Locals of `person_new()` (each call) | Stack | Steps 3, 9 | On return |
| `"Alice"`, `"Bob"` literals | Static (`.rodata`) | Program start | Program end |
| A1 `Person` (16 B) | Heap | Step 4 | Step 14 |
| A2 `"Alice"` (6 B) | Heap | Step 6 | **Never freed (leaked)** |
| B1 `Person` (16 B) | Heap | Step 9 | Step 13 |
| B2 `"Bob"` (4 B) | Heap | Step 9 | Step 12 |

### Pointer log
| After step | `alice` | `bob` | A1.name | B1.name | Reachable heap |
|---|---|---|---|---|---|
| 8 | `0x6b0` | `NULL` | `0x6d0` | n/a | A1, A2 |
| 9 | `0x6b0` | `0x6f0` | `0x6d0` | `0x710` | A1, A2, B1, B2 |
| 12 | `0x6b0` | `0x6f0` | `0x6d0` | `0x710` (dangling) | A1, A2, B1 |
| 13 | `0x6b0` | `0x6f0` (dangling) | `0x6d0` | n/a | A1, A2 |
| 14 | `0x6b0` (dangling) | `0x6f0` (dangling) | n/a | n/a | **None; A2 orphaned** |

## Memory map: aliasing_example
Step 1: main starts
The stack holds one frame for main with three uninitialized slots: n at the highest address, then b, then a at the lowest. The heap is empty.

Step 2: initializers run
a = NULL, b = NULL, n = 5.

Step 3: banner printf
No memory change.

Step 4: make_numbers(5) is called
A second frame is pushed below main's. From the top it holds the return address back to main, then arr = NULL, i = 0 and n = 5. The n <= 0 check fails, so execution continues.

Step 5: arr = malloc(5 * 4)
A 20-byte heap block, H1, is allocated at about 0x5a0, and arr in make_numbers' frame now holds that address. H1 is five consecutive 4-byte cells, indexed 0 to 4, with indeterminate contents.

Step 6: fill loop
The loop writes i * 11 into each cell, so H1 holds 0, 11, 22, 33, 44. i ends at 5.

Step 7: return arr, then a is assigned
The make_numbers frame is popped, so arr, i, n and the return address are dead. H1 is unaffected, because heap lifetime is independent of any frame. In main, a now holds 0x5a0 and points at H1, while b is still NULL and n is 5.

Step 8: b = a
a and b both hold 0x5a0, so two stack variables point at the same block. They are aliases.

Step 9: second printf
It prints a=0x5a0 b=0x5a0 a[2]=22 b[2]=22. Both reads are valid.

Step 10: free(a)
H1's lifetime ends. Neither pointer changes: a and b both still hold 0x5a0, but the block behind that address now belongs to the allocator, so both dangle.

Step 11: printf("after free(a): b=%p")
Printing the pointer value doesn't dereference it, so it is fine in practice. Strictly, the C standard calls the value of a pointer to freed memory indeterminate.

Step 12: b[2] read
Bug 1: use-after-free read. It reads 4 bytes at offset 8 of a freed block.

Step 13: b[3] = 1234
Bug 2: use-after-free write. It writes 4 bytes at offset 12, which can corrupt allocator metadata or whatever reuses the block.

Step 14: b[3] read in the last printf
Bug 3: use-after-free read at offset 12 again.

Step 15: return 0
main's frame is popped and n, a and b end their lifetimes. H1 was freed, so nothing leaks, but the program is still undefined because of steps 12 to 14.

## Lifetime summary
| Object | Storage | Born | Dies |
|---|---|---|---|
| `a`, `b`, `n` (`main`) | Stack | Step 1 | Step 15 |
| `n`, `i`, `arr` (`make_numbers()`) | Stack | Step 4 | Step 7 |
| H1 (20 B) | Heap | Step 5 | Step 10 (`free()`) |

### Pointer log
| After step | `a` | `b` | `arr` | H1 state | Valid to dereference? |
|---|---|---|---|---|---|
| 4 | `NULL` | `NULL` | `NULL` | None | N/A |
| 5 | `NULL` | `NULL` | `0x5a0` | Allocated, uninitialised | `arr` yes |
| 7 | `0x5a0` | `NULL` | Dead | Live | `a` yes |
| 8 | `0x5a0` | `0x5a0` | Dead | Live, aliased | Both yes |
| 10 | `0x5a0` | `0x5a0` | Dead | **Freed** | **Neither** |

## Memory map: crash_example
Step 1: main starts
main's frame has two uninitialized slots, n and nums. The heap is empty.

Step 2: initializers run
nums = NULL, n = 0.

Step 3: both printf calls
No memory change.

Step 4: allocate_numbers(0) is called
A second frame is pushed below main's, holding the return address, arr = NULL, i = 0 and n = 0.

Step 5: if (n <= 0) return NULL;
The condition is true, so the function returns immediately. malloc is never called, and the heap stays empty for the whole program.

Step 6: return, then nums is assigned
The allocate_numbers frame is popped and its variables die. In main, n is 0 and nums is NULL, an arrow that points at nothing. There is no object to alias or free.

Step 7: nums[0] = 42
Bug: NULL pointer dereference. This is a 4-byte write to address 0x0. That page is unmapped, so the MMU faults, the kernel sends SIGSEGV and the process dies, usually reported as "Segmentation fault".

Steps 8 to 10: never executed
The later printf, free(nums) and return 0 are not reached. No cleanup runs.

### Lifetime summary
| Object | Storage | Born | Dies |
|---|---|---|---|
| `n`, `nums` (`main`) | Stack | Step 1 | Step 7 (process killed) |
| `n`, `i`, `arr` (`allocate_numbers()`) | Stack | Step 4 | Step 6 |
| Heap block | None | Never allocated | N/A |

### Pointer log
| After step | `nums` | `arr` | Heap state | Valid to dereference? |
|---|---|---|---|---|
| 2 | `NULL` | n/a | Empty | No |
| 4 | `NULL` | `NULL` | Empty | N/A |
| 6 | `NULL` | Dead | Empty | **No** |
| 7 | `NULL` | Dead | Empty | **Fault here** |
