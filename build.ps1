# Simple build script for MWIS-Solver
# Usage: ./build.ps1

g++ -O3 main.cpp graph.cpp preprocess.cpp greedy.cpp local_search.cpp annealing.cpp solution.cpp -o mwis_solver
if ($?) {
    Write-Host "Build successful! Run with: ./mwis_solver < input.txt" -ForegroundColor Green
} else {
    Write-Host "Build failed." -ForegroundColor Red
}
