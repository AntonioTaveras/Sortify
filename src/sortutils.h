#ifndef SORTUTILS_H
#define SORTUTILS_H

#include <vector>
#include <algorithm>
#include <random>

// Helpers for building the three input orders (random, sorted, reverse)
// and for checking that two sorted lists match.
// These work on any type, the same way mergeSort and quickSort do.

// random order (same seed every time so runs are repeatable)
template <typename T>
std::vector<T> shuffledCopy(std::vector<T> songs) {
    std::mt19937 generator(42);
    std::shuffle(songs.begin(), songs.end(), generator);
    return songs;
}

// already in the order the comparator wants
template <typename T, typename Compare>
std::vector<T> sortedCopy(std::vector<T> songs, Compare compare) {
    std::stable_sort(songs.begin(), songs.end(), compare);
    return songs;
}

// the exact opposite of the order the comparator wants
template <typename T, typename Compare>
std::vector<T> reverseSortedCopy(std::vector<T> songs, Compare compare) {
    std::stable_sort(songs.begin(), songs.end(), compare);
    std::reverse(songs.begin(), songs.end());
    return songs;
}

// true if both lists are in the same order.
// Two songs count as the same if neither one comes before the other,
// because Merge Sort and Quick Sort can order tied songs differently.
template <typename T, typename Compare>
bool sameOrder(const std::vector<T>& a, const std::vector<T>& b,
               Compare compare) {

    if (a.size() != b.size()) {
        return false;
    }

    for (std::size_t i = 0; i < a.size(); i++) {
        if (compare(a[i], b[i]) || compare(b[i], a[i])) {
            return false;
        }
    }

    return true;
}

#endif
