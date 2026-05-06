#include <iostream>
#include <string>
using namespace std;

int transition(int state, char symbol) {

    switch (state) {
        case 0: return (symbol == 'a') ? 1 : 2;
        case 1: return (symbol == 'a') ? 3 : 4;
        case 2: return (symbol == 'a') ? 5 : 6;
        case 3: return (symbol == 'a') ? 3 : 4;
        case 4: return (symbol == 'a') ? 5 : 6;
        case 5: return (symbol == 'a') ? 7 : 8;
        case 6: return (symbol == 'a') ? 5 : 6;
        case 7: return (symbol == 'a') ? 7 : 8;
        case 8: return (symbol == 'a') ? 7 : 8;
        default: return -1;
    }
}

string stateName(int s) {
    string names[] = {"A","B","C","D","E","F","G","H","I"};
    return (s >= 0 && s <= 8) ? names[s] : "DEAD";
}

bool simulateDFA(string input) {
    int state = 0;

    if (input.empty()) return true;

    cout << "  Trace: A";
    for (char ch : input) {
        if (ch != 'a' && ch != 'b') {
            cout << " -> [invalid char '" << ch << "']" << endl;
            return false;
        }
        state = transition(state, ch);
        cout << " -> " << stateName(state);
    }
    cout << endl;

    return (state >= 0 && state <= 8);
}
int main() {
    cout << "RE = ab* + [a*(bb*)* + ab]+" << endl;

    string input;
    for (int i = 1; i <= 5; i++) {
        cout << "\nEnter string " << i << " (press Enter for empty string): ";
        getline(cin, input);
        bool result = simulateDFA(input);
        cout << "  Result: " << (result ? "ACCEPTED" : "REJECTED") << endl;
    }
    return 0;
}
