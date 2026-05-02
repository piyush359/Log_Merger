#pragma once
#include "models.hpp"
#include <vector>
#include <unordered_map>
#include <string>

// Build a byte-frequency table from raw data.
std::unordered_map<int, uint64_t> build_frequency_table(const std::vector<uint8_t>& data);

// Build the Huffman tree from a frequency table.
std::shared_ptr<HuffNode> build_huffman_tree(const std::unordered_map<int, uint64_t>& freqs);

// Walk the tree to assign bit-string codes to each byte value.
std::unordered_map<int, std::string> build_code_table(const std::shared_ptr<HuffNode>& root);

// Encode data using the code table; returns packed bytes + total bit count.
std::pair<std::vector<uint8_t>, uint64_t>
encode(const std::vector<uint8_t>& data,
       const std::unordered_map<int, std::string>& codes);

// Full pipeline: frequency → tree → codes → encode → return HuffResult.
HuffResult compress(const std::vector<uint8_t>& data);
