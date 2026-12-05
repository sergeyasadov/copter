#pragma once

#include <cstdint>

namespace Utils::Math {

    template<class RetT>
    constexpr auto linterp(auto x, auto x1, auto x2, auto y1, auto y2) {
        return static_cast<RetT>(
            (y1) + ( (std::int32_t)((x) - (x1)) * ((y2) - (y1)) ) / ((x2) - (x1))
        );
    }

}
