/**
 * @file main.cpp
 * @brief Implementation and empirical comparison of Maximum Subarray Algorithms.
 *
 * Implements two approaches for the Maximum Subarray Problem:
 * 1. Divide and Conquer: O(n log n) time, O(log n) auxiliary stack space.
 * 2. Kadane's Algorithm (Iterative): O(n) time, O(1) auxiliary space.
 *
 * Both algorithms return a SubarrayResult struct containing:
 * - max_sum: The maximum sum found.
 * - start_index: 0-based inclusive start index.
 * - end_index: 0-based inclusive end index.
 */

#include <iostream>
#include <vector>
#include <random>
#include <chrono>
#include <climits>
#include <iomanip>
#include <string>

struct SubarrayResult {
    long long max_sum;
    int start_index; // 0-based
    int end_index;   // 0-based
};

// ============================================================================
// 1. Divide and Conquer Algorithm - O(n log n)
// ============================================================================

/**
 * @brief Finds the maximum subarray crossing the midpoint.
 */
SubarrayResult maxCrossingSubarray(const std::vector<int>& arr, int left, int mid, int right) {
    long long left_sum = LLONG_MIN;
    long long current_sum = 0;
    int max_left = mid;

    for (int i = mid; i >= left; --i) {
        current_sum += arr[i];
        if (current_sum > left_sum) {
            left_sum = current_sum;
            max_left = i;
        }
    }

    long long right_sum = LLONG_MIN;
    current_sum = 0;
    int max_right = mid + 1;

    for (int j = mid + 1; j <= right; ++j) {
        current_sum += arr[j];
        if (current_sum > right_sum) {
            right_sum = current_sum;
            max_right = j;
        }
    }

    return {left_sum + right_sum, max_left, max_right};
}

/**
 * @brief Recursive helper for Divide and Conquer.
 */
SubarrayResult maxSubarrayDivideAndConquerRec(const std::vector<int>& arr, int left, int right) {
    if (left == right) {
        return {arr[left], left, right};
    }

    int mid = left + (right - left) / 2;

    SubarrayResult left_res = maxSubarrayDivideAndConquerRec(arr, left, mid);
    SubarrayResult right_res = maxSubarrayDivideAndConquerRec(arr, mid + 1, right);
    SubarrayResult cross_res = maxCrossingSubarray(arr, left, mid, right);

    if (left_res.max_sum >= right_res.max_sum && left_res.max_sum >= cross_res.max_sum) {
        return left_res;
    } else if (right_res.max_sum >= left_res.max_sum && right_res.max_sum >= cross_res.max_sum) {
        return right_res;
    } else {
        return cross_res;
    }
}

/**
 * @brief Wrapper for Divide and Conquer algorithm.
 */
SubarrayResult maxSubarrayDivideAndConquer(const std::vector<int>& arr) {
    if (arr.empty()) {
        return {0, -1, -1};
    }
    return maxSubarrayDivideAndConquerRec(arr, 0, static_cast<int>(arr.size()) - 1);
}

// ============================================================================
// 2. Kadane's Algorithm (Iterative) - O(n)
// ============================================================================

/**
 * @brief Linear-time algorithm tracking both max sum and subarray boundaries.
 */
SubarrayResult maxSubarrayKadane(const std::vector<int>& arr) {
    if (arr.empty()) {
        return {0, -1, -1};
    }

    long long max_sum = arr[0];
    long long current_sum = arr[0];
    int start_index = 0;
    int end_index = 0;
    int temp_start = 0;

    for (size_t i = 1; i < arr.size(); ++i) {
        // If current_sum is negative, starting fresh from arr[i] is better
        if (current_sum < 0) {
            current_sum = arr[i];
            temp_start = static_cast<int>(i);
        } else {
            current_sum += arr[i];
        }

        if (current_sum > max_sum) {
            max_sum = current_sum;
            start_index = temp_start;
            end_index = static_cast<int>(i);
        }
    }

    return {max_sum, start_index, end_index};
}

// ============================================================================
// Helper Functions for Printing, Edge Cases, and Benchmarking
// ============================================================================

