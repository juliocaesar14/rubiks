#ifndef RUBIKS_CUBE_SOLVER_IDASTARSOLVER_H
#define RUBIKS_CUBE_SOLVER_IDASTARSOLVER_H

#include <bits/stdc++.h>
#include "../Model/RubiksCube.h"
#include "../PatternDatabases/CornerPatternDatabase.h"

template<typename T, typename H>
class IDAstarSolver {
private:
    CornerPatternDatabase cornerDB;
    std::vector<RubiksCube::MOVE> moves;

    int search(T& cube, int depth, int bound, int lastMove) {
        int h = cornerDB.getNumMoves(cube);
        int f = depth + h;

        if (f > bound) return f;
        if (cube.isSolved()) return -1;

        int minimum = INT_MAX;

        for (int i = 0; i < 18; i++) {
            if (lastMove != -1 && i / 3 == lastMove / 3) continue;
            if (lastMove != -1 && i / 3 == (lastMove / 3) ^ 3 && i / 3 > lastMove / 3) continue;

            RubiksCube::MOVE move = static_cast<RubiksCube::MOVE>(i);
            cube.move(move);
            moves.push_back(move);

            int result = search(cube, depth + 1, bound, i);

            if (result == -1) return -1;
            if (result < minimum) minimum = result;

            moves.pop_back();
            cube.invert(move);
        }

        return minimum;
    }

public:
    T rubiksCube;

    IDAstarSolver(T _rubiksCube, const std::string& fileName) : rubiksCube(_rubiksCube) {
        cornerDB.fromFile(fileName);
    }

    std::vector<RubiksCube::MOVE> solve() {
        if (rubiksCube.isSolved()) return {};

        T cube = rubiksCube;
        int bound = max(1, (int)cornerDB.getNumMoves(cube));

        cout << "Initial heuristic bound: " << bound << "\n";

        while (true) {
            moves.clear();
            int result = search(cube, 0, bound, -1);

            if (result == -1) {
                rubiksCube = cube;
                return moves;
            }

            if (result == INT_MAX) {
                cout << "No solution found.\n";
                return {};
            }

            cout << "Bound: " << bound << " -> " << result << "\n";
            bound = result;
        }
    }
};

#endif 


