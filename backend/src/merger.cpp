#include "merger.hpp"
#include <queue>

std::size_t naive_merge_cost(const std::vector<LogFile>& files) {
    if (files.size() < 2) return 0;
    std::size_t cost = 0, running = files[0].size_bytes;
    for (std::size_t i = 1; i < files.size(); ++i) {
        cost    += running + files[i].size_bytes;
        running += files[i].size_bytes;
    }
    return cost;
}

MergeResult optimal_merge(const std::vector<LogFile>& files) {
    using Pair = std::pair<std::size_t, std::shared_ptr<MergeNode>>;
    auto cmp = [](const Pair& a, const Pair& b){ return a.first > b.first; };
    std::priority_queue<Pair, std::vector<Pair>, decltype(cmp)> heap(cmp);

    for (const auto& f : files)
        heap.push({ f.size_bytes,
                    std::make_shared<MergeNode>(f.size_bytes, f.name) });

    std::size_t total_cost = 0;
    std::vector<MergeStep> steps;

    while (heap.size() > 1) {
        auto [cost_a, node_a] = heap.top(); heap.pop();
        auto [cost_b, node_b] = heap.top(); heap.pop();

        std::size_t merged_cost = cost_a + cost_b;
        total_cost += merged_cost;

        auto merged = std::make_shared<MergeNode>(
            merged_cost,
            "(" + node_a->label + "+" + node_b->label + ")",
            node_a, node_b
        );
        steps.push_back({ node_a, node_b, merged });
        heap.push({ merged_cost, merged });
    }

    auto root = heap.top().second;
    std::size_t naive = naive_merge_cost(files);

    MergeResult result;
    result.root         = root;
    result.optimal_cost = total_cost;
    result.naive_cost   = naive;
    result.steps        = std::move(steps);
    return result;
}
