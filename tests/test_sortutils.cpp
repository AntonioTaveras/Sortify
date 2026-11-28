
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include "../src/mergesort.h"
#include "../src/quicksort.h"
#include "../src/sortutils.h"

using namespace std;

struct TestSong {
    string name;
    int popularity;
};

bool byPopularity(const TestSong& a, const TestSong& b) {
    return a.popularity > b.popularity;
}

bool check(string name, bool passed) {
    cout << name << ": " << (passed ? "PASS" : "FAIL") << endl;
    return passed;
}

int main() {

    int passed = 0;
    int total = 0;

    // lots of repeated popularity values, like the real dataset
    mt19937 generator(7);
    uniform_int_distribution<int> distribution(0, 100);

    vector<TestSong> songs;
    for (int i = 0; i < 114000; i++) {
        songs.push_back({"Song " + to_string(i), distribution(generator)});
    }

    vector<TestSong> randomInput = shuffledCopy(songs);
    vector<TestSong> sortedInput = sortedCopy(songs, byPopularity);
    vector<TestSong> reverseInput = reverseSortedCopy(songs, byPopularity);

    passed += check("random input is not already sorted",
        !is_sorted(randomInput.begin(), randomInput.end(), byPopularity));
    total++;

    passed += check("sorted input is sorted",
        is_sorted(sortedInput.begin(), sortedInput.end(), byPopularity));
    total++;

    passed += check("reverse input is the opposite order",
        is_sorted(reverseInput.rbegin(), reverseInput.rend(), byPopularity)
        && !is_sorted(reverseInput.begin(), reverseInput.end(), byPopularity));
    total++;

    passed += check("input orders keep all the songs",
        randomInput.size() == songs.size() &&
        sortedInput.size() == songs.size() &&
        reverseInput.size() == songs.size());
    total++;

    // run both algorithms on every input order and check they match
    vector<vector<TestSong>*> inputs = {&randomInput, &sortedInput, &reverseInput};
    vector<string> names = {"random", "sorted", "reverse"};

    for (int i = 0; i < 3; i++) {
        vector<TestSong> forMerge = *inputs[i];
        vector<TestSong> forQuick = *inputs[i];

        mergeSort(forMerge, byPopularity);
        quickSort(forQuick, byPopularity);

        passed += check("merge and quick match on " + names[i] + " input",
            sameOrder(forMerge, forQuick, byPopularity) &&
            is_sorted(forMerge.begin(), forMerge.end(), byPopularity));
        total++;
    }

    // sameOrder should catch lists that are different
    vector<TestSong> a = {{"A", 90}, {"B", 80}, {"C", 70}};
    vector<TestSong> b = {{"A", 90}, {"C", 70}, {"B", 80}};
    vector<TestSong> c = {{"A", 90}, {"B", 80}};
    vector<TestSong> tiedOne = {{"A", 80}, {"B", 80}};
    vector<TestSong> tiedTwo = {{"B", 80}, {"A", 80}};

    passed += check("sameOrder catches a different order",
        !sameOrder(a, b, byPopularity));
    total++;

    passed += check("sameOrder catches a different size",
        !sameOrder(a, c, byPopularity));
    total++;

    passed += check("sameOrder allows ties in a different order",
        sameOrder(tiedOne, tiedTwo, byPopularity));
    total++;

    cout << "\nTests passed: " << passed
         << "/" << total << endl;

    return passed == total ? 0 : 1;
}
