#include <cstddef>
#include <fstream>
#include <iostream>
#include <random>
#include <vector>

import stats;
import linked_list;
import bubble_sort_list;
import shell_sort;
import heap_sort;

std::vector<int> generate_random_vector(std::size_t size, std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(-1000000, 1000000);
    std::vector<int> v(size);
    for (std::size_t i = 0; i < size; ++i) {
        v[i] = dist(rng);
    }
    return v;
}

std::vector<int> generate_sorted_vector(std::size_t size) {
    std::vector<int> v(size);
    for (std::size_t i = 0; i < size; ++i) {
        v[i] = static_cast<int>(i);
    }
    return v;
}

std::vector<int> generate_reverse_sorted_vector(std::size_t size) {
    std::vector<int> v(size);
    for (std::size_t i = 0; i < size; ++i) {
        v[i] = static_cast<int>(size - 1 - i);
    }
    return v;
}

void benchmark_one_size(std::size_t n, std::ofstream& out) {
    std::mt19937 rng(42);

    const int trials = 100;
    double avg_shell_cmp = 0.0;
    double avg_shell_copy = 0.0;
    double avg_heap_cmp = 0.0;
    double avg_heap_copy = 0.0;
    double avg_bubble_cmp = 0.0;
    double avg_bubble_copy = 0.0;

    for (int t = 0; t < trials; ++t) {
        std::vector<int> base = generate_random_vector(n, rng);

        std::vector<int> v1 = base;
        stats ss = shell_sort(v1);
        avg_shell_cmp += static_cast<double>(ss.comparison_count);
        avg_shell_copy += static_cast<double>(ss.copy_count);

        std::vector<int> v2 = base;
        stats sh = heap_sort(v2);
        avg_heap_cmp += static_cast<double>(sh.comparison_count);
        avg_heap_copy += static_cast<double>(sh.copy_count);

        if (n <= 3000) {
            LinkedList<int> list;
            for (int x : base) {
                list.push_tail(x);
            }
            stats sb = bubble_sort_list(list);
            avg_bubble_cmp += static_cast<double>(sb.comparison_count);
            avg_bubble_copy += static_cast<double>(sb.copy_count);
        }
    }

    avg_shell_cmp /= trials;
    avg_shell_copy /= trials;
    avg_heap_cmp /= trials;
    avg_heap_copy /= trials;
    avg_bubble_cmp /= trials;
    avg_bubble_copy /= trials;

    out << n << ",random,shell," << avg_shell_cmp << ',' << avg_shell_copy << '\n';
    out << n << ",random,heap," << avg_heap_cmp << ',' << avg_heap_copy << '\n';
    if (n <= 3000) {
        out << n << ",random,bubble," << avg_bubble_cmp << ',' << avg_bubble_copy << '\n';
    }

    {
        std::vector<int> v = generate_sorted_vector(n);
        stats s1 = shell_sort(v);
        out << n << ",sorted,shell," << s1.comparison_count << ',' << s1.copy_count << '\n';

        std::vector<int> v2 = generate_sorted_vector(n);
        stats s2 = heap_sort(v2);
        out << n << ",sorted,heap," << s2.comparison_count << ',' << s2.copy_count << '\n';

        if (n <= 3000) {
            LinkedList<int> list;
            std::vector<int> data = generate_sorted_vector(n);
            for (int x : data) {
                list.push_tail(x);
            }
            stats s3 = bubble_sort_list(list);
            out << n << ",sorted,bubble," << s3.comparison_count << ',' << s3.copy_count << '\n';
        }
    }

    {
        std::vector<int> v = generate_reverse_sorted_vector(n);
        stats s1 = shell_sort(v);
        out << n << ",reversed,shell," << s1.comparison_count << ',' << s1.copy_count << '\n';

        std::vector<int> v2 = generate_reverse_sorted_vector(n);
        stats s2 = heap_sort(v2);
        out << n << ",reversed,heap," << s2.comparison_count << ',' << s2.copy_count << '\n';

        if (n <= 3000) {
            LinkedList<int> list;
            std::vector<int> data = generate_reverse_sorted_vector(n);
            for (int x : data) {
                list.push_tail(x);
            }
            stats s3 = bubble_sort_list(list);
            out << n << ",reversed,bubble," << s3.comparison_count << ',' << s3.copy_count << '\n';
        }
    }
}

void run_benchmark() {
    std::ofstream out("results.csv");
    out << "size,case,algorithm,comparisons,copies\n";

    const std::vector<std::size_t> sizes = {
        1000, 2000, 3000, 4000, 5000,
        6000, 7000, 8000, 9000, 10000,
        25000, 50000
    };

    for (std::size_t n : sizes) {
        benchmark_one_size(n, out);
        std::cout << "done size=" << n << '\n';
    }
    out.close();
}

int main() {
    std::cout << "Lab 3: sorting benchmark\n";
    run_benchmark();
    std::cout << "Benchmark finished. See results.csv\n";
    return 0;
}