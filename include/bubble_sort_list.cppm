module;

#include <cstddef>

export module bubble_sort_list;

import stats;
import linked_list;

export template <typename T>
stats bubble_sort_list(LinkedList<T>& list) {
    stats s;
    if (list.get_size() < 2) {
        return s;
    }

    bool swapped = true;
    while (swapped) {
        swapped = false;
        Node<T>* current = list.get_head();
        while (current != nullptr && current->next != nullptr) {
            ++s.comparison_count;
            if (current->next->data < current->data) {
                s.copy_count += 3;
                T temp = current->data;
                current->data = current->next->data;
                current->next->data = temp;
                swapped = true;
            }
            current = current->next;
        }
    }
    return s;
}