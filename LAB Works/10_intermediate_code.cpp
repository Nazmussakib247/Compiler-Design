#include <iostream>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

struct Instruction {
    string op, arg1, arg2, res;
};

int main() {
    string expr;
    cout << "Enter an assignment expression (e.g., a=b+c*d): ";
    getline(cin, expr);

    string lhs = "";
    string rhs = "";
    size_t eqPos = expr.find('=');

    if (eqPos != string::npos) {
        lhs = expr.substr(0, eqPos);
        rhs = expr.substr(eqPos + 1);
    } else {
        rhs = expr;
    }

    vector<Instruction> tac;
    int tempCount = 1;

    auto getTemp = [&]() { return "t" + to_string(tempCount++); };

    // Simple parser for a+b*c or a*b+c
    // Note: This logic assumes single-character variables for simplicity
    size_t mulPos = rhs.find('*');
    size_t divPos = rhs.find('/');
    size_t addPos = rhs.find('+');
    size_t subPos = rhs.find('-');

    string finalRes = "";

    // Handle Multiplication/Division first (High Precedence)
    if (mulPos != string::npos || divPos != string::npos) {
        size_t opPos = (mulPos != string::npos) ? mulPos : divPos;
        string op = (mulPos != string::npos) ? "*" : "/";
        
        string t1 = getTemp();
        string arg1(1, rhs[opPos - 1]);
        string arg2(1, rhs[opPos + 1]);
        
        tac.push_back({op, arg1, arg2, t1});
        
        // Handle Addition/Subtraction with the result of t1
        if (addPos != string::npos || subPos != string::npos) {
            size_t nextOpPos = (addPos != string::npos) ? addPos : subPos;
            string nextOp = (addPos != string::npos) ? "+" : "-";
            string t2 = getTemp();
            
            if (nextOpPos < opPos) { // e.g., a+b*c
                tac.push_back({nextOp, string(1, rhs[nextOpPos - 1]), t1, t2});
            } else { // e.g., b*c+a
                tac.push_back({nextOp, t1, string(1, rhs[nextOpPos + 1]), t2});
            }
            finalRes = t2;
        } else {
            finalRes = t1;
        }
    } else if (addPos != string::npos || subPos != string::npos) {
        // Simple Addition/Subtraction
        size_t opPos = (addPos != string::npos) ? addPos : subPos;
        string op = (addPos != string::npos) ? "+" : "-";
        string t1 = getTemp();
        tac.push_back({op, string(1, rhs[opPos - 1]), string(1, rhs[opPos + 1]), t1});
        finalRes = t1;
    }

    // Output TAC
    cout << "\nGenerated Three-Address Code:\n";
    for (const auto& i : tac) {
        cout << i.res << " = " << i.arg1 << " " << i.op << " " << i.arg2 << endl;
    }

    if (!lhs.empty()) {
        cout << lhs << " = " << finalRes << endl;
    }

    return 0;
}