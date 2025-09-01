#include <iostream>
#include <vector>
#include <set>
#include <string>
using namespace std;

class Grammar {
    vector<pair<string, vector<string> > > productions; // NOTE: > > instead of >>
    set<char> terminals;
    set<char> nonTerminals;

public:
    Grammar() {
        // Example grammar: S -> aB | bA, A -> a, B -> b
        vector<string> rhsS; rhsS.push_back("aB"); rhsS.push_back("bA");
        vector<string> rhsA; rhsA.push_back("a");
        vector<string> rhsB; rhsB.push_back("b");

        productions.push_back(make_pair(string("S"), rhsS));
        productions.push_back(make_pair(string("A"), rhsA));
        productions.push_back(make_pair(string("B"), rhsB));

        nonTerminals.insert('S');
        nonTerminals.insert('A');
        nonTerminals.insert('B');

        terminals.insert('a');
        terminals.insert('b');
    }

    set<char> getFirst(char nonTerminal) {
        set<char> firstSet;

        for (size_t i = 0; i < productions.size(); i++) {
            if (productions[i].first[0] == nonTerminal) {
                string rhs = productions[i].second[0];
                if (terminals.count(rhs[0])) {
                    firstSet.insert(rhs[0]);
                } else if (nonTerminals.count(rhs[0])) {
                    set<char> recursiveFirst = getFirst(rhs[0]);
                    firstSet.insert(recursiveFirst.begin(), recursiveFirst.end());
                }
            }
        }
        return firstSet;
    }

    void computeFirstSets() {
        for (set<char>::iterator it = nonTerminals.begin(); it != nonTerminals.end(); ++it) {
            char nt = *it;
            set<char> first = getFirst(nt);
            cout << "FIRST(" << nt << ") = { ";
            for (set<char>::iterator jt = first.begin(); jt != first.end(); ++jt) {
                cout << *jt << " ";
            }
            cout << "}" << endl;
        }
    }
};

int main() {
    Grammar g;
    g.computeFirstSets();
    return 0;
}

