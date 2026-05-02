#include <algorithm>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include <sstream>
#include "models.hpp"
#include "log_parser.hpp"
#include "merger.hpp"
#include "huffman.hpp"
#include "reporter.hpp"

// ── Minimal JSON helpers ─────────────────────────────────────────────────────
static std::string jstr(const std::string& s) {
    std::string out = "\"";
    for (char c : s) {
        if      (c == '"')  out += "\\\"";
        else if (c == '\\') out += "\\\\";
        else if (c == '\n') out += "\\n";
        else                out += c;
    }
    return out + "\"";
}

static std::string json_node(const std::shared_ptr<MergeNode>& n) {
    if (!n) return "null";
    std::ostringstream o;
    o << "{\"label\":" << jstr(n->label)
      << ",\"cost\":"  << n->cost
      << ",\"left\":"  << json_node(n->left)
      << ",\"right\":" << json_node(n->right)
      << "}";
    return o.str();
}

static std::string build_json(const std::vector<LogFile>& files,
                               const MergeResult& mr,
                               const HuffResult& hr) {
    std::ostringstream j;
    j << "{\n";

    // files
    j << "  \"files\": [";
    for (std::size_t i = 0; i < files.size(); ++i) {
        if (i) j << ",";
        j << "{\"name\":" << jstr(files[i].name)
          << ",\"size\":" << files[i].size_bytes << "}";
    }
    j << "],\n";

    // merge
    j << "  \"merge\": {\n"
      << "    \"naive_cost\":"   << mr.naive_cost   << ",\n"
      << "    \"optimal_cost\":" << mr.optimal_cost << ",\n"
      << "    \"saved\":"        << (mr.naive_cost - mr.optimal_cost) << ",\n"
      << "    \"saved_pct\":"
         << (mr.naive_cost > 0
             ? (double)(mr.naive_cost - mr.optimal_cost) / mr.naive_cost * 100.0
             : 0.0)
      << ",\n"
      << "    \"tree\":"         << json_node(mr.root) << ",\n"
      << "    \"steps\": [";
    for (std::size_t i = 0; i < mr.steps.size(); ++i) {
        const auto& s = mr.steps[i];
        if (i) j << ",";
        j << "{\"a\":" << jstr(s.a->label)
          << ",\"a_cost\":" << s.a->cost
          << ",\"b\":" << jstr(s.b->label)
          << ",\"b_cost\":" << s.b->cost
          << ",\"merged_cost\":" << s.merged->cost << "}";
    }
    j << "]\n  },\n";

    // huffman
    j << "  \"huffman\": {\n"
      << "    \"original_bits\":" << hr.original_bits << ",\n"
      << "    \"huffman_bits\":"  << hr.huffman_bits  << ",\n"
      << "    \"saved_bits\":"    << (hr.original_bits - hr.huffman_bits) << ",\n"
      << "    \"saved_pct\":"
         << (hr.original_bits > 0
             ? (double)(hr.original_bits - hr.huffman_bits) / hr.original_bits * 100.0
             : 0.0)
      << ",\n"
      << "    \"codes\": [";

    // Sort codes by length for nice display
    std::vector<std::pair<int,std::string>> sorted_codes(hr.codes.begin(), hr.codes.end());
    std::sort(sorted_codes.begin(), sorted_codes.end(),
              [](const auto& a, const auto& b){ return a.second.size() < b.second.size(); });

    for (std::size_t i = 0; i < sorted_codes.size() && i < 20; ++i) {
        const auto& [sym, code] = sorted_codes[i];
        if (i) j << ",";
        char disp = (sym >= 32 && sym < 127) ? (char)sym : '?';
        std::string ds(1, disp);
        j << "{\"symbol\":" << sym
          << ",\"display\":" << jstr(ds)
          << ",\"code\":"    << jstr(code)
          << ",\"bits\":"    << code.size() << "}";
    }
    j << "]\n  }\n}";
    return j.str();
}

// ── Entry point ───────────────────────────────────────────────────────────────
int main(int argc, char* argv[]) {
    if (argc < 3) {
        std::cerr << "Usage: " << argv[0]
                  << " <log1> <log2> [...] -o <output> [--json]\n";
        return 1;
    }

    std::vector<std::string> input_paths;
    std::string output_path = "merged.log";
    bool json_mode = false;

    for (int i = 1; i < argc; ++i) {
        std::string a(argv[i]);
        if      (a == "-o" && i+1 < argc) output_path = argv[++i];
        else if (a == "--json")           json_mode = true;
        else                              input_paths.push_back(a);
    }

    if (input_paths.size() < 2) {
        std::cerr << "Need at least 2 input files.\n";
        return 1;
    }

    try {
        std::vector<LogFile> files;
        for (const auto& p : input_paths)
            files.push_back(load_log_file(p));

        MergeResult mr = optimal_merge(files);
        kway_merge(files, output_path);

        auto data = read_bytes(output_path);
        HuffResult hr = compress(data);

        if (json_mode) {
            std::cout << build_json(files, mr, hr) << std::endl;
        } else {
            print_merge_report(mr, files.size());
            print_huffman_report(hr);
        }
    } catch (const std::exception& e) {
        if (json_mode)
            std::cout << "{\"error\":" << jstr(e.what()) << "}" << std::endl;
        else
            std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
