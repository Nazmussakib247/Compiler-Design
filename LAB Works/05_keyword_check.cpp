#include <iostream>
#include <string>
#include <set>

using namespace std;

bool isKeyword(const string& s) {
    static const set<string> keywords = {
        "auto", "bool", "break", "case", "catch", "char", "class", "const", 
        "continue", "default", "delete", "do", "double", "else", "enum", 
        "extern", "false", "float", "for", "goto", "if", "inline", "int", 
        "long", "mutable", "namespace", "new", "nullptr", "operator", 
        "private", "protected", "public", "return", "short", "signed", 
        "sizeof", "static", "struct", "switch", "template", "this", 
        "throw", "true", "try", "typedef", "union", "unsigned", "using", 
        "virtual", "void", "while"
    };
    return keywords.count(s) > 0;
}

int main() {
    string input;
    
    if (!(cin >> input)) return 0;

    if (isKeyword(input)) {
        cout << "'" << input << "' is a C++ keyword." << endl;
    } else {
        cout << "'" << input << "' is not a C++ keyword." << endl;
    }

    return 0;
}