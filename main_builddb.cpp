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

#include "PatternDatabases/NibbleArray.cpp"
#include "PatternDatabases/PatternDatabase.cpp"
#include "PatternDatabases/CornerPatternDatabase.cpp"
#include "PatternDatabases/CornerDBMaker.cpp"
#include "PatternDatabases/math.cpp"

int main() {
    string fileName = "cornerDepth7.txt";
    cout << "Building corner pattern database (depth 7)...\n";
    cout << "This will take a few minutes. Do not close.\n\n";

    auto start = chrono::steady_clock::now();
    CornerDBMaker dbMaker(fileName, 0xF);
    dbMaker.bfsAndStore();
    auto end = chrono::steady_clock::now();

    cout << "Built in " << chrono::duration_cast<chrono::seconds>(end - start).count() << "s\n";
    return 0;
}

