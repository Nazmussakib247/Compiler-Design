#include <iostream>
#include <string>
#include <map>

int main() {
    std::string input_string;
    std::cout << "Enter a string: ";
    std::getline(std::cin, input_string);

    std::map<char, int> char_frequency;

    for (char c : input_string) {
        char_frequency[c]++;
    }

    std::cout << "Character frequencies:\n";
    for (const auto& pair : char_frequency) {
        std::cout << "'" << pair.first << "': " << pair.second << "\n";
    }

    return 0;
}