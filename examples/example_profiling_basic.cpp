/**
 * @file example_profiling_basic.cpp
 * @brief Comprehensive example of native, Kineto, and ITT profiling.
 *
 * This example shows:
 * - Native profiler with hierarchical CPU profiling
 * - Kineto profiler for GPU-related CPU operations
 * - ITT profiler for Intel VTune integration
 * - Combined profiling with multiple systems
 * - Graceful degradation when profilers are unavailable
 * - Best practices for profiling instrumentation
 */

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <exception>
#include <iostream>
#include <random>
#include <vector>

#include "profiler.h"

namespace profiler::examples
{
using profiler::profiler_options;
using profiler::profiler_session;

// ============================================================================
// Helper Functions - Computational Workloads
// ============================================================================

/**
 * @brief Matrix multiplication with profiling instrumentation.
 */
std::vector<std::vector<double>> matrix_multiply(
    const std::vector<std::vector<double>>& a, const std::vector<std::vector<double>>& b)
{
    PROFILER_PROFILE_SCOPE("matrix_multiply");

    const size_t rows_a = a.size();
    const size_t cols_a = a[0].size();
    const size_t cols_b = b[0].size();

    std::vector<std::vector<double>> result(rows_a, std::vector<double>(cols_b, 0.0));

    {
        PROFILER_PROFILE_SCOPE("matrix_multiply_computation");

        for (size_t i = 0; i < rows_a; ++i)
        {
            for (size_t j = 0; j < cols_b; ++j)
            {
                for (size_t k = 0; k < cols_a; ++k)
                {
                    result[i][j] += a[i][k] * b[k][j];
                }
            }
        }
    }

    return result;
}

/**
 * @brief Generate a random matrix for testing.
 */
std::vector<std::vector<double>> generate_matrix(size_t rows, size_t cols)
{
    PROFILER_PROFILE_SCOPE("generate_matrix");

    std::vector<std::vector<double>> matrix(rows, std::vector<double>(cols));

    std::random_device                     rd;
    std::mt19937                           gen(rd());
    std::uniform_real_distribution<double> dis(0.0, 1.0);

    for (size_t i = 0; i < rows; ++i)
    {
        for (size_t j = 0; j < cols; ++j)
        {
            matrix[i][j] = dis(gen);
        }
    }

    return matrix;
}

/**
 * @brief Sorting algorithm with profiling.
 */
void merge_sort(std::vector<double>& arr, size_t left, size_t right)
{
    PROFILER_PROFILE_SCOPE("merge_sort");

    if (left >= right)
    {
        return;
    }

    size_t mid = left + (right - left) / 2;

    merge_sort(arr, left, mid);
    merge_sort(arr, mid + 1, right);

    // Merge step
    std::vector<double> temp(right - left + 1);
    size_t              i = left, j = mid + 1, k = 0;

    while (i <= mid && j <= right)
    {
        if (arr[i] <= arr[j])
        {
            temp[k++] = arr[i++];
        }
        else
        {
            temp[k++] = arr[j++];
        }
    }

    while (i <= mid)
    {
        temp[k++] = arr[i++];
    }
    while (j <= right)
    {
        temp[k++] = arr[j++];
    }

    for (size_t idx = 0; idx < temp.size(); ++idx)
    {
        arr[left + idx] = temp[idx];
    }
}

// ============================================================================
// Example 1: Native Profiler
// ============================================================================

/**
 * @brief Demonstrates the native profiler with hierarchical CPU profiling.
 *
 * The native profiler provides:
 * - Hierarchical scope tracking with PROFILER_PROFILE_SCOPE()
 * - Chrome Trace JSON export for visualization
 * - Full drill-down capability in Chrome DevTools and Perfetto UI
 */
void example_native_profiler()
{
    std::cout << "\n=== Example 1: Native Profiler ===\n";

    // Configure profiler options
    profiler_options opts;
    opts.enable_timing_               = true;   // Enable timing measurements
    opts.enable_memory_tracking_      = false;  // Disable memory tracking for this example
    opts.enable_statistical_analysis_ = false;  // Disable statistics
    opts.output_format_               = profiler_options::output_format_enum::JSON;

    // Create and start profiler session
    profiler_session session(opts);
    session.start();

    std::cout << "✓ Native profiler started\n";

    // Profile matrix operations
    {
        PROFILER_PROFILE_SCOPE("matrix_operations");

        const size_t matrix_size = 100;
        auto         matrix_a    = generate_matrix(matrix_size, matrix_size);
        auto         matrix_b    = generate_matrix(matrix_size, matrix_size);

        auto result = matrix_multiply(matrix_a, matrix_b);

        std::cout << "  Matrix multiplication completed (" << matrix_size << "x" << matrix_size
                  << ")\n";
    }

    // Profile sorting operations
    {
        PROFILER_PROFILE_SCOPE("sorting_operations");

        const size_t        array_size = 10000;
        std::vector<double> test_data(array_size);

        std::random_device                     rd;
        std::mt19937                           gen(rd());
        std::uniform_real_distribution<double> dis(0.0, 1000.0);

        for (size_t i = 0; i < array_size; ++i)
        {
            test_data[i] = dis(gen);
        }

        merge_sort(test_data, 0, test_data.size() - 1);

        std::cout << "  Sorting completed (" << array_size << " elements)\n";
    }

    // Stop profiling
    session.stop();

    // Export Chrome Trace JSON
    std::string const output_file = "native_profile.json";
    session.write_chrome_trace(output_file);

    std::cout << "✓ Native profiler stopped\n";
    std::cout << "✓ Trace saved to: " << output_file << '\n';
    std::cout << "\nVisualization:\n";
    std::cout << "  1. Chrome DevTools: chrome://tracing\n";
    std::cout << "  2. Perfetto UI: https://ui.perfetto.dev\n";
}

// ============================================================================
// Example 2: Kineto Profiler
// ============================================================================

#if PROFILER_HAS_KINETO

/**
 * @brief Demonstrates Kineto profiler combined with the native profiler.
 *
 * Kineto captures GPU-related CPU operations. For hierarchical CPU profiling,
 * we combine it with the native profiler.
 */
void example_kineto_profiler()
{
    std::cout << "\n=== Example 2: Kineto Profiler ===\n";

    profiler::capture_config config;
    config.backend    = profiler::capture_backend::kineto;
    config.activities = {profiler::activity::cpu};
    profiler::capture cap(config);
    if (!cap.prepare() || !cap.start())
    {
        std::cout << "✗ Kineto capture did not start\n";
        return;
    }

    std::cout << "✓ Kineto profiler started\n";

    {
        PROFILER_RECORD_USER_SCOPE("kineto_workload");

        const size_t matrix_size = 80;
        auto         matrix_a    = generate_matrix(matrix_size, matrix_size);
        auto         matrix_b    = generate_matrix(matrix_size, matrix_size);

        auto result = matrix_multiply(matrix_a, matrix_b);
        (void)result;

        std::cout << "  Workload completed\n";
    }

    auto              kineto_result = cap.stop();
    std::string const kineto_file   = "kineto_only_trace.json";
    if (kineto_result && kineto_result->save(kineto_file))
    {
        std::cout << "✓ Kineto trace saved to: " << kineto_file << '\n';
    }
    else
    {
        std::cout << "✗ Kineto produced no result\n";
    }
}

#endif  // PROFILER_HAS_KINETO

// ============================================================================
// Example 3: ITT Profiler
// ============================================================================

#if PROFILER_HAS_ITT

/**
 * @brief Demonstrates ITT profiler combined with the native profiler.
 *
 * ITT provides annotations for Intel VTune Profiler. We combine it with
 * the native profiler for JSON export and graceful degradation.
 */
void example_itt_profiler()
{
    std::cout << "\n=== Example 3: ITT Profiler ===\n";

    profiler::capture_config cap_config;
    cap_config.backend    = profiler::capture_backend::itt;
    cap_config.activities = {profiler::activity::cpu};
    profiler::capture cap(cap_config);
    const bool        itt_started = cap.start();
    if (!itt_started)
    {
        std::cout << "✗ ITT capture did not start\n";
        std::cout << "  Falling back to the native profiler only\n";
    }
    else
    {
        std::cout << "✓ ITT profiler started\n";
    }

    // Start the native profiler for JSON export
    profiler_options opts;
    opts.enable_timing_ = true;
    opts.output_format_ = profiler_options::output_format_enum::JSON;

    profiler_session session(opts);
    session.start();

    std::cout << "✓ Profiling started\n";

    // Profile with both ITT and the native profiler
    {
        PROFILER_RECORD_USER_SCOPE("itt_workload");
        PROFILER_PROFILE_SCOPE("itt_workload");

        const size_t matrix_size = 60;
        auto         matrix_a    = generate_matrix(matrix_size, matrix_size);
        auto         matrix_b    = generate_matrix(matrix_size, matrix_size);

        {
            PROFILER_RECORD_FUNCTION("matrix_computation");
            PROFILER_PROFILE_SCOPE("matrix_computation");

            auto result = matrix_multiply(matrix_a, matrix_b);
            (void)result;
        }

        std::cout << "  Workload completed\n";
    }

    // Stop profiling
    session.stop();
    if (itt_started)
    {
        (void)cap.stop();
    }

    // Export native trace
    std::string const output_file = "itt_trace.json";
    session.write_chrome_trace(output_file);

    std::cout << "✓ Profiling stopped\n";
    std::cout << "✓ Native trace saved to: " << output_file << '\n';

    if (itt_started)
    {
        std::cout << "\nVTune Integration:\n";
        std::cout << "  Run with VTune: vtune -collect hotspots -app ./example_profiling_basic\n";
        std::cout << "  View results: vtune-gui\n";
    }
}

#endif  // PROFILER_HAS_ITT

}  // namespace profiler::examples

// ============================================================================
// Main Function
// ============================================================================

int main()
try
{
    std::cout << "============================================\n";
    std::cout << "Profiler examples\n";
    std::cout << "============================================\n";

    // Example 1: Native Profiler
    profiler::examples::example_native_profiler();

#if PROFILER_HAS_KINETO
    // Example 2: Kineto Profiler
    profiler::examples::example_kineto_profiler();
#else
    std::cout << "\n=== Example 2: Kineto Profiler ===\n";
    std::cout << "✗ Kineto not available (PROFILER_HAS_KINETO=0)\n";
#endif

#if PROFILER_HAS_ITT
    // Example 3: ITT Profiler
    profiler::examples::example_itt_profiler();
#else
    std::cout << "\n=== Example 3: ITT Profiler ===\n";
    std::cout << "✗ ITT not available (PROFILER_HAS_ITT=0)\n";
#endif

    std::cout << "\n============================================\n";
    std::cout << "All examples completed!\n";
    std::cout << "============================================\n";

    return 0;
}
catch (const std::exception& error)
{
    std::fprintf(stderr, "example_profiling_basic: %s\n", error.what());
    return 1;
}
