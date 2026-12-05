#pragma once

#include "motor.hpp"

#include <cstdint>
#include <algorithm>
#include <utility>

#include "TIM1.h"


namespace Driver {

    Motor::Motor() noexcept {
        TIM1_GPIO_Init();
        TIM1_Init();

        this->reset();
    }

    template<std::uint32_t Channel>
    requires InRange<Channel, 0, 3>
    void Motor::set(std::uint_fast8_t value) noexcept {
        TIM1_CH_Set(
            Channel,
            std::clamp(
                value,
                static_cast<std::uint_fast8_t>(0),
                static_cast<std::uint_fast8_t>(100)
            )
        );
    }

    void Motor::reset() noexcept {
        [this]<std::uint32_t... Channels>(std::integer_sequence<std::uint32_t, Channels...>){
            (this->set<Channels>(0), ...);
        }(std::make_integer_sequence<std::uint32_t, 4>{});
    }

    void Motor::update(std::span<const std::uint_fast8_t> values) noexcept {
        [this, values]<std::size_t... Is>(std::index_sequence<Is...>) noexcept {
            (this->set<Is>(values[Is]), ...);
        }(std::make_index_sequence<4>{});
    }
}
