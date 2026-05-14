# Simple build script for MWIS-Solver
# Usage: ./build.ps1

g++ -O3 -I include src/main.cpp src/graph.cpp src/preprocess.cpp src/greedy.cpp src/local_search.cpp src/solution.cpp src/annealing.cpp -o mwis_solver
if ($?) {
    Write-Host "Build successful! Run with: ./mwis_solver < input.txt" -ForegroundColor Green
} else {
    Write-Host "Build failed." -ForegroundColor Red
}
