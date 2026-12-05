#pragma once

#include "../../protocols/CRSF/CRSF_Defines.hpp"
#include "../../protocols/CRSF/CRSF.hpp"

#include <cstdint>
#include <array>
#include <span>


namespace Driver::CRSF {

    struct Receiver {
        explicit Receiver() noexcept;

        Receiver(const Receiver&) = delete;
        Receiver& operator=(const Receiver&) = delete;
        Receiver(Receiver&&) = delete;
        Receiver& operator=(Receiver&&) = delete;

        [[nodiscard]] bool read() noexcept;
        [[nodiscard]] constexpr const ::CRSF::Protocol& protocol() const noexcept;

    private:
        static_assert(::CRSF::Defines::Size::buffer >= 2);
        static_assert(::CRSF::Defines::Size::buffer <= 65535);
        static_assert((::CRSF::Defines::Size::buffer & (::CRSF::Defines::Size::buffer - 1u)) == 0);


        [[nodiscard]] bool feed(std::uint8_t byte) noexcept;

        volatile std::uint8_t rx_buffer[::CRSF::Defines::Size::buffer];
        ::CRSF::Protocol crsf_protocol;
        std::uint_fast16_t rx_tail = 0;
        std::uint_fast8_t feed_pos = 0;
        std::uint_fast8_t feed_skip = 0;
    };



}


// void CRSF_Receiver_Init(struct CRSF_TypeDef*);
//
// uint32_t CRSF_Receiver_Read(struct CRSF_TypeDef*);


#include "CRSF_Receiver.tpp"
