#pragma once

#include "CRSF_Receiver.hpp"

#include "../../protocols/CRSF/CRSF_Defines.hpp"
#include "../../protocols/CRSF/CRSF.hpp"
#include "../../defines.hpp"
#include "../../iodefs.hpp"
#include "../../status.h"

#include <cstring>


namespace Driver::CRSF {

    inline Receiver::Receiver() noexcept {
        RCC->AHBENR = RCC->AHBENR | RCC_AHBENR_DMA1EN;
        RCC->APB2ENR = RCC->APB2ENR | RCC_APB2ENR_USART1EN
            | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN;

        AFIO->MAPR = AFIO->MAPR | AFIO_MAPR_USART1_REMAP;

        USART1->CR1 = 0;
        USART1->CR2 = 0;
        USART1->CR3 = 0;

        DMA1_Channel5->CCR = DMA1_Channel5->CCR & ~DMA_CCR_EN;
        DMA1_Channel5->CCR = DMA_CCR_CIRC | DMA_CCR_MINC;
        DMA1->IFCR = DMA_IFCR_CGIF5;
        DMA1_Channel5->CPAR = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(&USART1->DR)
        );
        DMA1_Channel5->CMAR = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(this->rx_buffer)
        );
        DMA1_Channel5->CNDTR = ::CRSF::Defines::Size::buffer;

        GPIOB->CRL = (GPIOB->CRL
            & ~((GPIO_CRL_CNF6 | GPIO_CRL_MODE6)
                | (GPIO_CRL_CNF7 | GPIO_CRL_MODE7)))
            | (GPIO_CRL_CNF6_1 | GPIO_CRL_MODE6) | GPIO_CRL_CNF7_0;


        USART1->BRR = 0xAB;

        DMA1_Channel5->CCR = DMA1_Channel5->CCR | DMA_CCR_EN;
        USART1->CR3 = USART_CR3_DMAR;
        USART1->CR1 = USART_CR1_UE | USART_CR1_RE;
    }


    [[nodiscard]] inline bool Receiver::feed(std::uint8_t byte) noexcept {
            if(this->feed_skip) {
                --this->feed_skip;
                return false;
            }

            if(this->feed_pos == 0) {
                if(byte == ::CRSF::Defines::sync_byte) {
                    this->crsf_protocol.frame[this->feed_pos++] = byte;
                }
                return false;
            }

            this->crsf_protocol.frame[this->feed_pos++] = byte;

            if(this->feed_pos == 2) {
                if(byte < 2 || byte > 62) {
                    this->feed_pos = 0;

                    if(byte == ::CRSF::Defines::sync_byte) {
                        this->crsf_protocol.frame[this->feed_pos++] = byte;
                    }
                }
                else if(byte != ::CRSF::Defines::rc_frame_length) {
                    this->feed_skip = byte;
                    this->feed_pos = 0;
                }
                return false;
            }

            constexpr std::size_t frame_len = ::CRSF::Defines::rc_frame_length;

            if(this->feed_pos != frame_len + 2u) {
                return false;
            }

            this->feed_pos = 0;

            if(this->crsf_protocol.frame[2] != ::CRSF::Defines::type_rc_channels) {
                return false;
            }

            const auto crc_data = std::span<const std::uint8_t>{
                this->crsf_protocol.frame
            }.subspan<2, frame_len - 1u>();

            const auto received_crc = this->crsf_protocol.frame[frame_len + 1u];

            if(::CRSF::Protocol::CRC8_Get(crc_data) != received_crc) {
                return false;
            }

            this->crsf_protocol.DecodeChannels();
            return true;
        }

    [[nodiscard]] inline bool Receiver::read() noexcept {
        constexpr auto mask = ::CRSF::Defines::Size::buffer - 1u;

        const auto head = (::CRSF::Defines::Size::buffer
            - DMA1_Channel5->CNDTR) & mask;

        while(this->rx_tail != head) {
            const std::uint8_t byte = this->rx_buffer[this->rx_tail];
            this->rx_tail = (this->rx_tail + 1u) & mask;

            if(this->feed(byte)) {
                return true;
            }
        }
        return false;
    }


    [[nodiscard]] constexpr const ::CRSF::Protocol& CRSF::Receiver::protocol() const noexcept {
        return this->crsf_protocol;
    }


}
