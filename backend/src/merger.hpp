#pragma once
#include "models.hpp"
#include <vector>

// Compute the naïve left-to-right merge cost.
std::size_t naive_merge_cost(const std::vector<LogFile>& files);

// Run the optimal merge pattern algorithm.
// Uses a min-heap: always merge the two cheapest files first.
MergeResult optimal_merge(const std::vector<LogFile>& files);