void printResult(const std::string& label, const std::vector<int>& arr, const SubarrayResult& res) {
    std::cout << label << " | Max Sum: " << res.max_sum
              << " | Indices (1-based): [" << (res.start_index + 1) << ", " << (res.end_index + 1) << "]"
              << " | Indices (0-based): [" << res.start_index << ", " << res.end_index << "] | Subarray: { ";
    for (int i = res.start_index; i <= res.end_index; ++i) {
        std::cout << arr[i] << (i < res.end_index ? ", " : " ");
    }
    std::cout << "}\n";
}

void runEdgeCaseTests() {
    std::cout << "=== Mandatory Edge Case Tests ===\n\n";
    std::vector<std::pair<std::string, std::vector<int>>> test_cases = {
        {"All Negative", {-8, -3, -6, -2, -5, -4}},
        {"All Positive", {1, 2, 3, 4, 5}},
        {"All Zeros", {0, 0, 0, 0}},
        {"Single Element (Negative)", {-42}},
        {"Single Element (Positive)", {15}},
        {"Multiple Optimal Subarrays", {2, -1, 1, -5, 2, -5, 1, 1}},
        {"Standard Mixed Example", {-2, 1, -3, 4, -1, 2, 1, -5, 4}}
    };

    for (const auto& tc : test_cases) {
        std::cout << "Test: " << tc.first << "\nInput: { ";
        for (size_t i = 0; i < tc.second.size(); ++i) {
            std::cout << tc.second[i] << (i + 1 < tc.second.size() ? ", " : " ");
        }
        std::cout << "}\n";

        SubarrayResult dc_res = maxSubarrayDivideAndConquer(tc.second);
        SubarrayResult kadane_res = maxSubarrayKadane(tc.second);

        printResult("  Divide & Conquer", tc.second, dc_res);
        printResult("  Kadane          ", tc.second, kadane_res);
        std::cout << "\n";
    }
}

void runBenchmarks() {
    std::cout << "=== Empirical Benchmark (10 random arrays per size, range [-100, 100]) ===\n\n";
    std::vector<int> sizes = {100, 1000, 10000, 100000};
    const int num_arrays = 10;

    std::mt19937 rng(42); // Fixed seed for reproducibility
    std::uniform_int_distribution<int> dist(-100, 100);

    std::cout << std::left << std::setw(12) << "n"
              << std::setw(25) << "D&C Avg Time (us)"
              << std::setw(25) << "Kadane Avg Time (us)"
              << "Speedup (D&C / Kadane)\n";
    std::cout << std::string(80, '-') << "\n";

    for (int n : sizes) {
        double total_dc_us = 0.0;
        double total_kadane_us = 0.0;

        for (int t = 0; t < num_arrays; ++t) {
            std::vector<int> arr(n);
            for (int i = 0; i < n; ++i) {
                arr[i] = dist(rng);
            }

            // Measure Divide & Conquer
            auto start_dc = std::chrono::high_resolution_clock::now();
            volatile auto res_dc = maxSubarrayDivideAndConquer(arr);
            auto end_dc = std::chrono::high_resolution_clock::now();
            (void)res_dc;
            total_dc_us += std::chrono::duration<double, std::micro>(end_dc - start_dc).count();

            // Measure Kadane's Algorithm
            auto start_k = std::chrono::high_resolution_clock::now();
            volatile auto res_k = maxSubarrayKadane(arr);
            auto end_k = std::chrono::high_resolution_clock::now();
            (void)res_k;
            total_kadane_us += std::chrono::duration<double, std::micro>(end_k - start_k).count();
        }

        double avg_dc = total_dc_us / num_arrays;
        double avg_kadane = total_kadane_us / num_arrays;
        double speedup = (avg_kadane > 0) ? (avg_dc / avg_kadane) : 0.0;

        std::cout << std::left << std::setw(12) << n
                  << std::setw(25) << std::fixed << std::setprecision(2) << avg_dc
                  << std::setw(25) << std::fixed << std::setprecision(2) << avg_kadane
                  << std::fixed << std::setprecision(2) << speedup << "x\n";
    }
}

int main() {
    runEdgeCaseTests();
    runBenchmarks();
    return 0;
}
