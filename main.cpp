#include <iostream>
#include <vector>
#include <array>
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <set>
#include <algorithm>
#include <cstring>
#include <cmath>
#include <queue>
#include <stack>
#include <bitset>
#include <fstream>
#include <sstream>
#include <chrono>
#include <random>
#include <functional>
#include <tuple>
#include <climits>
using namespace std;

#include "Model/RubiksCube.cpp"
#include "Model/RubiksCube1dArray.cpp"
#include "Model/RubiksCube3dArray.cpp"
#include "Model/RubiksCubeBitboard.cpp"

#include "Solver/DFSSolver.h"
#include "Solver/BFSSolver.h"
#include "Solver/IDDFSSolver.h"
#include "Solver/IDAstarSolver.h"

#include "PatternDatabases/NibbleArray.cpp"
#include "PatternDatabases/PatternDatabase.cpp"
#include "PatternDatabases/CornerPatternDatabase.cpp"
#include "PatternDatabases/CornerDBMaker.cpp"
#include "PatternDatabases/math.cpp"

int main() {
    srand(time(0));

    RubiksCubeBitboard cube;
    auto shuffleMoves = cube.randomShuffleCube(7);

    cout << "Scrambled cube:\n";
    cube.print();

    cout << "Scramble moves: ";
    for (auto move : shuffleMoves) cout << cube.getMove(move) << " ";
    cout << "\n\n";

    string fileName = "cornerDepth7.txt";
    cout << "Loading pattern database...\n";

    IDAstarSolver<RubiksCubeBitboard, HashBitboard> solver(cube, fileName);

    cout << "Solving...\n";
    auto start = chrono::steady_clock::now();
    auto moves = solver.solve();
    auto end = chrono::steady_clock::now();

    cout << "\nSolved cube:\n";
    solver.rubiksCube.print();

    cout << "Solution (" << moves.size() << " moves): ";
    for (auto move : moves) cout << cube.getMove(move) << " ";
    cout << "\n";

    cout << "Time: " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << "ms\n";
    cout << (solver.rubiksCube.isSolved() ? "VERIFIED: SOLVED" : "ERROR: NOT SOLVED") << "\n";

    return 0;
}


