# Fine-grained Union-Find experiment

The fourth implementation uses a mutex per vertex and atomic parent pointers. It locks both candidate roots with `std::scoped_lock`, checks that both are still roots, and links the larger root to the smaller. Failed validation triggers a retry. Atomic path halving only redirects a pointer to an ancestor. Strictly decreasing non-root pointers prevent cycles. Disjoint root pairs can be merged concurrently.

Build and reproduce:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/parallelconnect --bench > fine_results.csv
```

The same synthetic edges are used for all variants. The benchmark uses 100,000 vertices, 500,000 edges, two locality patterns, five repetitions, and 1/2/4/8 threads. Timing includes thread creation and joining. Each final partition is compared against the sequential implementation. The implementation uses root ID ordering, not union by rank. The tests do not constitute a formal linearizability proof or exhaustive race detection. Per-vertex mutexes increase memory overhead; fixed execution order and synthetic workloads limit generalization. No universal speedup is claimed.


## Local results
Apple M2, 8 CPU cores, 8 GiB RAM, macOS 27.0 (26A428), Apple Clang 21.0.0. Measurements reproduced locally on December 4, 2026.

Median elapsed milliseconds across five repetitions.

| Workload | Implementation | Threads | Median ms |
|---|---|---:|---:|
| partitioned | sequential | 1 | 2.364 |
| partitioned | mutex | 1 | 7.018 |
| partitioned | mutex | 2 | 11.459 |
| partitioned | mutex | 4 | 22.886 |
| partitioned | mutex | 8 | 42.097 |
| partitioned | fine_locked | 1 | 9.075 |
| partitioned | fine_locked | 2 | 5.996 |
| partitioned | fine_locked | 4 | 4.626 |
| partitioned | fine_locked | 8 | 6.281 |
| partitioned | atomic | 1 | 3.543 |
| partitioned | atomic | 2 | 3.551 |
| partitioned | atomic | 4 | 3.104 |
| partitioned | atomic | 8 | 4.800 |
| clustered | sequential | 1 | 2.149 |
| clustered | mutex | 1 | 6.597 |
| clustered | mutex | 2 | 9.541 |
| clustered | mutex | 4 | 23.382 |
| clustered | mutex | 8 | 41.179 |
| clustered | fine_locked | 1 | 8.005 |
| clustered | fine_locked | 2 | 5.858 |
| clustered | fine_locked | 4 | 4.263 |
| clustered | fine_locked | 8 | 8.089 |
| clustered | atomic | 1 | 3.571 |
| clustered | atomic | 2 | 3.564 |
| clustered | atomic | 4 | 3.072 |
| clustered | atomic | 8 | 4.537 |

See [raw results](fine_results.csv). Compare against the sequential baseline as well as the global mutex; concurrency does not guarantee speedup.
