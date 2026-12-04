# ParallelConnect
An educational C++20 graph connectivity experiment comparing sequential disjoint-set union, a global mutex, and atomic compare-and-swap parent updates. Initial implementation generated with ChatGPT. The repository owner built, tested, benchmarked and published it.

## Reproduce
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/parallelconnect --bench > results.csv
```
The benchmark repeats two synthetic partitioned workloads five times, each with 100,000 vertices and 500,000 edges. Timings include worker creation and joining, but exclude data generation and verification. Compare medians, not best runs. All variants are checked against the sequential final partition. Parent pointers decrease by ID, preventing cycles; this is not union by rank. Atomic operations use default sequential consistency. Tests check final partitions, not linearizability of concurrent queries. No fine-grained locking variant or formal lock-free proof is supplied. Performance depends on hardware and workload.


## Local benchmark (December 4, 2026)
Apple Silicon macOS, AppleClang 21, CMake Release. Partition test passed. Median elapsed milliseconds across five repetitions:

| Workload | Implementation | Threads | Median ms |
|---|---|---:|---:|
| partitioned | sequential | 1 | 2.152 |
| partitioned | mutex | 1 | 6.653 |
| partitioned | atomic | 1 | 3.392 |
| partitioned | mutex | 2 | 11.631 |
| partitioned | atomic | 2 | 3.546 |
| partitioned | mutex | 4 | 24.852 |
| partitioned | atomic | 4 | 3.833 |
| partitioned | mutex | 8 | 43.307 |
| partitioned | atomic | 8 | 4.807 |
| clustered | sequential | 1 | 2.210 |
| clustered | mutex | 1 | 6.667 |
| clustered | atomic | 1 | 3.648 |
| clustered | mutex | 2 | 11.672 |
| clustered | atomic | 2 | 3.618 |
| clustered | mutex | 4 | 25.951 |
| clustered | atomic | 4 | 3.109 |
| clustered | mutex | 8 | 42.514 |
| clustered | atomic | 8 | 4.429 |

Atomic updates outperform the global mutex in these workloads but do not necessarily beat sequential execution. See [raw results](mac_results.csv).
