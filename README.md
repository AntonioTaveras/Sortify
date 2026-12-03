# Sortify
COP3530 - Project 3

Using the menu:

1. Sort by..? .................................choose what to sort the songs by: popularity, danceability, energy, tempo, or duration
2. Run Merge Sort ....................time and comparison count for Merge Sort
3. Run Quick Sort ......................time and comparison count for Quick Sort
4. Run both and compare ......results table and checks that both outputs match
5. Show top N tracks ................the first N tracks from the last sort (i.e. top 5, top 10, top 107, etc., whichever number you'd like)
6. Change order .........................ascending or descending
7. Choose input order ..............random, sorted, or reverse
0. Exit

** Timing may vary depending on which OS and/or mode of compilation is being used (i.e. Debug, Release, etc.)
-------------------------------------------------------------------------------------------------------------------------------------------
## How to build and run

The program is C++17. Run it from the `Sortify` folder so that it can find the dataset. 

**Command line (Mac / Linux / Windows with g++)**
```
g++ -std=c++17 -O2 src/main.cpp src/song.cpp -o sortify
./sortify
```

**Visual Studio 2022**
1. File → Open a local folder, then select the `Sortify` folder.
2. Run sortify.exe after CMake generates

**CMake**
```
cmake -S . -B build
cmake --build build --config Release
```
Then run the program from the `build` folder.
