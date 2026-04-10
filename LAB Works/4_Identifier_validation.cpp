#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;

    int i;

    // first character must be letter or _
    if ((s[0] >= 'a' && s[0] <= 'z') ||
        (s[0] >= 'A' && s[0] <= 'Z') ||
        s[0] == '_') {

        for (i = 1; i < s.length(); i++) {
            if (!((s[i] >= 'a' && s[i] <= 'z') ||
                  (s[i] >= 'A' && s[i] <= 'Z') ||
                  (s[i] >= '0' && s[i] <= '9') ||
                  s[i] == '_')) {
                cout << "Invalid Identifier";
                return 0;
            }
        }

        cout << "Valid Identifier";
    }
    else {
        cout << "Invalid Identifier";
    }

    return 0;
}