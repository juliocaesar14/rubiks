# Rubiks Cube Solver in C++

A C++ implementation of a Rubiks cube with three interchangeable representations and a shared interface for moves, state checks, and corner info.

## Cube Models

1. 1d Array. A flat array of 54 stickers. Simple and good for debugging. Faces are numbered, U is 0, R is 1, F is 2, D is 3, L is 4, B is 5.
2. 3d Array. A grid of six faces, each three rows by three columns. Maps closely to the physical cube and is easier to visualize.
3. Bitboard. The cube packed into bits instead of plain numbers. Faster comparisons and built for solver performance.

All three inherit from a shared RubiksCube base, so any one can swap in for another.

## Core Functions

### Moves

1. move takes a move and applies it to the cube.
2. invert applies the opposite of a given move.
3. randomShuffleCube scrambles the cube with a chosen number of random moves and returns the list it used.

Each face, F, U, L, R, D, B, supports a normal turn, a prime turn, and a double turn. For example the front face has f, fPrime, and f2.

### State and Utilities

1. getColor returns the color of a sticker at a given face, row, and column.
2. isSolved checks if the cube is solved.
3. print shows the cube unfolded.
4. getColorLetter returns a single letter for a color, such as W or G.
5. getMove returns a move written as notation, such as R, F prime, or U2.

### Corner Info

Mainly used by solvers.

1. getCornerColorString returns the three letter color code for a corner, such as WGR.
2. getCornerIndex returns a number identifying which corner sits in a given position.
3. getCornerOrientation returns how a corner is twisted, shown as 0, 1, or 2.

## Notes

Since all three models share the same interface, any of them can be used in a solver, visualizer, or test without changing the rest of the code.


