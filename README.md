# Sorting Algorithms Benchmark

A C++ benchmark that runs several sorting algorithms against datasets of different sizes and shapes, measuring execution time, comparisons and swaps, with a Python pipeline to generate the input data and post-process the results.

## Algorithms (`sorting_algorithms.cpp`)

- Bubble Sort
- Selection Sort
- Insertion Sort
- Merge Sort
- Quick Sort (median-of-three-ish pivot: middle element swapped to the end)
- Heap Sort
- `std::sort` (used as a reference baseline, wrapped in `stdSortWrapper`)

Each algorithm receives a `SortStats` struct (`sorting_algorithms.h`) and increments `comparations` and `swaps` as it runs, so both counters are measured for every algorithm.

## Data generation (`dataGenerator.py`)

For each size `n` in `[100, 1000, 10000, 100000, 1000000]`, the script writes one file per pattern into `datasetFiles/`:

- `random_<n>.txt` — `n` random integers in `[1, n]`
- `sorted_<n>.txt` — integers `1..n` in ascending order
- `reversed_<n>.txt` — integers `n..1` in descending order
- `duplicates_<n>.txt` — `n` random integers in `[1, 10]` (many duplicates)
- `nearly_sorted_<n>.txt` — `1..n` with `n/20` random pairs of elements swapped

The repo also ships separate `Combinations_of_ascending_and_descending_two_sub_arrays-input*.txt` files (sizes up to 4,000,000) that are **not** produced by `dataGenerator.py` — they come from another source and are kept as-is.

## What is measured (`benchmark.cpp`)

`runBenchmarks()` loads each dataset file in `datasetFiles/` (one integer per line, via `loadDataset`) and runs every algorithm on a fresh copy of the data for 5 runs (`runs = 5`). For each run it records:

- `time_ms` — wall-clock time of the sort call (`std::chrono::high_resolution_clock`)
- `comparations` — number of element comparisons
- `swaps` — number of element swaps/moves

Bubble, Selection and Insertion sort are skipped for datasets with `n > 50000` (too slow). After each sort, `isSortedCorrectly()` checks the array is non-decreasing and prints an `ERROR` line to stderr if an algorithm produced an unsorted result. All results are written to `results.csv` with columns `algorithm,dataset,n,run,time_ms,comparations,swaps`.

`procesed_results.py` reads `results.csv`, groups rows by dataset family (`ds_extern` for the `Combinations_*` files, `dsg_random`, `dsg_sorted`, `dsg_reversed`, `dsg_duplicates`, `dsg_nearly_sorted`) and by `n`, averages `time_ms`/`comparations`/`swaps` over the 5 runs, and writes one row per `(dataset family, n)` to `procesed_results.csv`, with `skip` where an algorithm was skipped.

## Build and run

Compile:

```bash
g++ -O2 -std=c++17 main.cpp benchmark.cpp sorting_algorithms.cpp -o benchmark_app
```

Run, in order:

```bash
python3 dataGenerator.py      # generates datasetFiles/*.txt
./benchmark_app                # runs all algorithms, writes results.csv
python3 procesed_results.py    # averages results.csv into procesed_results.csv
```

## Sample results (`procesed_results.csv`, random dataset, time in ms)

| n       | Bubble | Selection | Insertion | Merge   | Quick   | Heap    | StdSort |
|---------|--------|-----------|-----------|---------|---------|---------|---------|
| 100     | 0.057  | 0.032     | 0.021     | 0.038   | 0.011   | 0.018   | 0.015   |
| 10000   | 347.940| 110.718   | 79.603    | 2.622   | 1.374   | 2.201   | 1.279   |
| 100000  | skip   | skip      | skip      | 30.592  | 15.982  | 30.100  | 19.465  |
| 1000000 | skip   | skip      | skip      | 313.937 | 180.628 | 353.816 | 195.471 |

## File structure

```
main.cpp                  # entry point, calls runBenchmarks()
benchmark.cpp / .h        # dataset loading, correctness check, benchmark loop
sorting_algorithms.cpp/.h # the sorting algorithms and SortStats
dataGenerator.py          # generates datasetFiles/*.txt
procesed_results.py       # averages results.csv -> procesed_results.csv
datasetFiles/             # input data (.txt), one integer per line
results.csv               # raw per-run benchmark output
procesed_results.csv      # averaged results per dataset family and n
```
