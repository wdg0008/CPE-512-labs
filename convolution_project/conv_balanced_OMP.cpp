/*!
 * \file conv_OMP_balanced.cpp
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \brief Load-balances parallelized convolution algorithm with OpenMP
 * \version 0.1
 * \date 2026-12-13
 * 
 * \copyright Copyright (c) 2026
 */

#include <cstdio>
#include <cstdlib>
#include <charconv>
#include <iostream>
#include <memory>
#include <optional>
#include <string_view>
#include <type_traits>
#include <vector>
#include <omp.h> // no longer degenerates to serial case without -fopenmp

#include "conv_compat.h"
#include "../ctimer_utils.h"

#define TEST_LEN 2048

/*!
 * \brief Parse a nonnegative integer length from an input string
 * 
 * \param text Input string to parse
 * \return std::optional<size_t> Optional parsed length
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-11-22
 */
std::optional<size_t> parse_length(const std::string_view text)
{
    if (text.empty())
    {
        return std::nullopt;
    }

    size_t value = 0;
    const auto [end, error] = std::from_chars(
        text.data(), text.data() + text.size(), value, 10);
    if (error != std::errc{} || end != text.data() + text.size() ||
        value == 0)
    {
        return std::nullopt;
    }

    return value;
}

/*!
 * \brief Swap out based on requirements for precision
 */
using bounds_t = long double;

/*!
 * \brief Computes the total convolution workload prior to index k
 * 
 * \param k Index to check
 * \param m Length of input sequence to convolve
 * \param n Length of filter sequence to convolve
 * \return bounds_t Total workload prior to index k
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-13
 */
bounds_t prefix_work(
    const size_t k,
    const size_t m,
    const size_t n)
{
    const size_t a = (m < n) ? m : n; // min
    const size_t b = (m > n) ? m : n; // max
    const size_t len = m + n - 1;

    if (k <= a)
    {
        return static_cast<bounds_t>(k) * (k + 1) / 2;
    }
    else if (k <= b)
    {
        return static_cast<bounds_t>(a) * k
             - static_cast<bounds_t>(a) * (a - 1) / 2;
    }
    else
    {
        const size_t q = len - k;

        return static_cast<bounds_t>(m) * n
             - static_cast<bounds_t>(q) * (q + 1) / 2;
    }
}

/*!
 * \brief Perform a binary search to inverse lookup the ideal thread boundaries
 * \remarks This is used to get as close as possible to the ideal workload distribution
 * 
 * \param target workload (should be no more than total)
 * \param m Length of input sequence to convolve
 * \param n Length of filter sequence to convolve
 * \return size_t Optimal array partitioning index for balancing workload
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-13
 */
size_t find_boundary(
    const bounds_t target,
    const size_t m,
    const size_t n)
{
    size_t lo = 0;
    size_t hi = m + n - 1;

    while (lo < hi)
    {
        const size_t mid = lo + (hi - lo) / 2;

        if (prefix_work(mid, m, n) < target)
            lo = mid + 1;
        else
            hi = mid;
    }

    return lo;
}

template<typename T> requires std::is_arithmetic_v<T>
int convolve(
    const T * RESTRICT x, const size_t xlen,
    const T * RESTRICT h, const size_t hlen,
    T * RESTRICT y, const size_t ylen)
{
    // validate sizes of arrays
    if (xlen == 0 || hlen == 0 || xlen > SIZE_MAX - hlen + 1 ||
        ylen < xlen + hlen - 1)
    {
        return EXIT_FAILURE;
    }

    const size_t ny = xlen + hlen - 1;
    const bounds_t total_work = static_cast<bounds_t>(xlen) * hlen;
    std::vector<size_t> boundaries;

    #pragma omp parallel
    {
        #pragma omp single
        { // boundaries must be computed first, but there's only a few
            const size_t nth = omp_get_num_threads();
            boundaries.resize(nth+1); // partition indices for each thread

            for (size_t t = 0; t <= nth; t++) {
                const bounds_t target = total_work * t / nth;
                boundaries[t] = find_boundary(target, xlen, hlen);
            }
            boundaries[nth] = ny;
        } // implicit barrier

        const size_t tid = omp_get_thread_num();
        const size_t begin = boundaries[tid];
        const size_t end = boundaries[tid+1];

        // do NOT use #pragma omp here because explicitly balancing load
        for (size_t r = begin; r < end; r++)
        {
            // max(0, r - hlen + 1); // but check to avoid unsigned underflow
            const size_t lo = (r >= hlen) ? r - hlen + 1 : 0;
            // min(xlen-1, r); // but check to avoid unsigned underflow
            const size_t hi = (r < xlen) ? r : (xlen - 1);
            
            T sum = 0.0;
            for (size_t i = lo; i <= hi; i++) {
                sum += x[i] * h[r-i];
            }
            
            y[r] = sum;
        }
    }
    return EXIT_SUCCESS;
}

/*!
 * \brief Prints the contents of an array for debugging
 * 
 * \tparam T Type of the array elements
 * \param arr Array to print
 * \param len Length of the array
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-12-13
 */
template <typename T>
void print_arr(const T* arr, const size_t len)
{
    std::cout << "{ ";
    for (size_t i = 0; i < len-1; i++)
    {
        std::cout << arr[i] << ", ";
    }
    std::cout << arr[len-1] << " }\n";
}

/*!
 * \brief Performs convolution on two identical arrays of ones for benchmarking
 * 
 * \param argc Argument count
 * \param argv Argument strings
 * \return int Error code or success indicator
 * \author William D. Goins V ("Quin") (116991920+wdg0008@users.noreply.github.com)
 * \date 2026-11-22
 */
int main(int argc, char* argv[])
{
    size_t test_len = TEST_LEN;
    if (argc >= 2)
    {
        const auto parsed_len = parse_length(argv[1]);
        if (!parsed_len || *parsed_len > SIZE_MAX / sizeof(double))
        {
            std::cerr << "Invalid input length: " << argv[1] << '\n';
            return EXIT_FAILURE;
        }
        test_len = *parsed_len;
    }

    if (test_len > SIZE_MAX / 2 + 1)
    {
        std::cerr << "Input length is too large: " << argv[1] << '\n';
        return EXIT_FAILURE;
    }

    size_t conv_len = 2 * test_len - 1;
    if (conv_len > SIZE_MAX / sizeof(double))
    {
        std::cerr << "Convolution output length is too large.\n";
        return EXIT_FAILURE;
    }

    bool do_print = true;
    bool is_outptut_csv = false;
    if (argc >= 3)
    {
        if (argv[2][0] == 'S')
        {
            do_print = false;
        }
        else if (argv[2][0] == 'C')
        {
            do_print = false;
            is_outptut_csv = true;
        }
    }

    std::unique_ptr<double[]> x;
    std::unique_ptr<double[]> y;

    try
    {
        x = std::make_unique<double[]>(test_len);
        y = std::make_unique<double[]>(conv_len);
    }
    catch (const std::bad_alloc& e)
    {
        std::cout << "Memory allocation failed: " << e.what() << '\n';
        return EXIT_FAILURE;
    }

    for (size_t i = 0; i < test_len; i++)
    {
        x[i] = 1;
    }

    if (do_print)
        print_arr(x.get(), test_len);

    TIMER_START;
    convolve(x.get(), test_len, x.get(), test_len, y.get(), conv_len);
    TIMER_STOP;

    if (do_print)
        print_arr(y.get(), conv_len);

    if (!is_outptut_csv)
        std::cout << "Time elapsed (seconds): ";
    std::cout << TIMER_ELAPSED << '\n';

    return EXIT_SUCCESS;
}