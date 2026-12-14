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
#include <cstdint>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "log_parser_base.hpp"

namespace {

/// @brief Helper to read a file and return ifstream object.
std::ifstream ReadFile(const std::filesystem::path& file) {
  std::ifstream ifs(file);
  if (!ifs.is_open()) {
    throw std::runtime_error("Failed to open file: " + file.string());
  }
  return ifs;
}

/// @brief Helper to parse a line from the log file and fills latencies and error_per_service map.
void ParseLine(const std::string& line,
               std::vector<std::uint16_t>& latencies,
               std::map<std::string, std::uint64_t>& error_per_service) {
  std::istringstream iss(line);

  std::string timestamp;
  std::string level;
  std::string service;
  std::uint16_t status = 0;
  std::uint16_t latency = 0;

  if (!(iss >> timestamp >> level >> service >> status >> latency)) {
    throw std::runtime_error("Failed to parse line: " + line);
  }

  latencies.push_back(latency);
  if (level == "ERROR") {
    error_per_service[service]++;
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

/// @brief Helper to calculate p99 latency from the latencies vector. Assumes the vector is sorted.
double CalculateP99Latency(const std::vector<std::uint16_t>& latencies) {
  if (latencies.empty()) {
    return 0;
  }

  const std::size_t index = (((latencies.size() * 99) + 99) / 100) - 1;
  return latencies[index];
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
  std::ranges::sort(latencies);
  report.total_lines = latencies.size();
  report.average_latency = CalculateAverageLatency(latencies);
  report.p99_latency = CalculateP99Latency(latencies);
  return report;
}

}  // namespace mystic
