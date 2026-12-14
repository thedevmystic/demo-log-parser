/// ------------------------------------------------------------------------------------------------
/// Copyright 2026-present thedevmystic
///
/// Licensed under the Apache License, Version 2.0 (the "License");
/// you may not use this file except in compliance with the License.
/// You may obtain a copy of the License at
///
///     http://www.apache.org/licenses/LICENSE-2.0
///
/// Unless required by applicable law or agreed to in writing, software
/// distributed under the License is distributed on an "AS IS" BASIS,
/// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
/// See the License for the specific language governing permissions and
/// limitations under the License.
/// ------------------------------------------------------------------------------------------------
/// @file optimized_log_parser.cpp
/// @brief This file contains the implementation of the OptimizedLogParser class.
/// @author thedevmystic (Surya) <thedevmystic@gmail>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#include "optimized_log_parser.hpp"

#include <array>
#include <charconv>
#include <cstdint>
#include <cstddef>
#include <filesystem>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>

#include "mapped_file.hpp"
#include "print_rss_anon.hpp"

namespace {

constexpr std::uint16_t kMaxLatency = 1000;
using Histogram = std::array<std::uint64_t, kMaxLatency + 1>;

/// @brief Helper to parse latency from a string_view.
std::uint16_t ParseLatency(std::string_view latency_str) {
  const char* const begin = latency_str.data();
  const char* const end = latency_str.data() + latency_str.size();

  std::uint16_t latency = 0;
  const auto [ptr, ec] = std::from_chars(begin, end, latency);

  if (ec != std::errc() || ptr != end) {
    throw std::runtime_error("Failed to parse latency: " + std::string(latency_str));
  }

  return latency;
}

/// @brief Helper to parse a line from the log file and fills histogram and error_per_service map.
void ParseLine(std::string_view line,
               Histogram& histogram,
               std::map<std::string, std::uint64_t>& errors_per_service) {
  // Format: [Timestamp] [Level] [Service] [Status] [Latency]
  // We only need to extract Level, Service, and Latency for our report.
  std::array<std::string_view, 5> tokens;
  std::string_view remaining = line;

  for (std::size_t i = 0; i < tokens.size() - 1; ++i) {
    std::size_t pos = remaining.find(' ');
    if (pos == std::string_view::npos) {
      throw std::runtime_error("Failed to parse line: " + std::string(line));
    }
    tokens[i] = remaining.substr(0, pos);
    remaining.remove_prefix(pos + 1);
  }
  tokens.back() = remaining;

  const std::uint16_t latency = ParseLatency(tokens[4]);
  if (latency > kMaxLatency) {
    throw std::runtime_error("Latency exceeds maximum allowed value: " + std::to_string(latency));
  }
  histogram[latency]++;
  if (tokens[1] == "ERROR") {
    errors_per_service[std::string(tokens[2])]++;
  }
}

/// @brief Helper to calculate total lines, average and p99 latency from the histogram.
void CalculateStats(const Histogram& histogram, mystic::Report& report) {
  std::uint64_t total = 0;
  std::uint64_t sum = 0;
  for (std::size_t latency = 0; latency < histogram.size(); ++latency) {
    total += histogram[latency];
    sum += histogram[latency] * latency;
  }
  // Total lines processed
  report.total_lines = total;
  if (total == 0) {
    report.average_latency = 0;
    report.p99_latency = 0;
    return;
  }

  // Average latency
  report.average_latency = static_cast<double>(sum) / static_cast<double>(total);

  // 99th percentile latency
  const std::uint64_t rank = ((total * 99) + 99) / 100;
  std::uint64_t cumulative = 0;
  for (std::size_t latency = 0; latency < histogram.size(); ++latency) {
    cumulative += histogram[latency];
    if (cumulative >= rank) {
      report.p99_latency = static_cast<double>(latency);
      break;
    }
  }
}

}  // namespace

namespace mystic {

Report OptimizedLogParser::Parse(const std::filesystem::path& file) {
  Report report{};
  Histogram histogram{};
  const MappedFile mapped(file);
  std::string_view data = mapped.View();
  while (!data.empty()) {
    std::size_t pos = data.find('\n');
    std::string_view line = (pos == std::string_view::npos) ? data : data.substr(0, pos);
    ParseLine(line, histogram, report.errors_per_service);
    if (pos == std::string_view::npos) {
      break;
    }
    data.remove_prefix(pos + 1);
  }
  CalculateStats(histogram, report);
  PrintRssAnon();
  return report;
}

}  // namespace mystic
