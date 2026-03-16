#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <ctime>

// Halves the search space by comparing the key with the middle element.
// Requires a sorted array to function correctly.
int binarySearch(const std::vector<int>& arr, int key) {
    int low = 0, high = arr.size() - 1;
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (arr[mid] == key) return mid;
        if (arr[mid] < key) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

// Estimates key position based on value distribution.
// Highly efficient for uniformly distributed sorted arrays.
int interpolationSearch(const std::vector<int>& arr, int key) {
    int low = 0, high = arr.size() - 1;
    while (low <= high && key >= arr[low] && key <= arr[high]) {
        if (low == high) {
            if (arr[low] == key) return low;
            return -1;
        }
        
        long long pos = low + (((long long)(high - low) * (key - arr[low])) / (arr[high] - arr[low]));
        
        if (arr[pos] == key) return pos;
        if (arr[pos] < key) low = pos + 1;
        else high = pos - 1;
    }
    return -1;
}

int main() {
    std::srand(std::time(0));
    int n = 10000000;
    std::vector<int> arr(n);

    // Generate 10 million random numbers
    for (int i = 0; i < n; i++) {
        arr[i] = std::rand() % 20000000; 
    }
    
    // Sort the array as required by both search algorithms
    std::sort(arr.begin(), arr.end()); 

    // Select a key to search for (we'll pick one from the middle of the array)
    int key = arr[n / 2]; 

    // Binary Search timing
    auto startBin = std::chrono::high_resolution_clock::now();
    int idxBin = binarySearch(arr, key);
    auto endBin = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::micro> timeBin = endBin - startBin;

    // Interpolation Search timing
    auto startInt = std::chrono::high_resolution_clock::now();
    int idxInt = interpolationSearch(arr, key);
    auto endInt = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::micro> timeInt = endInt - startInt;

    std::cout << "Key to find: " << key << "\n";
    std::cout << "Binary Search index: " << idxBin << " | Time: " << timeBin.count() << " microseconds\n";
    std::cout << "Interpolation Search index: " << idxInt << " | Time: " << timeInt.count() << " microseconds\n";

    return 0;
}
