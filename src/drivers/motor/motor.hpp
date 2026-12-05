#pragma  once

#include <cstdint>
#include <concepts>
#include <span>


namespace Driver {

    template <auto Value, auto Min, auto Max>
    concept InRange = (Value >= Min && Value <= Max);

    struct Motor {
        enum class State {
            IDLE,
            OFF,
            ON
        };

        explicit Motor() noexcept;

        template<std::uint32_t Channel>
            requires InRange<Channel, 0, 3>
        void set(std::uint_fast8_t) noexcept;

        void reset() noexcept;

        void update(std::span<const std::uint_fast8_t> values) noexcept;
    };

}

#include "motor.tpp"
