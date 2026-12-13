#include <iostream>

#include "basic_log_parser.hpp"

int main(const int argc, const char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <log_file_path>" << "\n";
    return 1;
  }

  const char* file = argv[1];
  mystic::BasicLogParser parser;
  mystic::Report report = parser.Parse(file);

  std::cout << "Report for file: " << file << "\n";
  std::cout << "Total lines: " << report.total_lines << "\n";
  for (const auto& [service, count] : report.errors_per_service) {
    std::cout << "Service: " << service << ", Error count: " << count << "\n";
  }
  std::cout << "Average latency: " << report.average_latency << "\n";
  std::cout << "99th percentile latency: " << report.p99_latency << "\n";
  return 0;
}
