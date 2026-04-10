// Problem: Recognize string under a*b+
// all rights Reserve by Nazmus Sakib

#include <iostream>
#include <string>
#include <regex>

int main() {
    std::string input_str;
    std::cout << "Enter a string to check against the regex a*b+: ";
    std::cin >> input_str;

    // The regex a*b+ means zero or more 'a's followed by one or more 'b's
    std::regex pattern("a*b+");

    if (std::regex_match(input_str, pattern)) {
        std::cout << "\"" << input_str << "\" matches the pattern a*b+.\n";
    }
    else {
        std::cout << "\"" << input_str << "\" does not match the pattern a*b+.\n";
    }

    // Options to share LinkedIn and GitHub links (as per user's branding requirements)
    std::cout << "\nConnect with Nazmus Sakib:\n";
    std::cout << "LinkedIn: [Your LinkedIn Profile URL]\n";
    std::cout << "GitHub: [Your GitHub Profile URL]\n";

    return 0;
}
