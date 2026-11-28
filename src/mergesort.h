#ifndef MERGESORT_H
#define MERGESORT_H

#include <vector>
#include <cstdint>

template <typename T, typename Compare>
void mergeSortHelper(std::vector<T>& songs, std::vector<T>& temp,
                     int low, int high,
                     Compare compare, std::uint64_t& comparisons) {

    if (low >= high) {
        return;
    }

    int mid = low + (high - low) / 2;

    // sort each half
    mergeSortHelper(songs, temp, low, mid, compare, comparisons);
    mergeSortHelper(songs, temp, mid + 1, high, compare, comparisons);

    // merge the two sorted halves into temp
    int left = low;
    int right = mid + 1;
    int k = low;

    while (left <= mid && right <= high) {
        comparisons++;

        // only take from the right half if it is strictly smaller,
        // so equal values keep their original order
        if (compare(songs[right], songs[left])) {
            temp[k] = songs[right];
            right++;
        }
        else {
            temp[k] = songs[left];
            left++;
        }
        k++;
    }

    // copy whatever is left over
    while (left <= mid) {
        temp[k] = songs[left];
        left++;
        k++;
    }

    while (right <= high) {
        temp[k] = songs[right];
        right++;
        k++;
    }

    // copy the merged section back
    for (int i = low; i <= high; i++) {
        songs[i] = temp[i];
    }
}

template <typename T, typename Compare>
std::uint64_t mergeSort(std::vector<T>& songs, Compare compare) {

    std::uint64_t comparisons = 0;

    if (!songs.empty()) {
        std::vector<T> temp = songs;
        mergeSortHelper(songs, temp, 0, static_cast<int>(songs.size()) - 1,
                        compare, comparisons);
    }

    return comparisons;
}

#endif
