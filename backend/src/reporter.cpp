#include "reporter.hpp"
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>

// ANSI colours (fall back gracefully on Windows)
static const char* RESET  = "\033[0m";
static const char* GREEN  = "\033[32m";
static const char* CYAN   = "\033[36m";
static const char* YELLOW = "\033[33m";
static const char* BOLD   = "\033[1m";

static std::string bar(double fraction, int width = 30) {
    int filled = static_cast<int>(fraction * width);
    return std::string(filled, '#') + std::string(width - filled, '-');
}

static std::string comma(std::size_t n) {
    std::string s = std::to_string(n);
    int pos = static_cast<int>(s.size()) - 3;
    while (pos > 0) { s.insert(pos, ","); pos -= 3; }
    return s;
}

// ─── Merge report ─────────────────────────────────────────────────────────────
void print_merge_report(const MergeResult& res, std::size_t file_count) {
    double saved = res.naive_cost > 0
        ? 1.0 - static_cast<double>(res.optimal_cost) / res.naive_cost
        : 0.0;

    std::cout << "\n" << BOLD << CYAN
              << "╔══════════════════════════════╗\n"
              << "║    MERGE COST REPORT         ║\n"
              << "╚══════════════════════════════╝" << RESET << "\n\n";

    std::cout << "  Files processed  : " << file_count << "\n"
              << "  Naïve cost       : " << YELLOW << comma(res.naive_cost)   << " B" << RESET << "\n"
              << "  Optimal cost     : " << GREEN  << comma(res.optimal_cost) << " B" << RESET << "\n"
              << "  Saved            : " << GREEN  << comma(res.naive_cost - res.optimal_cost)
              << " B  (" << std::fixed << std::setprecision(1) << saved * 100 << "%)" << RESET << "\n"
              << "  Saving bar       : [" << GREEN << bar(saved) << RESET << "]\n\n";

    std::cout << "  Merge steps (smallest-first order):\n";
    for (std::size_t i = 0; i < res.steps.size(); ++i) {
        const auto& s = res.steps[i];
        std::cout << "    " << (i + 1) << ". "
                  << "'" << s.a->label << "' (" << comma(s.a->cost) << "B)"
                  << " + "
                  << "'" << s.b->label << "' (" << comma(s.b->cost) << "B)"
                  << "  →  " << GREEN << comma(s.merged->cost) << "B" << RESET << "\n";
    }
}

// ─── Huffman report ───────────────────────────────────────────────────────────
void print_huffman_report(const HuffResult& res) {
    double ratio = res.original_bits > 0
        ? 1.0 - static_cast<double>(res.huffman_bits) / res.original_bits
        : 0.0;

    std::cout << "\n" << BOLD << CYAN
              << "╔══════════════════════════════╗\n"
              << "║   COMPRESSION REPORT         ║\n"
              << "╚══════════════════════════════╝" << RESET << "\n\n";

    std::cout << "  Original (8-bit) : " << YELLOW << comma(res.original_bits) << " bits" << RESET << "\n"
              << "  Huffman encoded  : " << GREEN  << comma(res.huffman_bits)  << " bits" << RESET << "\n"
              << "  Saved            : " << GREEN
              << comma(res.original_bits - res.huffman_bits)
              << " bits  (" << std::fixed << std::setprecision(1) << ratio * 100 << "%)" << RESET << "\n"
              << "  Compression bar  : [" << GREEN << bar(ratio) << RESET << "]\n\n";

    // Sort codes by length (shortest = most frequent)
    std::vector<std::pair<int,std::string>> sorted_codes(res.codes.begin(), res.codes.end());
    std::sort(sorted_codes.begin(), sorted_codes.end(),
              [](const auto& a, const auto& b){ return a.second.size() < b.second.size(); });

    std::cout << "  Top 8 Huffman codes:\n";
    int shown = 0;
    for (const auto& [sym, code] : sorted_codes) {
        if (shown++ >= 8) break;
        char display = (sym >= 32 && sym < 127) ? static_cast<char>(sym) : '?';
        std::cout << "    0x" << std::hex << std::setw(2) << std::setfill('0') << sym
                  << std::dec << std::setfill(' ')
                  << " '" << display << "'  →  "
                  << CYAN << code << RESET
                  << "  (" << code.size() << " bit" << (code.size()!=1?"s":"") << ")\n";
    }
    std::cout << "\n";
}
