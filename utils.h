#ifndef UTILS_H
#define UTILS_H

#include <chrono>
#include <iostream>
#include <random>

/**
 * Timer class to keep track of execution time.
 * Essential for meeting that 5-minute hackathon deadline!
 */
class Timer {
public:
    Timer() : start_time(std::chrono::steady_clock::now()) {}

    double elapsed() const {
        auto now = std::chrono::steady_clock::now();
        return std::chrono::duration<double>(now - start_time).count();
    }

    void reset() {
        start_time = std::chrono::steady_clock::now();
    }

private:
    std::chrono::steady_clock::time_point start_time;
};

/**
 * Fast I/O helpers. 
 * Because when N=200,000, every millisecond counts.
 */
inline void fast_io() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
}

/**
 * Global Random Number Generator.
 * Using mt19937 for high-quality randomness in Simulated Annealing.
 */
inline std::mt19937& get_rng() {
    static std::mt19937 rng(std::chrono::steady_clock::now().time_since_epoch().count());
    return rng;
}

#endif // UTILS_H
