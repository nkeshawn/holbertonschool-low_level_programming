Below are the general errors reported by Valgrind:
| Program | Errors | Classification | Leak status |
|---|---:|---|---|
| `stack_example` | 0 | No misuse detected | None |
| `heap_example` | 0 | No invalid memory accesses | 6 B definitely lost in 1 block (orphaned inner allocation) |
| `aliasing_example` | 3 | Use-after-free (2 reads, 1 write) through a dangling alias | None |
| `crash_example` | 1 | NULL pointer dereference (write) | None (1,024 B still reachable, not necessarily a bug) |

## stack_example.c
HEAP SUMMARY

**1. In use at exit: 0 bytes in 0 blocks**

- `0 bytes` → No heap memory remained allocated when the program finished.
- `0 blocks` → No outstanding heap allocations remained.

**2. Total heap usage: 1 allocs, 1 frees, 1,024 bytes allocated**

- `1 allocs` → One heap allocation occurred during execution.
- `1 frees` → That allocation was subsequently released.
- `1,024 bytes allocated` → The C standard library most likely allocated a 1,024-byte output buffer internally when the first `printf()` executed. This buffer temporarily manages terminal output.

ERROR SUMMARY: 0 errors from 0 contexts

## heap_example.c
HEAP SUMMARY

**1. In use at exit: 0 bytes in 0 blocks**


In all four runs, the 1,024-byte block in the heap totals is not part of your code. It is almost certainly the stdio output buffer allocated by the first printf, which is why even stack_example shows "1 allocs".

1. aliasing_example: use-after-free

Totals: 2 allocs, 2 frees, 1,044 bytes (1,024 stdio + 20 for your array). ERROR SUMMARY: 3 errors from 3 contexts. There is no leak, because every block was freed.

The object involved is a single 20-byte int[5] block, which I'll call H1:
- Allocated at make_numbers (line 12), called from main (line 30).
- Freed at free(a) (line 38).
- Two stack pointers, a and b, both held its address (0x4a8c480), so they were aliases.

| # | Valgrind warning | Source line | Error type | Evidence in the message |
|---|---|---|---|---|
| 1 | Invalid read of size 4 | 42, `b[2]` | Use-after-free (read) | "Address 0x4a8c488 is 8 bytes inside a block of size 20 free'd". Offset 8 means index 2. |
| 2 | Invalid write of size 4 | 44, `b[3] = 1234` | Use-after-free (write) | "0x4a8c48c is 12 bytes inside a block of size 20 free'd". Offset 12 means index 3. |
| 3 | Invalid read of size 4 | 45, `b[3]` in `printf` | Use-after-free (read) | The same address as #2, but a different instruction, so Valgrind counts it as a separate context. |

Lifetime violation:
- H1's lifetime began at the malloc inside make_numbers.
- It ended at free(a). Freeing through one alias ends the object for all aliases, but b still held the old address and had no way to know.
- All three accesses happened after the end of the lifetime, through b.

Valgrind's three stack traces map to these three events: the first trace is the access (the misuse), the second is the free (the end of lifetime), and the third is the malloc (the start of lifetime). That "free'd at / alloc'd at" structure is the signature of a use-after-free.

Things Valgrind did not flag:
- Line 41 prints b after the free. This only uses the pointer's value and doesn't dereference it, so Valgrind stays quiet. The C standard still calls the value indeterminate.
- The program printed reading b[2]=22 and wrote b[3]=1234. The stale data was still readable, so the program looked correct. That is why use-after-free bugs survive testing without a tool.

Root cause: free(a) was called while b was still in use and nothing invalidated b. Ownership of the block was never defined.

Suggested fix: do the accesses before free, or drop the post-free accesses entirely. If a pointer may be reused later, set every alias to NULL, not just a.

2. crash_example: NULL pointer dereference

Totals: 1 alloc, 0 frees, 1,024 bytes. ERROR SUMMARY: 1 errors from 1 contexts.

The "1 allocs" confirms that allocate_numbers(0) returned before reaching malloc. The only allocation is the stdio buffer.

| # | Valgrind warning | Source line | Error type | Evidence |
|---|---|---|---|---|
| 1 | Invalid write of size 4 | 32, `nums[0] = 42` | NULL pointer dereference (write) | "Address 0x0 is not stack'd, malloc'd or (recently) free'd" |
| 2 | Process terminating with default action of signal 11 (SIGSEGV) | Same line | Consequence of #1, not a separate bug | "Access not within mapped region at address 0x0" |
| 3 | HEAP SUMMARY: 1,024 bytes still reachable | N/A | Not a leak | The stdio buffer was still held when the process was killed. Valgrind lists it under "still reachable", with "definitely lost: 0". |

Memory object involved: none. That is the point of this bug. Valgrind's message has no "inside a block of size N" clause, which it would have for a heap object, and no "free'd" clause, which it would have for freed memory. The address is neither a live block, a freed block, nor a stack location. The only real object is the pointer variable nums on main's stack, which holds NULL.

