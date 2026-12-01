#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <map>
#include <unordered_map>
#include <chrono>
#include <cstdint>
#include <cctype>

#include "song.h"
#include "mergesort.h"
#include "quicksort.h"
#include "sortutils.h"
using namespace std;

string sortBy = "Popularity"; // global for songCompare
string order = "Descending";

bool comparison(const Song& a, const Song& b, const string& sortBy, const string& order)
{   // decides whether song A should come before song B
	double valueA = 0;
	double valueB = 0;

	if (sortBy == "Popularity")
	{
		valueA = a.popularity;
		valueB = b.popularity;
	}

	else if (sortBy == "Danceability")
	{
		valueA = a.danceability;
		valueB = b.danceability;
	}

	else if (sortBy == "Energy")
	{
		valueA = a.energy;
		valueB = b.energy;
	}

	else if (sortBy == "Tempo")
	{
		valueA = a.tempo;
		valueB = b.tempo;
	}

	else if (sortBy == "Duration")
	{
		valueA = a.duration_ms;
		valueB = b.duration_ms;
	}

	if (order == "Ascending")
	{
		return valueA < valueB; // smaller values first
	}

	else
	{
		return valueA > valueB; // descending; larger values first
	}
}

bool songCompare(const Song& a, const Song& b)
{
	return comparison(a, b, sortBy, order);
}

vector<Song> buildInput(const vector<Song>& songs, string inputOrder)
{
	if (inputOrder == "Sorted")
	{
		return sortedCopy(songs, songCompare);
	}

	else if (inputOrder == "Reverse")
	{
		return reverseSortedCopy(songs, songCompare);
	}

	else
	{
		return shuffledCopy(songs);
	}
}

