# ParallelConnect
An educational C++20 graph connectivity experiment comparing sequential disjoint-set union, a global mutex, and atomic compare-and-swap parent updates. Initial implementation generated with ChatGPT; personal contributions should be described accurately.

## Reproduce
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/parallelconnect --bench > results.csv
```
The benchmark repeats two synthetic partitioned workloads five times, each with 100,000 vertices and 500,000 edges. Timings include worker creation and joining, but exclude data generation and verification. Compare medians, not best runs. All variants are checked against the sequential final partition. Parent pointers decrease by ID, preventing cycles; this is not union by rank. Atomic operations use default sequential consistency. Tests check final partitions, not linearizability of concurrent queries. No fine-grained locking variant or formal lock-free proof is supplied. Performance depends on hardware and workload.

## Personal exercise
Implement union by size in the sequential version, explain why it changes root identity, and update the correctness test to compare partitions instead of root IDs. Add tests for isolated vertices, duplicate edges and self-loops before benchmarking again.
