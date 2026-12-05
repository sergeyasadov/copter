#ifndef PLATFORM_STM32F1_I2C2_H
#define PLATFORM_STM32F1_I2C2_H


#include "../../defines.h"
#include "../../iodefs.h"


__STATIC_INLINE void I2C2_GPIO_SCL_Set(const uint_fast8_t state) {
    switch(state) {
        case 0: {GPIOB->BRR = GPIO_MPU_I2C2_SCL; return;}
        case 1: {GPIOB->BSRR = GPIO_MPU_I2C2_SCL; return;}
        default: return;
    }
}


__STATIC_INLINE void I2C2_GPIO_SDA_Set(const uint_fast8_t state) {
    switch(state) {
        case 0: { GPIOB->BRR = GPIO_MPU_I2C2_SDA; return; }
        case 1: { GPIOB->BSRR = GPIO_MPU_I2C2_SDA; return; }
        default: return;
    }
}


__STATIC_INLINE void I2C2_GPIO_Init(void) {
    RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
    (void)RCC->APB2ENR;

    GPIOB->BSRR = GPIO_MPU_I2C2_SCL | GPIO_MPU_I2C2_SDA;

    GPIOB->CRH = (GPIOB->CRH & ~((GPIO_CRH_CNF10 | GPIO_CRH_MODE10) | (GPIO_CRH_CNF11 | GPIO_CRH_MODE11)))
        | (GPIO_CRH_CNF10 | GPIO_CRH_MODE10_1)
        | (GPIO_CRH_CNF11 | GPIO_CRH_MODE11_1);
}


__STATIC_INLINE void I2C2_Init(void) {
    RCC->APB1ENR |= RCC_APB1ENR_I2C2EN;
    (void)RCC->APB1ENR;

    RCC->APB1RSTR |= RCC_APB1RSTR_I2C2RST;
    RCC->APB1RSTR &= ~RCC_APB1RSTR_I2C2RST;

    I2C2_GPIO_Init();

    I2C2->CR2 = 36UL;
    I2C2->CCR = I2C_CCR_FS | 30UL;
    I2C2->TRISE = 11UL;
    I2C2->OAR1 = 1UL << 14UL;
    I2C2->CR1 = I2C_CR1_PE;
}


#endif // PLATFORM_STM32F1_I2C2_H
