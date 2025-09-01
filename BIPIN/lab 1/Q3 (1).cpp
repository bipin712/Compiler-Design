#include <iostream>
#include <string>
using namespace std;

// DFA states
enum State { q0, q1, q2, q3 }; 
// q0 = start, q3 = final accepting state

bool dfa_match(const string& input) {
    State current = q0;

    for (char ch : input) {
        switch (current) {
            case q0:  // Start state
                if (ch == 'a') current = q1;
                else if (ch == 'b') current = q0;
                else return false;
                break;

            case q1:  // Seen 'a'
                if (ch == 'a') current = q1;
                else if (ch == 'b') current = q2;
                else return false;
                break;

            case q2:  // Seen "ab"
                if (ch == 'a') current = q1;
                else if (ch == 'b') current = q3;
                else return false;
                break;

            case q3:  // Seen "abb"
                if (ch == 'a') current = q1;
                else if (ch == 'b') current = q0; 
                else return false;
                break;
        }
    }

    return (current == q3); // Accept only if last state is q3
}

int main() {
    string input;
    cout << "Enter a string (only a and b): ";
    cin >> input;

    if (dfa_match(input)) {
        cout << "? Accepted: String matches (a+b)*abb" << endl;
    } else {
        cout << "? Rejected: String does not match (a+b)*abb" << endl;
    }

    return 0;
}


