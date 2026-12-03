#ifndef _TIME_H
#define _TIME_H

#include <cstdint>
#include <chrono>


struct TIME {
    std::uint64_t frameCounter;
    double deltatime;
    std::chrono::_V2::steady_clock::time_point reftime;
};

#endif