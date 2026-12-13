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

INITIAL_TIMESTAMP = 1767225600  # in seconds (Jan 1, 2026 0:00:00 UTC)
EPOCH_START = datetime(1970, 1, 1, tzinfo=UTC)


def build_status_to_level_map() -> list[str]:
    max_status = max(STATUSES)
    status_to_level_map = ["INFO"] * (max_status + 1)
    for status in STATUSES:
        if 400 <= status < 500:
            status_to_level_map[status] = "WARN"
        elif 500 <= status < 600:
            status_to_level_map[status] = "ERROR"
        else:
            status_to_level_map[status] = "INFO"
    return status_to_level_map


STATUS_TO_LEVEL = build_status_to_level_map()


def parse_args() -> argparse.Namespace:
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


def format_timestamp(ts: int) -> str:
    dt = EPOCH_START + timedelta(seconds=ts)
    return f"{dt.strftime('%Y-%m-%dT%H:%M:%S')}Z"


def main():
    args = parse_args()
    rng = random.Random(args.seed)

    randint = rng.randint
    choice = rng.choice
    services = SERVICES
    statuses = STATUSES
    status_to_level = STATUS_TO_LEVEL

    timestamp = INITIAL_TIMESTAMP
    timestamp_str = format_timestamp(timestamp)

    batch_size = 10_000
    batches: list[str] = []
    append = batches.append

    with open(args.output, "w", buffering=4 * 1024 * 1024) as f:
        for _ in range(args.lines):
            prev_timestamp = timestamp
            increment = randint(0, 5)
            timestamp += increment
            if timestamp != prev_timestamp:
                timestamp_str = format_timestamp(timestamp)

            status = choice(statuses)
            level = status_to_level[status]
            service = choice(services)
            latency = randint(MIN_LATENCY, MAX_LATENCY)

            append(f"{timestamp_str} {level} {service} {status} {latency}\n")

            if len(batches) >= batch_size:
                f.writelines(batches)
                batches.clear()

        # Write any remaining lines in the batch
        if batches:
            f.writelines(batches)
            batches.clear()

    print(f"Generated {args.lines} log lines in '{args.output}'.")


if __name__ == "__main__":
    main()
