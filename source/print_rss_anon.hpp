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
/// @file print_rss_anon.hpp
/// @brief This file defines a helper function to print the RSSAnon.
/// @author thedevmystic (Surya) <thedevmystic@gmail>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#ifndef MYSTIC_PRINT_RSS_ANON_HPP_
#define MYSTIC_PRINT_RSS_ANON_HPP_

#include <fstream>
#include <iostream>
#include <string>

namespace mystic {

inline void PrintRssAnon() {
  std::ifstream file("/proc/self/status");
  for (std::string line; std::getline(file, line);) {
    if (line.starts_with("Rss")) {
      std::cerr << line << '\n';
    }
  }
}

}  // namespace mystic

#endif  // MYSTIC_PRINT_RSS_ANON_HPP_
