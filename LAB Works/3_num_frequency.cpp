// Problem: Frequency of each number in an array
// all rights Reserve by Nazmus Sakib

#include <iostream>
#include <vector>
#include <map>

int main() {
    int size;
    std::cout << "Enter the size of the array: ";
    std::cin >> size;

    std::vector<int> arr(size);
    std::cout << "Enter " << size << " integers:\n";
    for (int i = 0; i < size; ++i) {
        std::cin >> arr[i];
    }

    std::map<int, int> num_frequency;

    for (int num : arr) {
        num_frequency[num]++;
    }

    std::cout << "Number frequencies:\n";
    for (const auto& pair : num_frequency) {
        std::cout << pair.first << ": " << pair.second << "\n";
    }


    return 0;
}