Lifetime violation: the access happened before any object's lifetime began. nums never pointed to storage, because the allocation was skipped. This is a different failure from use-after-free, where the lifetime began and then ended.

Root cause: main did not check the NULL result of allocate_numbers(0). The function returned NULL because n <= 0, which is a documented behavior of the function, not a bug in it.

About the stack-overflow hint in the output: the message about increasing --main-stacksize is standard text Valgrind prints on every SIGSEGV. It does not apply here, because the faulting address is 0x0, nowhere near the stack.

Suggested fix: check if (!nums) before using the pointer, and report or handle the error.

3. heap_example: memory leak

Totals: 5 allocs, 4 frees, 1,066 bytes. ERROR SUMMARY: 0 errors.

The arithmetic matches the program exactly: 1,024 (stdio) + 16 (Alice's struct) + 6 ("Alice") + 16 (Bob's struct) + 4 ("Bob") = 1,066 bytes. Four frees plus five allocs leaves one block outstanding.

| Valgrind line | Meaning | Error type |
|---|---|---|
| `definitely lost: 6 bytes in 1 blocks` | One allocated block has no reachable pointer to it at program exit | Memory leak (orphaned allocation) |
| `indirectly lost: 0` | No leaked block was reachable only through another leaked block | N/A |
| `possibly lost: 0` | No allocations were classified as possibly lost | N/A |
| `still reachable: 0` | No allocated memory remained reachable at program exit | N/A |
| `ERROR SUMMARY: 0 errors` | No invalid memory-access errors were detected during execution | N/A |
Memory object involved: the 6-byte block must be Alice's name string ("Alice\0"). No other block is 6 bytes (Bob's is 4, the structs are 16). You ran without --leak-check=full, so Valgrind did not print the allocation stack, but the size identifies it.

Lifetime violation:
1. Alice's Person struct (A1) owns a separately allocated name buffer (A2), reached only through A1->name.
2. person_free_partial(alice) freed A1 but not A2. The owner died while the owned object stayed alive.
3. The only pointer to A2 lived inside A1's freed memory, so A2 became unreachable. No code can ever free it.

Why it's "definitely lost", not "indirectly lost": indirect loss means a block is reachable only through another leaked block. Here A1 was freed, not leaked, so A2 has no leaked parent and counts as definitely lost.

What was done correctly: Bob was freed in the right order (free(bob->name), then free(bob)), so his two blocks do not appear in the leak summary. This is the correct pattern to compare against.

Latent issue (not reported): person_free_partial is also called on the early-exit path, so a person freed there would leak its name in the same way. Valgrind only reports what executed.

To get the allocation trace for the lost block, rerun with valgrind --leak-check=full ./heap_example.

Suggested fix: free the inner allocation before the owner:

c
free(p->name);
free(p);

4. stack_example: no memory misuse

Totals: 1 alloc, 1 free, 1,024 bytes (the stdio buffer, freed at exit). All heap blocks were freed -- no leaks are possible. ERROR SUMMARY: 0 errors.

There are no warnings to map. What matters is why the program is correct, and your output shows the evidence:
| Observation | What it demonstrates |
|---|---|
| `p_local` equals `&local_int` at every depth | A valid alias: a pointer to a live local variable in the same frame |
| Enter and exit lines for each depth show identical addresses and values | Each `walk_stack()` frame, including `marker`, stayed alive across the recursive call |
| `marker` addresses (`0x…224`, `1f4`, `1c4`, `194`) differ by `0x30` each time | Stack frames are separated by a consistent 48-byte stride in this build |
| `local_int` addresses (`0x…1d4`, `1a4`, `174`, `144`) also differ by `0x30` | The `dump_frame()` calls show the same address stride in this build |
| `local_buf` is always `0xc` (12 bytes) above `local_int` | In this build, the array occupies a higher address than the scalar |
| `dump_frame()` enter and exit use the same addresses | The function reuses the same stack locations when called again from the same `walk_stack()` frame |
Objects and lifetimes (all correct):
- marker, depth, max_depth live for the duration of each walk_stack call, born on entry and dead on return, in strict last-in, first-out order.
- local_int, p_local, local_buf live only inside each dump_frame call. No pointer to them is stored or returned, so no dangling stack pointer exists.

Limits of "0 errors": Memcheck is strong on heap misuse and uninitialized reads, but it does not do bounds checking on stack arrays or detect returned stack addresses in general. A clean report here means no heap errors and no invalid accesses. The stronger evidence of correctness is the program logic, because no address is used after its frame ends.

A correction to my earlier diagrams: the local_buf and local_int placement above is what a real build produced. My earlier frame sketch put local_buf at the lowest address, which does not match your output. The stride and aliasing conclusions were right.
