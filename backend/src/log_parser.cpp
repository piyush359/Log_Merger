#include "log_parser.hpp"
#include <fstream>
#include <stdexcept>
#include <queue>
#include <filesystem>

namespace fs = std::filesystem;

// ─── Load file descriptor ─────────────────────────────────────────────────────
LogFile load_log_file(const std::string& path) {
    fs::path p(path);
    if (!fs::exists(p))
        throw std::runtime_error("File not found: " + path);

    return LogFile{
        path,
        p.filename().string(),
        static_cast<std::size_t>(fs::file_size(p))
    };
}

// ─── Read raw bytes ───────────────────────────────────────────────────────────
std::vector<uint8_t> read_bytes(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file)
        throw std::runtime_error("Cannot open: " + path);

    return std::vector<uint8_t>(
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    );
}

// ─── K-way sorted merge ───────────────────────────────────────────────────────
// Each file handle is kept open; a min-heap orders (line, file_index).
void kway_merge(const std::vector<LogFile>& files,
                const std::string& output_path) {

    using Entry = std::pair<std::string, std::size_t>;   // (line, file_index)
    auto cmp = [](const Entry& a, const Entry& b){ return a.first > b.first; };
    std::priority_queue<Entry, std::vector<Entry>, decltype(cmp)> heap(cmp);

    // Open all handles
    std::vector<std::ifstream> handles;
    handles.reserve(files.size());
    for (const auto& f : files) {
        handles.emplace_back(f.path);
        if (!handles.back())
            throw std::runtime_error("Cannot open: " + f.path);

        // Seed the heap with each file's first line
        std::string line;
        if (std::getline(handles.back(), line))
            heap.push({ line, handles.size() - 1 });
    }

    std::ofstream out(output_path);
    if (!out)
        throw std::runtime_error("Cannot write: " + output_path);

    while (!heap.empty()) {
        auto [line, idx] = heap.top(); heap.pop();
        out << line << '\n';

        std::string next;
        if (std::getline(handles[idx], next))
            heap.push({ next, idx });
    }
}
