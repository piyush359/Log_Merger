#include "huffman.hpp"
#include <queue>
#include <functional>
#include <stdexcept>

std::unordered_map<int, uint64_t>
build_frequency_table(const std::vector<uint8_t>& data) {
    std::unordered_map<int, uint64_t> freq;
    for (uint8_t b : data) freq[static_cast<int>(b)]++;
    return freq;
}

std::shared_ptr<HuffNode>
build_huffman_tree(const std::unordered_map<int, uint64_t>& freqs) {
    if (freqs.empty()) throw std::runtime_error("Empty frequency table");

    auto cmp = [](const std::shared_ptr<HuffNode>& a, const std::shared_ptr<HuffNode>& b){
        return a->freq > b->freq;
    };
    std::priority_queue<
        std::shared_ptr<HuffNode>,
        std::vector<std::shared_ptr<HuffNode>>,
        decltype(cmp)> pq(cmp);

    for (const auto& [sym, f] : freqs)
        pq.push(std::make_shared<HuffNode>(f, sym));

    if (pq.size() == 1) {
        auto leaf = pq.top(); pq.pop();
        return std::make_shared<HuffNode>(leaf->freq, -1, leaf, nullptr);
    }

    while (pq.size() > 1) {
        auto left  = pq.top(); pq.pop();
        auto right = pq.top(); pq.pop();
        pq.push(std::make_shared<HuffNode>(left->freq + right->freq, -1, left, right));
    }
    return pq.top();
}

static void walk(const std::shared_ptr<HuffNode>& node,
                 const std::string& code,
                 std::unordered_map<int, std::string>& out) {
    if (!node) return;
    if (node->is_leaf()) { out[node->symbol] = code.empty() ? "0" : code; return; }
    walk(node->left,  code + "0", out);
    walk(node->right, code + "1", out);
}

std::unordered_map<int, std::string>
build_code_table(const std::shared_ptr<HuffNode>& root) {
    std::unordered_map<int, std::string> codes;
    walk(root, "", codes);
    return codes;
}

std::pair<std::vector<uint8_t>, uint64_t>
encode(const std::vector<uint8_t>& data,
       const std::unordered_map<int, std::string>& codes) {
    std::string bits;
    bits.reserve(data.size() * 4);
    for (uint8_t b : data) bits += codes.at(static_cast<int>(b));

    uint64_t total_bits = bits.size();
    while (bits.size() % 8 != 0) bits += '0';

    std::vector<uint8_t> packed;
    packed.reserve(bits.size() / 8);
    for (std::size_t i = 0; i < bits.size(); i += 8) {
        uint8_t byte = 0;
        for (int b = 0; b < 8; ++b)
            if (bits[i + b] == '1') byte |= (1 << (7 - b));
        packed.push_back(byte);
    }
    return { packed, total_bits };
}

HuffResult compress(const std::vector<uint8_t>& data) {
    auto freq  = build_frequency_table(data);
    auto root  = build_huffman_tree(freq);
    auto codes = build_code_table(root);
    auto [encoded, huff_bits] = encode(data, codes);

    HuffResult r;
    r.tree_root     = root;
    r.codes         = codes;
    r.original_bits = static_cast<uint64_t>(data.size()) * 8;
    r.huffman_bits  = huff_bits;
    return r;
}
