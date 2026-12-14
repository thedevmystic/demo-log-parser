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
/// @file mapped_file.hpp
/// @brief This file defines the MappedFile class, which provides functionality for memory-mapped
/// file operations.
/// @author thedevmystic (Surya) <thedevmystic@gmail>
/// @license Apache-2.0
/// ------------------------------------------------------------------------------------------------

#ifndef MYSTIC_MAPPED_FILE_HPP
#define MYSTIC_MAPPED_FILE_HPP

#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

#include <cstddef>
#include <filesystem>
#include <stdexcept>
#include <string_view>

namespace mystic {

/// @brief The MappedFile class provides functionality for memory-mapped file operations.
class MappedFile {
 public:
  /// @brief Constructs a MappedFile object and maps the specified file into memory.
  /// @param file The name of the file to be mapped.
  explicit MappedFile(const std::filesystem::path& file) {
    const int fd = ::open(file.c_str(), O_RDONLY);
    if (fd == -1) {
      throw std::runtime_error("Failed to open file: " + file.string());
    }

    struct stat info{};
    if (fstat(fd, &info) == -1) {
      ::close(fd);
      throw std::runtime_error("Failed to get file size: " + file.string());
    }
    size_ = static_cast<std::size_t>(info.st_size);

    if (size_ == 0) {
      ::close(fd);
      throw std::runtime_error("File is empty: " + file.string());
    }

    data_ = ::mmap(nullptr, size_, PROT_READ, MAP_PRIVATE, fd, 0);
    ::close(fd);

    if (data_ == MAP_FAILED) {
      throw std::runtime_error("Failed to map file: " + file.string());
    }
  }

  /// @brief Destructor that unmaps the file from memory and closes the file descriptor.
  ~MappedFile() {
    if (data_ != nullptr) {
      ::munmap(data_, size_);
    }
  }

  MappedFile(const MappedFile&) = delete;             ///< Deleted copy constructor.
  MappedFile& operator=(const MappedFile&) = delete;  ///< Deleted copy

  /// @brief Returns a view of the mapped file's contents.
  std::string_view View() const { return {static_cast<const char*>(data_), size_}; }

 private:
  void* data_ = nullptr;  ///< Pointer to the mapped memory region.
  std::size_t size_ = 0;  ///< Size of the mapped file.
};

}  // namespace mystic

#endif  // MYSTIC_MAPPED_FILE_HPP
