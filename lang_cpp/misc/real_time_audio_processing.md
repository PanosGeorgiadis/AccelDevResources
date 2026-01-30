
## Real-time-safe code

- The worst-case execution time is
    - deterministic,
    - known in advance,
    - independeent of application data,
    - shorter than the given deadline.
- The code does not fail.
- don’t call anything that might block
    (non-deterministic execution time + priority inversion!)
    -  don’t try to acquire a mutex
    -  don’t allocate / deallocate memory
    -  don’t do any I/O
    -  don’t interact with the thread scheduler
    -  don’t do any other system calls
-  don’t call any 3rd-party code if you don’t know what it’s doing
-  don’t use algorithms with > O(1) complexity
-  don’t use algorithms with amortised O(1) complexity

_amortization example_

std::vector::emplace_back() is amortised O(1), because memory allocation might be needed in case initial size increases
