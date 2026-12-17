module;

#include <cstddef>
#include <utility>
#include <vector>

export module heap_sort;

import stats;

template <typename T>
void sift_down(std::vector<T>& arr, std::size_t root, std::size_t size, stats& s) {
    while (true) {
        std::size_t left = 2 * root + 1;
        std::size_t right = 2 * root + 2;
        std::size_t largest = root;

        if (left < size) {
            ++s.comparison_count;
            if (arr[left] > arr[largest]) {
                largest = left;
            }
        }
        if (right < size) {
            ++s.comparison_count;
            if (arr[right] > arr[largest]) {
                largest = right;
            }
        }
        if (largest == root) {
            break;
        }
        std::swap(arr[root], arr[largest]);
        s.copy_count += 3;
        root = largest;
    }
}

export template <typename T>
stats heap_sort(std::vector<T>& arr) {
    stats s;
    const std::size_t n = arr.size();
    if (n < 2) {
        return s;
    }

    for (std::size_t i = n / 2; i > 0; --i) {
        sift_down(arr, i - 1, n, s);
    }

    for (std::size_t end = n; end > 1; --end) {
        std::swap(arr[0], arr[end - 1]);
        s.copy_count += 3;
        sift_down(arr, 0, end - 1, s);
    }
    return s;
}