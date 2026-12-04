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

AI-generated extension of the original learning scaffold; local execution and validation by the repository owner should be documented after reproduction.
