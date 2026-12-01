#include <iostream>
#include <utility>

constexpr int THRESHOLD = 64;

template<typename T, typename Compare>
void insertionSort(T *first, T *last, Compare comp){
    if (last - first <= 1) return;

    for (T* i = first + 1; i < last; ++i) {
        T key = std::move(*i);
        T* j = i;

        while (j > first && comp(key, *(j - 1))) {
            *j = std::move(*(j - 1));
            --j;
        }
        *j = std::move(key);
    }
}

template<typename T, typename Compare>
T* medianOfThree(T *first, T *last, Compare comp){
    if (last - first <= 1) return first;
    T* mid = first + (last - first) / 2;

    if (comp(*first, *mid)) {
        if (comp(*mid, *last)) return mid;
        if (comp(*first, *last)) return last;
        return first;
    } else {
        if (comp(*first, *last)) return first;
        if (comp(*mid, *last)) return last;
        return mid;
    }
}

template<typename T, typename Compare>
T* partition(T *first, T *last, Compare comp){
    last--;
    T pivot = *medianOfThree(first, last, comp);

    while (true) {
        while (comp(*first, pivot)) ++first;
        while (comp(pivot, *last)) --last;

        if (first >= last) break;

        std::swap(*first, *last);
        ++first;
        --last;
    }
    return last + 1;
}



template<typename T, typename Compare>
void sort(T *first, T *last, Compare comp){
    while (last - first > 1) {
        if (last - first <= THRESHOLD) {
            insertionSort(first, last, comp);
            return;
        }

        auto p = partition(first, last, comp);
        auto left_len  = p - first;
        auto right_len = last - p;
        if (left_len < right_len) {
            sort(first, p, comp);
            first = p;
        } else {
            sort(p, last, comp);
            last = p;
        }
    }

}

template<typename T, typename Compare, int THRESHOLD_TEST>
void testSort(T *first, T *last, Compare comp){
    while (last - first > 1) {
        if (last - first <= THRESHOLD_TEST) {
            insertionSort(first, last, comp);
            return;
        }

        auto p = partition(first, last, comp);
        auto left_len  = p - first;
        auto right_len = last - p;
        if (left_len < right_len) {
            testSort<T, Compare, THRESHOLD_TEST>(first, p, comp);
            first = p;
        } else {
            testSort<T, Compare, THRESHOLD_TEST>(p, last, comp);
            last = p;
        }
    }

}