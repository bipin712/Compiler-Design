#include <iostream>
#include <string>
#include <stack>
#include <vector>
#include <iomanip>

using namespace std;

// Function to display the stack, input, and action with gaps
void display(stack<string> st, string input, int input_pos, string action) {
    stack<string> temp = st;
    vector<string> stack_content;
    while (!temp.empty()) {
        stack_content.push_back(temp.top());
        temp.pop();
    }
    cout << "Stack: ";
    for (int i = stack_content.size() - 1; i >= 0; i--) {
        cout << stack_content[i];
    }
    cout << "\t\tInput: " << left << setw(15) << input.substr(input_pos) << "\t\tAction: " << action << endl;
}

int main() {
    // Input string: id+id*id
    string input = "id+id*id$"; // $ marks end of input
    stack<string> st;
    int input_pos = 0;

    // Initialize stack with $
    st.push("$");
    display(st, input, input_pos, "Initialize");

    while (input_pos < input.length()) {
        // Shift operation
        string current = string(1, input[input_pos]);
        if (current == "i") {
            // Handle 'id' (consume 'i' and 'd')
            if (input_pos + 1 < input.length() && input[input_pos + 1] == 'd') {
                st.push("id");
                input_pos += 2; // Skip 'i' and 'd'
                display(st, input, input_pos, "Shift id");
            } else {
                cout << "Error: Expected 'd' after 'i'" << endl;
                return 1;
            }
        } else {
            st.push(current);
            input_pos++;
            display(st, input, input_pos, "Shift " + current);
        }

        // Reduce operations
        bool reduced = true;
        while (reduced) {
            reduced = false;
            if (st.size() >= 2) {
                string top = st.top();
                st.pop();
                string second = st.top();

                // Check for F -> id
                if (top == "id") {
                    st.pop();
                    st.push("F");
                    display(st, input, input_pos, "Reduce F -> id");
                    reduced = true;
                } else {
                    st.push(top);
                }
            }

            if (st.size() >= 4) {
                string top = st.top();
                st.pop();
                string op = st.top();
                st.pop();
                string second = st.top();
                st.pop();
                string third = st.top();

                // Check for T -> T * F
                if (second == "T" && op == "*" && top == "F") {
                    st.pop();
                    st.push("T");
                    display(st, input, input_pos, "Reduce T -> T * F");
                    reduced = true;
                } else {
                    st.push(second);
                    st.push(op);
                    st.push(top);
                }
            }

            if (st.size() >= 2) {
                string top = st.top();
                st.pop();
                string second = st.top();

                // Check for T -> F
                if (top == "F") {
                    st.pop();
                    st.push("T");
                    display(st, input, input_pos, "Reduce T -> F");
                    reduced = true;
                } else {
                    st.push(top);
                }
            }

            if (st.size() >= 4) {
                string top = st.top();
                st.pop();
                string op = st.top();
                st.pop();
                string second = st.top();
                st.pop();
                string third = st.top();

                // Check for E -> E + T
                if (second == "E" && op == "+" && top == "T") {
                    st.pop();
                    st.push("E");
                    display(st, input, input_pos, "Reduce E -> E + T");
                    reduced = true;
                } else {
                    st.push(second);
                    st.push(op);
                    st.push(top);
                }
            }

            if (st.size() >= 2) {
                string top = st.top();
                st.pop();
                string second = st.top();

                // Check for E -> T
                if (top == "T") {
                    st.pop();
                    st.push("E");
                    display(st, input, input_pos, "Reduce E -> T");
                    reduced = true;
                } else {
                    st.push(top);
                }
            }
        }
    }

    // Check if parsing is successful
    if (st.size() == 2 && st.top() == "E" && input[input_pos - 1] == '$') {
        display(st, input, input_pos, "Accept");
        cout << "Parsing successful!" << endl;
    } else {
        cout << "Parsing failed!" << endl;
    }

    return 0;
}
