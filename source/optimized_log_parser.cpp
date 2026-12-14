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

#include <algorithm>
#include <array>
#include <charconv>
#include <cstdint>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace {

/// @brief Helper to read a file and return ifstream object.
std::ifstream ReadFile(const std::filesystem::path& file) {
  std::ifstream ifs(file);
  if (!ifs.is_open()) {
    throw std::runtime_error("Failed to open file: " + file.string());
  }
  return ifs;
}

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

/// @brief Helper to parse a line from the log file and fills latencies and error_per_service map.
void ParseLine(std::string_view line,
               std::vector<std::uint16_t>& latencies,
               std::map<std::string, std::uint64_t>& error_per_service) {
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

  latencies.push_back(ParseLatency(tokens[4]));
  if (tokens[1] == "ERROR") {
    error_per_service[std::string(tokens[2])]++;
  }
}

/// @brief Helper to calculate average latency from the latencies vector.
double CalculateAverageLatency(const std::vector<std::uint16_t>& latencies) {
  if (latencies.empty()) {
    return 0;
  }

  std::uint64_t sum = 0;
  for (const auto& latency : latencies) {
    sum += latency;
  }

  return static_cast<double>(sum) / static_cast<double>(latencies.size());
}

/// @brief Helper to calculate p99 latency from the latencies vector. Reorders the vector.
double CalculateP99Latency(std::vector<std::uint16_t>& latencies) {
  if (latencies.empty()) {
    return 0;
  }

  const std::size_t index = (((latencies.size() * 99) + 99) / 100) - 1;
  std::ranges::nth_element(latencies, latencies.begin() + static_cast<std::ptrdiff_t>(index));

  return static_cast<double>(latencies[index]);
}

}  // namespace

namespace mystic {

Report OptimizedLogParser::Parse(const std::filesystem::path& file) {
  Report report;
  std::vector<std::uint16_t> latencies;
  std::ifstream ifs = ReadFile(file);
  std::string line;
  while (std::getline(ifs, line)) {
    ParseLine(line, latencies, report.errors_per_service);
  }
  report.total_lines = latencies.size();
  report.average_latency = CalculateAverageLatency(latencies);
  report.p99_latency = CalculateP99Latency(latencies);
  return report;
}

}  // namespace mystic
