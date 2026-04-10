#include <iostream>
#include <string>

using namespace std;

int main() {
    string line;
    bool inMultiLineComment = false;
    bool foundSingleLine = false;
    bool foundMultiLine = false;

    cout << "Enter code (Press Ctrl+D/Ctrl+Z to finish):\n";

    while (getline(cin, line)) {
        // If we aren't currently inside a /* ... */ block
        if (!inMultiLineComment) {
            size_t singlePos = line.find("//");
            size_t multiStartPos = line.find("/*");

            // Check if // appears before /* or if /* isn't there at all
            if (singlePos != string::npos && (multiStartPos == string::npos || singlePos < multiStartPos)) {
                foundSingleLine = true;
            } 
            // Check if /* appears
            else if (multiStartPos != string::npos) {
                foundMultiLine = true;
                inMultiLineComment = true;
                
                // Check if it also ends on the same line
                size_t multiEndPos = line.find("*/", multiStartPos + 2);
                if (multiEndPos != string::npos) {
                    inMultiLineComment = false;
                }
            }
        } 
        // If we ARE inside a multi-line comment, just look for the closer
        else {
            if (line.find("*/") != string::npos) {
                inMultiLineComment = false;
            }
        }
    }

    // Results Output
    if (foundSingleLine || foundMultiLine) {
        cout << "\n--- Detection Results ---\n";
        if (foundSingleLine) cout << "[Yes] Single-line comment (//)\n";
        if (foundMultiLine)  cout << "[Yes] Multi-line comment (/* */)\n";
    } else {
        cout << "\nNo comments detected.\n";
    }

    return 0;
}