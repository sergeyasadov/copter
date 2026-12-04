#include "motor.hpp"
#include "TIM1.h"
#include <cstddef>



namespace Driver {


void Motor::Init(Motor::TypeDef* m) {
    TIM1_GPIO_Init();
    TIM1_Init();

    Motor::Reset(m);
}


void Motor::Update(const Motor::TypeDef* m) {
    for(uint_fast8_t i = 0; i < 4; i++) {
        TIM1_CH_Set(i, m->value[i]);
    }
}


void Motor_Write(const uint_fast8_t n, const uint_fast8_t val) {
    TIM1_CH_Set(n, val);
}


void Motor::Reset(Motor::TypeDef* m) {
    *m = {0};
    Motor::Update(m);
}

}
