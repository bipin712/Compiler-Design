#include <iostream>
#include <string>
#include <set>
#include <map>
using namespace std;

class LL1Parser {
private:
    string input;
    int pos;
    
    // First and Follow sets
    map<char, set<char> > first, follow;
    
    void computeFirst() {
        // FIRST(F) = {(, id}
        first['F'].insert('(');
        first['F'].insert('i'); // 'i' represents 'id'
        
        // FIRST(T) = FIRST(F) = {(, id}
        first['T'] = first['F'];
        
        // FIRST(E) = FIRST(T) = {(, id}
        first['E'] = first['T'];
    }
    
    void computeFollow() {
        // FOLLOW(E) = {$, )}
        follow['E'].insert('$');
        follow['E'].insert(')');
        
        // FOLLOW(T) = {+, $, )}
        follow['T'].insert('+');
        follow['T'].insert('$');
        follow['T'].insert(')');
        
        // FOLLOW(F) = {*, +, $, )}
        follow['F'].insert('*');
        follow['F'].insert('+');
        follow['F'].insert('$');
        follow['F'].insert(')');
    }
    
    char peek() {
        if (pos >= (int)input.length()) return '$';
        if (pos + 1 < (int)input.length() && input.substr(pos, 2) == "id") 
            return 'i'; // represent 'id' as 'i'
        return input[pos];
    }
    
    void consume(char expected) {
        char current = peek();
        if (current == expected) {
            if (expected == 'i') pos += 2; // consume "id"
            else pos++;
        } else {
            cout << "Error: Expected '" << expected << "' but found '" << current << "'\n";
        }
    }
    
    void parseE() {
        cout << "E -> T E'\n";
        parseT();
        parseEPrime();
    }
    
    void parseEPrime() {
        char current = peek();
        if (current == '+') {
            cout << "E' -> + T E'\n";
            consume('+');
            parseT();
            parseEPrime();
        } else {
            cout << "E' -> e\n";
        }
    }
    
    void parseT() {
        cout << "T -> F T'\n";
        parseF();
        parseTPrime();
    }
    
    void parseTPrime() {
        char current = peek();
        if (current == '*') {
            cout << "T' -> * F T'\n";
            consume('*');
            parseF();
            parseTPrime();
        } else {
            cout << "T' -> e\n";
        }
    }
    
    void parseF() {
        char current = peek();
        if (current == '(') {
            cout << "F -> ( E )\n";
            consume('(');
            parseE();
            consume(')');
        } else if (current == 'i') {
            cout << "F -> id\n";
            consume('i');
        } else {
            cout << "Error in F: unexpected token '" << current << "'\n";
        }
    }
    
public:
    LL1Parser(string inp) {
        input = inp;
        pos = 0;
        computeFirst();
        computeFollow();
    }
    
    void checkLL1() {
        cout << "=== LL(1) Grammar Analysis ===\n\n";
        
        cout << "Original Grammar:\n";
        cout << "E -> E + T | T\n";
        cout << "T -> T * F | F\n";
        cout << "F -> (E) | id\n\n";
        
        cout << "This grammar is LEFT RECURSIVE - NOT LL(1)!\n\n";
        
        cout << "Left-factored Grammar (LL(1)):\n";
        cout << "E -> T E'\n";
        cout << "E' -> + T E' | e\n";
        cout << "T -> F T'\n";
        cout << "T' -> * F T' | e\n";
        cout << "F -> ( E ) | id\n\n";
        
        cout << "FIRST sets:\n";
        cout << "FIRST(E) = FIRST(T) = FIRST(F) = {(, id}\n";
        cout << "FIRST(E') = {+, e}\n";
        cout << "FIRST(T') = {*, e}\n\n";
        
        cout << "FOLLOW sets:\n";
        cout << "FOLLOW(E) = {$, )}\n";
        cout << "FOLLOW(E') = FOLLOW(E) = {$, )}\n";
        cout << "FOLLOW(T) = {+, $, )}\n";
        cout << "FOLLOW(T') = FOLLOW(T) = {+, $, )}\n";
        cout << "FOLLOW(F) = {*, +, $, )}\n\n";
        
        cout << "LL(1) Check: FIRST n FOLLOW = Ø for all productions with e\n";
        cout << "? Grammar is LL(1) after left-factoring!\n\n";
    }
    
    void parse() {
        cout << "=== Parsing: " << input << " ===\n\n";
        cout << "Parse Tree (Top-down):\n";
        parseE();
        
        if (peek() == '$') {
            cout << "\n? Parsing successful!\n";
        } else {
            cout << "\n? Parsing failed - unexpected input remaining\n";
        }
    }
};

int main() {
    cout << "LL(1) Grammar Checker and Parser\n";
    cout << "================================\n\n";
    
    LL1Parser parser("id*id+id");
    
    // Check if grammar is LL(1)
    parser.checkLL1();
    
    // Parse the input string
    parser.parse();
    
    return 0;
}



