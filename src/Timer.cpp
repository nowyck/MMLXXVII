#include "Timer.h"

Timer::Timer() : last_(std::chrono::steady_clock::now()) {}

float Timer::Tick() {
    const auto now = std::chrono::steady_clock::now();
    const auto delta = std::chrono::duration<float>(now - last_).count();
    last_ = now;
    return delta;
}
