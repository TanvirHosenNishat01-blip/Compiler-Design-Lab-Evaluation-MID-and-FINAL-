#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

bool checkKeyword(string word) {
    string list[] = {"int", "float", "double", "char", "bool", "string", "void",
                     "if", "else", "while", "for", "return", "main", "cout", "cin", "include"};
    for (int i = 0; i < 16; i++) {
        if (word == list[i]) return true;
    }
    return false;
}

bool checkOperator(string op) {
    string ops[] = {"+", "-", "*", "/", "=", "==", "<", ">", "<=", ">=",
                    "++", "--", "!=", "<<", ">>", "&&", "||"};
    for (int i = 0; i < 17; i++) {
        if (op == ops[i]) return true;
    }
    return false;
}

int main() {
    string filename = "Basic Programme.txt";
    string line;

    // --- Part 1: Simple File Read ---
    cout << "Question 1: File Read Output" << endl;
    ifstream fin(filename);
    if (!fin) {
        cout << "File error! Make sure 'Basic Programme.txt' exists in the same folder." << endl;
        return 0;
    }
    while (getline(fin, line)) {
        cout << line << endl;
    }
    fin.close();

    // --- Part 2: Token Identification ---
    cout << "\nQuestion 2: Token Identification" << endl;
    ifstream f2(filename);
    int row = 1;

    while (getline(f2, line)) {
        cout << "\nLine " << row << ": " << line << endl;

        for (int i = 0; i < line.length(); i++) {
            char ch = line[i];

            if (isspace(ch)) {
                continue;
            }

            // Identifiers and Keywords
            if (isalpha(ch) || ch == '_') {
                string s = "";
                while (i < line.length() && (isalnum(line[i]) || line[i] == '_')) {
                    s += line[i];
                    i++;
                }
                i--;

                if (checkKeyword(s)) {
                    cout << "  " << s << " ---> Keyword" << endl;
                } else if (s == "true" || s == "false") {
                    cout << "  " << s << " ---> Constant (Boolean)" << endl;
                } else {
                    cout << "  " << s << " ---> Identifier" << endl;
                }
            }

            // Numeric Constants
            else if (isdigit(ch)) {
                string val = "";
                while (i < line.length() && (isdigit(line[i]) || line[i] == '.')) {
                    val += line[i];
                    i++;
                }
                i--;
                cout << "  " << val << " ---> Constant (Numeric)" << endl;
            }

            // String Constants
            else if (ch == '"') {
                string str = "\"";
                i++;
                while (i < line.length() && line[i] != '"') {
                    str += line[i];
                    i++;
                }
                str += "\"";
                cout << "  " << str << " ---> Constant (String)" << endl;
            }

            // Operators and Symbols
            else {
                string temp = "";
                temp += ch;

                if (i + 1 < line.length()) {
                    string pair = temp + line[i+1];
                    if (checkOperator(pair)) {
                        cout << "  " << pair << " ---> Operator" << endl;
                        i++;
                        continue;
                    }
                }

                if (checkOperator(temp)) {
                    cout << "  " << temp << " ---> Operator" << endl;
                }
                else {
                    // Punctuations
                    string symbols = "(){}[];,#:.";
                    for(int j=0; j<symbols.length(); j++) {
                        if(ch == symbols[j]) {
                            cout << "  " << ch << " ---> Punctuation" << endl;
                        }
                    }
                }
            }
        }
        row++;
    }
    f2.close();
    return 0;
}
