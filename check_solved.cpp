#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>

#include "Model/RubiksCube.cpp"
#include "Model/RubiksCube3dArray.cpp"

using namespace std;

string faceNames[] = {"UP","LEFT","FRONT","RIGHT","BACK","DOWN"};
char   solvedColor[] = {'W','G','R','B','O','Y'};

char normColor(char c) { return toupper((unsigned char)c); }
bool validColor(char c) { string ok = "WGRBOY"; return ok.find(c) != string::npos; }

int main() {
    cout << "=== Rubik's Cube Solved-State Checker ===\n";
    cout << "Face order: UP(W) LEFT(G) FRONT(R) RIGHT(B) BACK(O) DOWN(Y)\n";
    cout << "Enter 54 sticker colours (W/G/R/B/O/Y), 9 per face:\n\n";

    vector<char> stickers;
    string token;
    while (cin >> token && stickers.size() < 54) {
        for (char raw : token) {
            char c = normColor(raw);
            if (!validColor(c)) { cerr << "ERROR: unknown colour '" << raw << "'\n"; return 1; }
            stickers.push_back(c);
            if (stickers.size() == 54) break;
        }
    }
    if (stickers.size() != 54) { cerr << "ERROR: need 54 values, got " << stickers.size() << "\n"; return 1; }

    RubiksCube3dArray cube;
    int idx = 0;
    for (int f = 0; f < 6; f++)
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                cube.cube[f][r][c] = stickers[idx++];

    cout << "\nCube state:\n";
    cube.print();

    bool solved = cube.isSolved();
    cout << "\n>>> " << (solved ? "SOLVED!" : "NOT SOLVED") << " <<<\n\n";

    if (!solved) {
        cout << "Face analysis:\n";
        for (int f = 0; f < 6; f++) {
            bool ok = true;
            for (int r = 0; r < 3 && ok; r++)
                for (int c = 0; c < 3 && ok; c++)
                    if (cube.cube[f][r][c] != solvedColor[f]) ok = false;
            cout << "  " << faceNames[f] << " (" << solvedColor[f] << "): " << (ok ? "OK" : "WRONG") << "\n";
        }
    }
    return 0;
}
