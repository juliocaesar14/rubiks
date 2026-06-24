# Rubiks Cube Solver

A C++ solver that runs DFS, BFS, IDDFS, and IDA* against the same scrambled cube and compares them. IDA* uses a corner pattern database as its heuristic and is the only one that handles a fully scrambled cube in under a second.


## Build

Requires CMake 3.15 or higher and a C++17 compiler.

bashgit clone https://github.com/juliocaesar14/rubiks.git
cd rubiks
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build

Binary is at build/rubiks_cube_solver on Linux and macOS, or build/Release/rubiks_cube_solver.exe on Windows.


## Usage

./rubiks_cube_solver [options]

  --solver dfs, bfs, iddfs, idastar    Solver to use           (default: idastar)
  --scramble moves                     Quoted move string      (default: random 11)
  --depth n                            Max depth for DFS/IDDFS (default: 8)
  --db path                            Corner DB file for IDA* (default: cornerDepth5.txt)
  --gen-db path                        Generate corner DB and exit
  --benchmark                          Run all 4 solvers and print comparison table
  --help                               Show this message

Move notation: U, U2, D, D2, R, R2, L, L2, F, F2, B, B2 and prime variants with apostrophe.

bash./rubiks_cube_solver --scramble "R U R U R U R U" --solver idastar
./rubiks_cube_solver --scramble "R U F L D2 B" --benchmark
./rubiks_cube_solver --scramble "R U R" --solver bfs
./rubiks_cube_solver --gen-db cornerDepth7.txt


## Algorithm Comparison

Run on the same 6.move scramble. 6 moves is the practical limit for BFS and DFS.

SolverMovesTime in msMemoryOptimalDFS243.1O.d.NoBFS6890O.b.d.YesIDDFS6410O.d.YesIDA*618O.d.Yes

Run --benchmark to get these numbers on your machine.

DFS finds long suboptimal paths with no guidance. BFS and IDDFS are optimal but hit a wall past 6 moves as their cost grows exponentially. IDA* combines IDDFS memory efficiency with the corner DB heuristic to prune the search tree, solving 20.move scrambles in under 2 seconds.


## Cube Models

All three share the same RubiksCube interface.

ModelStorageSpeedUsed forRubiksCube1dArraychar 54ModerateReadability, debuggingRubiksCube3dArraychar 6.3.3ModerateFace manipulationRubiksCubeBitboardBitfieldsFastAll solver runs by default

The Bitboard model is around 4x faster for state hashing, which matters across millions of IDA* iterations.


## Pattern Database

Precomputes the minimum moves to solve all 8 corners from any state, giving IDA* an admissible lower.bound heuristic.

cornerDepth5.txt is included. cornerDepth6.txt and cornerDepth7.txt can be generated with --gen-db. Depth.7 cuts IDA* solve time by around 60 percent but takes around 10 minutes to generate.


## Project Structure

rubiks/
  Model/          RubiksCube base class, 1dArray, 3dArray, Bitboard
  Solver/         DFSSolver, BFSSolver, IDDFSSolver, IDAstarSolver
  PatternDatabases/ CornerPatternDatabase, CornerDBMaker, NibbleArray, math
  web/            index.html, browser input tool
  main.cpp        CLI entry point
  CMakeLists.txt
  cornerDepth5.txt


## References

Korf, R. E. 1985. Depth.first iterative.deepening, an optimal admissible tree search. Artificial Intelligence, 27.1, 97.109.

Korf, R. E. 1997. Finding optimal solutions to Rubiks Cube using pattern databases. AAAI/IAAI, 700.705.