int main() {

	vector<Song> songs = loadSongs("data/dataset.csv");
	string inputOrder = "Random";

	if (songs.empty())
	{
		cout << "Could not load songs.";
		return 1;
	}

	else
	{
		cout << "Loaded " << songs.size() << " tracks.\n";
	}

	vector<Song> lastSorted; // stores last sorted result for option "5. Show top N tracks" 
	int choice = -1;
	while (choice != 0)
	{
		cout << "\n";
		cout << "\n";
		cout << "\n";
		cout << "========== SORTIFY ==========\n";
		cout << "Currently sorting by: " << sortBy << "\n";
		cout << "Order: " << order << "\n";
		cout << "Input Order: " << inputOrder << "\n";
		cout << "\n";
		cout << "1. Sort by..?\n";
		cout << "2. Run Merge Sort\n";
		cout << "3. Run Quick Sort\n";
		cout << "4. Run both and compare\n";
		cout << "5. Show top N tracks\n";
		cout << "6. Change order (ascending / descending)\n";
		cout << "7. Choose input order (random / sorted / reverse)\n";
		cout << "0. Exit\n";

		cout << "> ";
		cin >> choice;

		if (cin.fail())
		{
			cin.clear();
			cin.ignore(1000, '\n');
			choice = -1;
		}

		if (choice == 1)
		{
			char letter;
			cout << "a) Popularity  b) Danceability  c) Energy  d) Tempo  e) Duration\n";
			cout << "Choose a letter: ";
			cin >> letter;
			lastSorted.clear();

			if (letter == 'a')
			{
				sortBy = "Popularity";
			}

			else if (letter == 'b')
			{
				sortBy = "Danceability";
			}

			else if (letter == 'c')
			{
				sortBy = "Energy";
			}

			else if (letter == 'd')
			{
				sortBy = "Tempo";
			}

			else if (letter == 'e')
			{
				sortBy = "Duration";
			}

			else
			{
				cout << "Invalid letter, keeping current choice.\n";
			}
		}

		else if (choice == 2)
		{
			vector<Song> input = buildInput(songs, inputOrder);

			auto start = chrono::high_resolution_clock::now();
			uint64_t comparisons = mergeSort(input, songCompare);
			auto end = chrono::high_resolution_clock::now();
			double ms = chrono::duration<double, milli>(end - start).count();

			cout << "Merge Sort: " << fixed << setprecision(2) << ms << " ms, "
				<< comparisons << " comparisons\n";

			lastSorted = input;
		}

		else if (choice == 3)
		{
			vector<Song> input = buildInput(songs, inputOrder);

			auto start = chrono::high_resolution_clock::now();
			uint64_t comparisons = quickSort(input, songCompare);
			auto end = chrono::high_resolution_clock::now();
			double ms = chrono::duration<double, milli>(end - start).count();

			cout << "Quick Sort: " << fixed << setprecision(2) << ms << " ms, "
				<< comparisons << " comparisons\n";

			lastSorted = input;
		}

		else if (choice == 4)
		{
			vector<Song> input = buildInput(songs, inputOrder);
			vector<Song> mergeResult = input;
			vector<Song> quickResult = input;

			auto start = chrono::high_resolution_clock::now();						// time merge sort
			uint64_t mergeComparisons = mergeSort(mergeResult, songCompare);
			auto end = chrono::high_resolution_clock::now();
			double mergeMs = chrono::duration<double, milli>(end - start).count();

			start = chrono::high_resolution_clock::now();							// time quick sort
			uint64_t quickComparisons = quickSort(quickResult, songCompare);
			end = chrono::high_resolution_clock::now();
			double quickMs = chrono::duration<double, milli>(end - start).count();

			cout << "--- Results: " << sortBy << ", " << order << ", " << inputOrder << " input ---\n";
			cout << left << setw(14) << "Algorithm" << setw(14) << "Time (ms)" << "Comparisons\n";
			cout << left << setw(14) << "Merge Sort" << setw(14) << fixed << setprecision(2) << mergeMs << mergeComparisons << "\n";
			cout << left << setw(14) << "Quick Sort" << setw(14) << quickMs << quickComparisons << "\n";

			if (sameOrder(mergeResult, quickResult, songCompare))
			{
				cout << "Outputs match: YES\n";
			}

			else
			{
				cout << "Outputs match: NO\n";
			}

			lastSorted = mergeResult;
		}

		else if (choice == 5)
		{
			if (lastSorted.empty())
			{
				cout << "Run or compare first (option 2, 3 , or 4).\n";
			}

			else
			{
				int n;
				cout << "How many tracks? ";
				cin >> n;

				if (cin.fail())
				{
					cin.clear();
					cin.ignore(1000, '\n');
					cout << "Invalid number.\n";
				}

				else
				{
					// topNTracks expects a lowercase name, e.g. "popularity"
					string attribute = sortBy;
					for (int i = 0; i < attribute.size(); i++)
					{
						attribute[i] = tolower(attribute[i]);
					}

					topNTracks(lastSorted, n, attribute);
				}
			}
		}

		else if (choice == 6)
		{
			char letter;
			cout << "a) Ascending  d) Descending\n";
			cout << "Choose a letter: ";
			cin >> letter;
			lastSorted.clear();

			if (letter == 'a')
			{
				order = "Ascending";
			}

			else if (letter == 'd')
			{
				order = "Descending";
			}

			else
			{
				cout << "Invalid letter, keeping current order.\n";
			}
		}

		else if (choice == 7)
		{
			char letter;
			cout << "r) Random  s) Sorted  v) Reverse\n";
			cout << "Choose a letter: ";
			cin >> letter;

			if (letter == 'r')
			{
				inputOrder = "Random";
			}

			else if (letter == 's')
			{
				inputOrder = "Sorted";
			}

			else if (letter == 'v')
			{
				inputOrder = "Reverse";
			}

			else
			{
				cout << "Invalid letter, keeping current input order.\n";
			}
		}

		else if (choice == 0)
		{
			cout << "Goodbye!\n";
		}

		else
		{
			cout << "Invalid choice, try again.\n";
		}
	}
	return 0;
}