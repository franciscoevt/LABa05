#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

// Shifts elements right to make room for the current key.
// Inserts the key into its correct sorted position.
void insertionSort(std::vector<char>& arr) {
    for (int i = 1; i < arr.size(); ++i) {
        char key = arr[i];
        int j = i - 1;
        
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

int main() {
    std::srand(std::time(0));
    std::vector<char> letters(15);
    
    std::cout << "Original array: ";
    for(char& c : letters) {
        c = 'A' + std::rand() % 26; // Generates random uppercase letters
        std::cout << c << " ";
    }
    std::cout << "\n";

    insertionSort(letters);

    std::cout << "Sorted array: ";
    for(char c : letters) {
        std::cout << c << " ";
    }
    std::cout << "\n";
    
    return 0;
}
