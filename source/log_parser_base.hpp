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
/// @file log_parser_base.hpp
/// @brief This file defines base class for all log parsers.
///
/// It defines:
/// - `Level`: An enum class representing log levels.
/// - `Service`: An enum class representing valid services.
/// - `Report`: A struct to hold the report data after parsing logs.
/// - `LogParserBase`: A base class for all log parsers.
///
/// @author thedevmystic (Surya) <thedevmystic@gmail>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#ifndef MYSTIC_LOG_PARSER_BASE_HPP_
#define MYSTIC_LOG_PARSER_BASE_HPP_

#include <cstdint>
#include <map>
#include <filesystem>
#include <string>

namespace mystic {

/// @brief Struct to hold the report data after parsing logs.
struct Report {
  /// @brief Total number of lines processed in the log file.
  std::uint64_t total_lines = 0;
  /// @brief Errors per service.
  std::map<std::string, std::uint64_t> errors_per_service;
  /// @brief Average latency across all services.
  double average_latency = 0.0;
  /// @brief 99th percentile latency across all services.
  double p99_latency = 0.0;
};

/// @brief Base class for all log parsers.
class LogParserBase {
 public:
  /// @brief Virtual destructor for the base class.
  virtual ~LogParserBase() = default;

  /// @brief Pure virtual function to parse a log file.
  /// @param file The path to the log file to be parsed.
  /// @return A Report struct containing the parsed data.
  virtual Report Parse(const std::filesystem::path& file) = 0;
};

}  // namespace mystic

#endif  // MYSTIC_LOG_PARSER_BASE_HPP_
