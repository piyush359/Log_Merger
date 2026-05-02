#pragma once
#include <string>
#include <memory>
#include <vector>
#include <unordered_map>
#include <cstdint>

struct LogFile {
    std::string path;
    std::string name;
    std::size_t size_bytes;
};

struct MergeNode {
    std::size_t cost;
    std::string label;
    std::shared_ptr<MergeNode> left;
    std::shared_ptr<MergeNode> right;
    MergeNode(std::size_t c, std::string lbl,
              std::shared_ptr<MergeNode> l = nullptr,
              std::shared_ptr<MergeNode> r = nullptr)
        : cost(c), label(std::move(lbl)), left(std::move(l)), right(std::move(r)) {}
    bool is_leaf() const { return !left && !right; }
};

struct HuffNode {
    uint64_t freq;
    int symbol;
    std::shared_ptr<HuffNode> left;
    std::shared_ptr<HuffNode> right;
    HuffNode(uint64_t f, int sym = -1,
             std::shared_ptr<HuffNode> l = nullptr,
             std::shared_ptr<HuffNode> r = nullptr)
        : freq(f), symbol(sym), left(std::move(l)), right(std::move(r)) {}
    bool is_leaf() const { return symbol != -1; }
};

struct MergeStep {
    std::shared_ptr<MergeNode> a;
    std::shared_ptr<MergeNode> b;
    std::shared_ptr<MergeNode> merged;
};

struct MergeResult {
    std::shared_ptr<MergeNode> root;
    std::size_t optimal_cost;
    std::size_t naive_cost;
    std::vector<MergeStep> steps;
};

struct HuffResult {
    std::shared_ptr<HuffNode>            tree_root;
    std::unordered_map<int, std::string> codes;
    uint64_t original_bits;
    uint64_t huffman_bits;
};
