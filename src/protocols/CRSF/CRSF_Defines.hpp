#pragma once

#include <cstdint>
#include <array>


namespace CRSF {
    namespace Defines {
        namespace Ranges {
            inline constexpr auto max = 1811;
            inline constexpr auto min = 172;
            inline constexpr auto mid = (max + min) / 2;
        }

        namespace Size {
            inline constexpr auto data = 16;
            inline constexpr auto frame = 64;
            inline constexpr auto buffer = 256;
        }

        namespace Offset {
            inline constexpr auto sync_byte = 0;
            inline constexpr auto frame_length = 1;
            inline constexpr auto type = 2;
            inline constexpr auto payload = 3;
        }

        inline constexpr auto sync_byte = 0xC8;
        inline constexpr auto type_rc_channels = 0x16;
        inline constexpr auto mask = (Size::buffer - 1UL);
        inline constexpr auto rc_frame_length = 24; // Type (1) + Payload (22) + CRC8 (1)

    }

}
