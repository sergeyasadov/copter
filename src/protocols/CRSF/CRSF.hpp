#pragma once

#include "../../utils/math.hpp"

#include "CRSF_Defines.hpp"

#include <span>
#include <cstdint>
#include <utility>

namespace CRSF {

    struct Protocol {

        [[gnu::always_inline]] constexpr void DecodeChannels() noexcept;

        [[nodiscard]] constexpr std::array<std::uint_fast8_t, 4> ConvertChannels() const noexcept;

        [[nodiscard]] static constexpr std::uint8_t CRC8_Get(std::span<const std::uint8_t> data) noexcept;

        [[nodiscard]] constexpr bool is_armed() const noexcept;


        std::array<uint16_t, Defines::Size::data> data{};
        std::array<uint8_t, Defines::Size::frame> frame;
    private:
        template<std::size_t... Is>
        [[gnu::always_inline]] constexpr void DecodeChannels(
            std::index_sequence<Is...>
        ) noexcept;
    };

}

#include "CRSF.tpp"
