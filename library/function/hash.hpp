#pragma once

#include <chrono>
#include <random>

namespace nosulib{
    struct hash{
        static uint64_t splitmix64(uint64_t x){
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }

        size_t operator()(uint64_t x) const {
            return splitmix64(x);
        }
    };

    
    struct safetyhash{
        static uint64_t splitmix64(uint64_t x){
            x += 0x9e3779b97f4a7c15;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
            x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
            return x ^ (x >> 31);
        }

        size_t operator()(uint64_t x) const {
            static const uint64_t fixed_random = std::chrono::steady_clock::now().time_since_epoch().count();
            return splitmix64(x + fixed_random);
        }
    };
}



/**
 * @brief ハッシュ関数
 */