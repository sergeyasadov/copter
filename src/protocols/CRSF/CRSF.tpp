#pragma once

#include "CRSF.hpp"
#include "../../utils/math.hpp"

#include <algorithm>
#include <utility>

namespace CRSF::Details {

    inline constexpr std::array<std::uint8_t, 256> p_crsf_crc8tab = []() constexpr {
        std::array<std::uint8_t, 256> table{};

        for(std::size_t i{}; i < table.size(); ++i) {
            auto crc = static_cast<std::uint8_t>(i);

            for(std::uint32_t bit{}; bit < 8; ++bit) {
                crc = static_cast<std::uint8_t>(
                    (static_cast<std::uint32_t>(crc) << 1) ^ ((crc & 0x80u) ? 0xD5u : 0u)
                );
            }
            table[i] = crc;
        }
        return table;
    }();

}

namespace CRSF {

    [[nodiscard]] constexpr std::uint8_t Protocol::CRC8_Get(
        std::span<const std::uint8_t> data
    ) noexcept {
        std::uint8_t crc = 0;

        for(const auto byte : data) {
            crc = Details::p_crsf_crc8tab[crc ^ byte];
        }
        return crc;
    }

    constexpr void Protocol::DecodeChannels() noexcept {
        this->DecodeChannels(std::make_index_sequence<Defines::Size::data>{});
    }

    template<std::size_t... Is>
    constexpr void Protocol::DecodeChannels(std::index_sequence<Is...>) noexcept {
        auto unpack = [this]<std::size_t Index>() constexpr noexcept -> std::uint16_t {
            constexpr std::size_t bit_offset = Index * 11u;
            constexpr std::size_t byte_idx = 3u + bit_offset / 8u;
            constexpr std::size_t bit_shift = bit_offset % 8u;

            std::uint32_t word = static_cast<std::uint32_t>(this->frame[byte_idx])
                | (static_cast<std::uint32_t>(this->frame[byte_idx + 1u]) << 8);

            if constexpr(bit_shift > 5u) {
                word |= static_cast<std::uint32_t>(this->frame[byte_idx + 2u]) << 16;
            }

            return static_cast<std::uint16_t>((word >> bit_shift) & 0x07FFu);
        };

        // Both overloads are forced inline; no outer lambda closure is needed.
        ((this->data[Is] = unpack.template operator()<Is>()), ...);
    }

    [[nodiscard]] constexpr std::array<std::uint_fast8_t, 4>
    Protocol::ConvertChannels() const noexcept {
        using Utils::Math::linterp;

        auto convert = [](std::uint16_t val) constexpr noexcept -> std::int32_t {
            const auto mapped = linterp<std::int32_t>(
                val,
                Defines::Ranges::min, Defines::Ranges::max,
                -50, 50
            );
            return (mapped >= -1 && mapped <= 1) ? 0 : mapped;
        };

        auto mix = [](std::int32_t val) constexpr noexcept -> std::uint_fast8_t {
            return static_cast<std::uint_fast8_t>(std::clamp<std::int32_t>(val, 0, 100));
        };

        const auto throttle = linterp<std::int32_t>(
            this->data[2], Defines::Ranges::min, Defines::Ranges::max, 0, 100
        );
        const auto roll = convert(this->data[0]);
        const auto pitch = convert(this->data[1]);
        const auto yaw = convert(this->data[3]);

        return std::array<std::uint_fast8_t, 4>{
            mix(throttle - roll - pitch - yaw),
            mix(throttle - roll + pitch + yaw),
            mix(throttle + roll + pitch - yaw),
            mix(throttle + roll - pitch + yaw)
        };
    }

    [[nodiscard]] constexpr bool Protocol::is_armed() const noexcept {
        return this->data[4] > 1000u;
    }

}
