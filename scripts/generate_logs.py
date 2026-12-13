#!/usr/bin/env python3
"""
generate_logs.py

This file generates a log file for testing the demo log parser. It generates in the format:
[timestamp] [level] [service] [status] [latency]

Usage:
    python3 scripts/generate_logs.py --lines 10000000 --seed 42 --output logs.txt
"""

import argparse
import random
from datetime import UTC, datetime, timedelta
from http import HTTPStatus

LEVELS = ["INFO", "WARN", "ERROR"]
SERVICES = ["auth", "payment", "search", "notification", "orders"]
STATUSES = [int(status) for status in HTTPStatus]

MIN_LATENCY = 1  # in milliseconds
MAX_LATENCY = 1000  # in milliseconds

INITIAL_TIMESTAMP = 1767225600000  # in milliseconds (Jan 1, 2026 0:00:00 UTC)


def parse_args():
    parser = argparse.ArgumentParser(description="Generate log files for testing.")
    parser.add_argument(
        "--lines", type=int, default=10000000, help="Number of log lines to generate."
    )
    parser.add_argument(
        "--seed", type=int, default=42, help="Random seed for reproducibility."
    )
    parser.add_argument(
        "--output", type=str, default="logs.txt", help="Output file name."
    )
    return parser.parse_args()


def ms_to_iso8601(ms: int) -> str:
    epoch = datetime(1970, 1, 1, tzinfo=UTC)
    dt = epoch + timedelta(milliseconds=ms)
    ms = dt.microsecond // 1000
    return f"{dt.strftime('%Y-%m-%dT%H:%M:%S')}.{ms:03d}Z"


def status_to_level(status: int) -> str:
    if 200 <= status < 300:
        return "INFO"
    elif 400 <= status < 500:
        return "WARN"
    elif 500 <= status < 600:
        return "ERROR"
    else:
        return "INFO"


def generate_log_line(rng: random.Random, current_timestamp: int) -> tuple[str, int]:
    next_timestamp = current_timestamp + rng.randint(
        1, 1000
    )  # Increment timestamp by 1 to 1000 ms
    status = rng.choice(STATUSES)
    level = status_to_level(status)
    service = rng.choice(SERVICES)
    latency = rng.randint(MIN_LATENCY, MAX_LATENCY)

    line = f"{ms_to_iso8601(next_timestamp)} {level} {service} {status} {latency}"
    return line, next_timestamp


def main():
    args = parse_args()
    rng = random.Random(args.seed)
    current_timestamp = INITIAL_TIMESTAMP

    with open(args.output, "w") as f:
        for _ in range(args.lines):
            line, current_timestamp = generate_log_line(rng, current_timestamp)
            f.write(line + "\n")

    print(f"Generated {args.lines} log lines in '{args.output}'.")


if __name__ == "__main__":
    main()
