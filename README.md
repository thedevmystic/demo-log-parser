# Demo Log Parser

This is a demo project showcasing a C++ implementation of a log parser.

It features two implementations:
1. A basic implementation: This implementation is simple and naive. It is not intentionally bottlenecked but shows how a simple approach to something can lead to unintentional bottlenecks.
2. An advanced implementation: This implementation utilizes optimization techniques to make the parser more performant under load. It shows how even a simple thing like a log parser can perform very differently when handled correctly.

## Results

| Metric               | Basic           | Advanced |
|----------------------|-----------------|----------|
| Runtime (mean ± σ)   | 3.875 ± 0.043 s | TBD      |
| Throughput (lines/s) | 2.58 million    | TBD      |
| Throughput (MB/s)    | ~109            | TBD      |
| Peak memory          | 35.3 MiB        | TBD      |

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
|------|--------------------- |---------|-------------------|
| 0    | Baseline             | 3.875 s | 1.0x              |
| 1    | Zero-copy Parsing    | 1.150 s | 3.45x             |
| 2a   | Algorithm            | 0.752 s | 5.16x             |
| 2b   | Histogram Percentile | 0.711 s | 5.5x              |

## What Changed?

| Step | Change               | Description |
| ---- | -------------------- | ----------- |
| 0    | Baseline             | A naive implementation using `getline`, string streams, and sorting. |
| 1    | Zero-copy Parsing    | Switching from strings and streams to `string_view` and `std::from_chars` manual parsing. |
| 2a   | Algorithm            | Switching from `std::sort` to `std::nth_partition`. |
| 2b   | Histogram Percentile | Switching from vector to store latencies to using a histogram. This exploits the fact that we have only 1000 valid latency values. This cuts peak memory 35.3 MiB to 3.75 Mib (9.4x less). There is a trade-off, now it's not for general purpose and tied specifically to our needs. |

## Benchmarks

Both implementations are run on a log file containing 10 million entries. They report:
- Total lines processed.
- Error count per service.
- Average latency.
- p99 latency.

We then benchmark both of these for:
- Wall-clock runtime.
- Throughput (lines/s and MB/s).
- Peak memory usage.

## How to Run

```bash
# Generate the log file
python3 scripts/generate_logs.py --lines 10000000 --seed 42 --output logs.txt

# Build with CMake (Both presets inherits from release)
cmake --preset basic
cmake --build --preset basic

cmake --preset advanced
cmake --build --preset advanced

# Benchmark runtime
hyperfine --warmup 2 --runs 10 './build/basic/demo_log_parser logs.txt' './build/advanced/demo_log_parser logs.txt'

# Peak memory
/usr/bin/time -v ./build/basic/demo_log_parser logs.txt
/usr/bin/time -v ./build/advanced/demo_log_parser logs.txt
```

## Test Environment

| Type | Value |
| --- | --- |
| Machine | GitHub Codespaces |
| CPU | AMD EPYC 7763 (2-Core / 4-Threads) |
| RAM | 16 GB |
| OS | Ubuntu 24.04.5 LTS |
| Compiler | LLVM Clang |

We use GitHub Codespaces, so machine is not a bottleneck.
