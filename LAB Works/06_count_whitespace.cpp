#include <iostream>
#include <string>

using namespace std;

int main() {
    char ch;
    int spaces = 0, tabs = 0, lines = 0;

    while (cin.get(ch)) {
        if (ch == ' ') spaces++;
        else if (ch == '\t') tabs++;
        else if (ch == '\n') lines++;
    }

    cout << "Lines: " << lines << endl;
    cout << "Spaces: " << spaces << endl;
    cout << "Tabs: " << tabs << endl;

    return 0;
}