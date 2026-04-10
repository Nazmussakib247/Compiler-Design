#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <set>
#include <sstream>

using namespace std;

map<char, vector<string>> grammar;
map<char, set<char>> first, follow;
vector<char> nonTerminals;

void findFirst(char nt) {
    if (!first[nt].empty()) return;

    for (const string& res : grammar[nt]) {
        if (res == "e") {
            first[nt].insert('e');
        } else {
            for (char symbol : res) {
                if (!isupper(symbol)) {
                    first[nt].insert(symbol);
                    break;
                } else {
                    findFirst(symbol);
                    bool hasEpsilon = false;
                    for (char c : first[symbol]) {
                        if (c != 'e') first[nt].insert(c);
                        else hasEpsilon = true;
                    }
                    if (!hasEpsilon) break;
                    if (&symbol == &res.back()) first[nt].insert('e');
                }
            }
        }
    }
}

void findFollow(char nt, char start) {
    if (nt == start) follow[nt].insert('$');

    for (auto const& [lhs, rules] : grammar) {
        for (const string& res : rules) {
            for (size_t i = 0; i < res.length(); ++i) {
                if (res[i] == nt) {
                    if (i + 1 < res.length()) {
                        size_t nextIdx = i + 1;
                        while (nextIdx < res.length()) {
                            char next = res[nextIdx];
                            if (!isupper(next)) {
                                follow[nt].insert(next);
                                break;
                            } else {
                                bool nextHasEpsilon = false;
                                for (char c : first[next]) {
                                    if (c != 'e') follow[nt].insert(c);
                                    else nextHasEpsilon = true;
                                }
                                if (!nextHasEpsilon) break;
                                nextIdx++;
                                if (nextIdx == res.length() && lhs != nt) {
                                    findFollow(lhs, start);
                                    for (char c : follow[lhs]) follow[nt].insert(c);
                                }
                            }
                        }
                    } else if (lhs != nt) {
                        findFollow(lhs, start);
                        for (char c : follow[lhs]) follow[nt].insert(c);
                    }
                }
            }
        }
    }
}

int main() {
    int num_productions;
    char start_symbol;

    cout << "Enter number of productions: ";
    cin >> num_productions;
    cout << "Enter start symbol: ";
    cin >> start_symbol;
    cout << "Enter productions (format: A->aBc or A->c|d|e for multiple):\n";

    for (int i = 0; i < num_productions; ++i) {
        string input;
        cin >> input;
        
        char lhs = input[0];
        if (grammar.find(lhs) == grammar.end()) {
            nonTerminals.push_back(lhs);
        }
        
        string rhs = input.substr(3);
        stringstream ss(rhs);
        string segment;
        while (getline(ss, segment, '|')) {
            grammar[lhs].push_back(segment);
        }
    }

    for (char nt : nonTerminals) findFirst(nt);
    for (char nt : nonTerminals) findFollow(nt, start_symbol);

    cout << "\nFIRST sets:\n";
    for (char nt : nonTerminals) {
        cout << "FIRST(" << nt << ") = { ";
        for (auto it = first[nt].begin(); it != first[nt].end(); ++it) {
            cout << *it << (next(it) == first[nt].end() ? "" : " ");
        }
        cout << " }\n";
    }

    cout << "\nFOLLOW sets:\n";
    for (char nt : nonTerminals) {
        cout << "FOLLOW(" << nt << ") = { ";
        for (auto it = follow[nt].begin(); it != follow[nt].end(); ++it) {
            cout << *it << (next(it) == follow[nt].end() ? "" : " ");
        }
        cout << " }\n";
    }

    return 0;
}