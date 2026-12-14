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
/// @file basic_log_parser.hpp
/// @brief This file defines basic log parser.
/// @author thedevmystic (Surya) <thedevmystic@gmail>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#ifndef MYSTIC_OPTIMIZED_LOG_PARSER_HPP_
#define MYSTIC_OPTIMIZED_LOG_PARSER_HPP_

#include "log_parser_base.hpp"

namespace mystic {

/// @brief Optimized log parser class.
class OptimizedLogParser : public LogParserBase {
 public:
  /// @brief Constructor for OptimizedLogParser.
  OptimizedLogParser() = default;

  /// @brief Parses the log file and generates a report.
  /// @param file The path to the log file to be parsed.
  /// @return A Report object containing the parsed data.
  Report Parse(const std::filesystem::path& file) override;
};

}  // namespace mystic

#endif  // MYSTIC_OPTIMIZED_LOG_PARSER_HPP_
