#pragma once

#include "../defines.hpp"

#include <cstdint>


extern "C" std::uint32_t SysTick_Get(void);


namespace Utils::Delay {

    inline void Ms(const std::uint32_t ms) {
        const std::uint32_t start = SysTick_Get();
        while((SysTick_Get() - start) < ms) {
            __NOP();
        }
    }

}
