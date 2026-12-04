Memory map: aliasing_example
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

