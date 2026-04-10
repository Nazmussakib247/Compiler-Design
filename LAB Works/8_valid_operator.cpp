#include <iostream>
#include <string>
#include <set>

using namespace std;

bool isValidOperator(const string& s) {
    static const set<string> operators = {
        "+", "-", "*", "/", "%", "=", "==", "!=", "<", ">", "<=", ">=",
        "&&", "||", "!", "&", "|", "^", "~", "<<", ">>",
        "+=", "-=", "*=", "/=", "%=", "&=", "|=", "^=", "<<=", ">>=",
        "++", "--", ".", "->", "::", "(", ")", "[", "]", "{", "}", ",", ";", "?", ":"
    };
    return operators.count(s) > 0;
}

int main() {
    string input;
    if (!(cin >> input)) return 0;

    if (isValidOperator(input)) {
        cout << "'" << input << "' is a valid operator." << endl;
    } else {
        cout << "'" << input << "' is not a valid operator." << endl;
    }

    return 0;
}