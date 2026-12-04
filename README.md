# ParallelConnect

Educational C++20 graph connectivity experiment comparing sequential disjoint-set union, global mutex locking, fine-grained root locking and atomic compare-and-swap. The repository owner compiled, tested, benchmarked and published the implementations.

## Build and test
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
./build/parallelconnect --bench > fine_results.csv
```

## Architecture and measurements
Parent pointers decrease by ID; the implementation does not use union by rank. Fine-grained locking validates roots under two vertex locks before linking. Atomic path halving uses sequentially consistent operations. Final partitions are compared with a sequential reference; concurrent query linearizability and exhaustive race freedom are not established.

See [benchmark methodology and complete median results](FINE_LOCKING.md), [raw latest results](fine_results.csv) and [earlier results](mac_results.csv). The latest experiment includes 130 timed runs across two synthetic workloads, each with 100,000 vertices and 500,000 edges. Timings include worker creation and joining, not data generation or verification.
