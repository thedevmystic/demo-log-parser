#include <exception>
#include <iostream>
#include <memory>

#include "log_parser_base.hpp"
#if defined(DEMOLOGPARSER_BACKEND_BASIC)
#  include "basic_log_parser.hpp"
#elif defined(DEMOLOGPARSER_BACKEND_OPTIMIZED)
#  include "optimized_log_parser.hpp"
#endif

namespace {

// NOLINTNEXTLINE(modernize-avoid-c-arrays)
const char* ParseArgs(const int argc, const char* argv[]) {
  if (argc < 2) {
    std::cerr << "Usage: " << argv[0] << " <log_file_path>" << "\n";
    return nullptr;
  }
  return argv[1];
}

std::unique_ptr<mystic::LogParserBase> CreateParser() {
#if defined(DEMOLOGPARSER_BACKEND_BASIC)
  return std::make_unique<mystic::BasicLogParser>();
#elif defined(DEMOLOGPARSER_BACKEND_OPTIMIZED)
  return std::make_unique<mystic::OptimizedLogParser>();
#else
#  error "No backend defined."
#endif
}

void PrintReport(const mystic::Report& report) {
#if defined(DEMOLOGPARSER_BACKEND_BASIC)
  std::cout << "Backend: BasicLogParser\n";
#elif defined(DEMOLOGPARSER_BACKEND_OPTIMIZED)
  std::cout << "Backend: OptimizedLogParser\n";
#endif
  std::cout << "Total lines: " << report.total_lines << "\n";
  std::cout << "Errors per service:\n";
  for (const auto& [service, count] : report.errors_per_service) {
    std::cout << "    Service: " << service << ", Error count: " << count << "\n";
  }
  std::cout << "Average latency: " << report.average_latency << "\n";
  std::cout << "99th percentile latency: " << report.p99_latency << "\n";
}

}  // namespace

int main(const int argc, const char* argv[]) {
  // Read args
  const char* file = ParseArgs(argc, argv);
  if (!file) {
    return 1;
  }

  const auto parser = CreateParser();
  mystic::Report report;
  try {
    report = parser->Parse(file);
  } catch (const std::exception& e) {
    std::cerr << "Error parsing log file: " << e.what() << "\n";
    return 1;
  }

  PrintReport(report);

  return 0;
}
