#ifndef PLATFORM_STM32F1_UART1_H
#define PLATFORM_STM32F1_UART1_H


#include <stdint.h>

#include "../../defines.h"
#include "../../iodefs.h"


__STATIC_INLINE void UART2_RX_GPIO_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_USART1EN | RCC_APB2ENR_IOPBEN | RCC_APB2ENR_AFIOEN;

    GPIOB->CRL = (GPIOB->CRL & ~((GPIO_CRL_CNF6 | GPIO_CRL_MODE6) | (GPIO_CRL_CNF7 | GPIO_CRL_MODE7)))
                | (GPIO_CRL_CNF6_1 | GPIO_CRL_MODE6) | (GPIO_CRL_CNF7_0);
}


__STATIC_INLINE void UART2_RX_DMA_Init(volatile uint8_t* rxBuffer, const uint32_t rxBufferSize) {
    RCC->AHBENR |= RCC_AHBENR_DMA1EN;
    AFIO->MAPR |= AFIO_MAPR_USART1_REMAP;

    DMA1_Channel5->CCR &= ~DMA_CCR_EN;
    DMA1_Channel5->CCR |= DMA_CCR_CIRC | DMA_CCR_MINC;
    DMA1_Channel5->CPAR = (uint32_t)&(USART1->DR);
    DMA1_Channel5->CMAR = (uint32_t)rxBuffer;
    DMA1_Channel5->CNDTR = rxBufferSize;
    DMA1_Channel5->CCR |= DMA_CCR_EN;
}


__STATIC_INLINE void UART2_RX_Init(volatile uint8_t* rxBuffer, const uint32_t rxBufferSize) {
    UART2_RX_GPIO_Init();
    UART2_RX_DMA_Init(rxBuffer, rxBufferSize);

    USART1->BRR = 0xAB; // 115200

    USART1->CR1 |= USART_CR1_UE | USART_CR1_RE;
    USART1->CR3 |= USART_CR3_DMAR;
}


__STATIC_INLINE uint_fast16_t UART1_RX_GetHead(const uint16_t size) {
    return (uint_fast16_t)(
        (size - DMA1_Channel5->CNDTR) & ((uint32_t)(size) - 1UL)
    );
}


#endif // PLATFORM_STM32F1_UART1_H
