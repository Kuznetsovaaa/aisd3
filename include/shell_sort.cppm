module;

#include <cstddef>
#include <vector>

export module shell_sort;

import stats;

// Сортировка Шелла. Возвращает статистику сравнений и копирований.
export template <typename T>
stats shell_sort(std::vector<T>& arr) {
    stats s;
    const std::size_t n = arr.size();
    if (n < 2) {
        return s;
    }

    for (std::size_t gap = n / 2; gap > 0; gap /= 2) {
        for (std::size_t i = gap; i < n; ++i) {
            T key = arr[i];
            ++s.copy_count;

            std::size_t j = i;
            while (j >= gap) {
                ++s.comparison_count;
                if (arr[j - gap] > key) {
                    arr[j] = arr[j - gap];
                    ++s.copy_count;
                    j -= gap;
                }
                else {
                    break;
                }
            }
            arr[j] = key;
            ++s.copy_count;
        }
    }
    return s;
}