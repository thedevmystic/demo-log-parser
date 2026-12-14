# Demo Log Parser

This is a demo project showcasing a C++ implementation of a log parser.

It features two implementations:
1. A basic implementation: This implementation is simple and naive.
2. An advanced implementation: This implementation utilizes optimization techniques to make the parser more performant under load.

## Results

| Metric               | Basic           | Advanced        |
|----------------------|-----------------|-----------------|
| Runtime (mean ± σ)   | 3.875 ± 0.043 s | 0.184 ± 0.013 s |
| Throughput (lines/s) | 2.58 million    | 54.4 million    |
| Throughput           | ~109 MB/s       | 2.3 GB/s        |
| Memory Usage         | ~18.96 MiB      | 336 KiB         |

### Runtime

Runtime is calculated by hyperfine. It is total wall-clock time that the program spent.

### Throughput

- For lines/s it is calculated as `10,000,000 / total time`.
- For MB/s it is calculated as `421 MB / total time`. (The `logs.txt` file of length `10,000,000` lines with seed `42` is 421 MB).

### Memory Usage

Memory usage is calculated using private memory provided to the program (RssAnon).
To verify it yourself, include `print_rss_anon.hpp` in the parser's implementation file, and add `PrintRssAnon();` before `return report;`.

Example:
```cpp
#include "print_rss_anon.hpp"

AdvancedLogParser::Parse(...) {
  // ...
  PrintRssAnon();
  return report;
}
```

> **NOTE:** Total RSS of advanced version is 404 MiB because it includes memory-mapped log file but it can be reclaimed by the OS.
> That's why we use RssAnon to showcase actual private memory.

## Log Format

The log format is simple:
```
[Timestamp] [Level] [Service] [Status] [Latency]
```

1. `[Timestamp]`: It is an ISO 8601 timestamp in UTC. It utilizes the following format: `YYYY-MM-DDTHH:mm:ssZ`.
2. `[Level]`: The level of the log. It has 3 valid values: `INFO`, `WARN`, and `ERROR`.
3. `[Service]`: The area of service this log is from. For simplicity we only have 5 services: `auth`, `payment`, `search`, `notification`, `orders`.
4. `[Status]`: The HTTP status code of the request.
5. `[Latency]`: A whole value between 0-1000 in milliseconds.

So, an entry may look like:
```
2026-12-15T16:22:34.343Z INFO auth 200 123
```

## Optimizations

The advanced implementation is built step by step, and each step is measured:

| Step | Change               | Runtime | Speedup vs. basic |
|------|----------------------|---------|-------------------|
| 0    | Baseline             | 3.875 s | 1.0x              |
| 1    | Zero-copy Parsing    | 1.150 s | 3.37x             |
| 2a   | Algorithm            | 0.752 s | 5.15x             |
| 2b   | Histogram Percentile | 0.711 s | 5.45x             |
| 3    | Memory-mapping       | 0.428 s | 9.05x             |
| 4    | Parallelization      | 0.184 s | 21.1x             |

| Step | Change               | Description |
|------|----------------------|-------------|
| 0    | Baseline             | A naive implementation using `getline`, string streams, and sorting. |
| 1    | Zero-copy Parsing    | Switching from strings and streams to `string_view` and `std::from_chars` manual parsing. |
| 2a   | Algorithm            | Switching from `std::ranges::sort` to `std::ranges::nth_element`. |
| 2b   | Histogram Percentile | Switching from vector to store latencies to using a histogram. This exploits the fact that we have only 1001 valid latency values. There is a trade-off, now it's not for general purpose and tied specifically to our needs. |
| 3    | Memory-mapping       | Using `mmap` instead of `getline` and `fstream`. |
| 4    | Parallelization      | Added multi-threading support. This was tested on 2-core / 4-threads. |

## Benchmarks

Both implementations are run on a log file containing 10 million entries. They report:
- Total lines processed.
- Error count per service.
- Average latency.
- p99 latency.

We then benchmark both of these for:
- Wall-clock runtime.
- Throughput (lines/s and MB/s).
- Private memory usage at the end of parsing.

## How to Run

```bash
# Generate the log file
python3 scripts/generate_logs.py --lines 10000000 --seed 42 --output logs.txt

# Build with CMake (Both presets inherit from release)
cmake --preset basic
cmake --build --preset basic

cmake --preset advanced
cmake --build --preset advanced

# Benchmark runtime
hyperfine --warmup 2 --runs 50 './build/basic/demo_log_parser logs.txt' './build/advanced/demo_log_parser logs.txt'
```

## Test Environment

| Type | Value |
| --- | --- |
| Machine | GitHub Codespaces |
| CPU | AMD EPYC 7763 (2-Core / 4-Threads) |
| RAM | 16 GB |
| OS | Ubuntu 24.04.5 LTS |
| Compiler | GCC |

We use GitHub Codespaces, so machine is not a bottleneck. Timing may differ as Codespaces is a cloud VM.
