#pragma once
#include "models.hpp"
#include <vector>
#include <string>
#include <cstdint>

// Load a LogFile descriptor from a path (reads only metadata).
LogFile load_log_file(const std::string& path);

// Read a file's raw bytes into memory.
std::vector<uint8_t> read_bytes(const std::string& path);

// K-way sorted merge of pre-sorted log files → output_path.
// Lines are compared lexicographically (timestamp prefixes sort naturally).
void kway_merge(const std::vector<LogFile>& files,
                const std::string& output_path);
