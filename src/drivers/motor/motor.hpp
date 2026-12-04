#ifndef MOTOR_H
#define MOTOR_H


#include <cstdint>

namespace Driver::Motor {

    enum class State {
        IDLE,
        OFF,
        ON
    };


    struct TypeDef {
        uint8_t value[4];
    };


    void Init(Motor::TypeDef*);

    void Set(const Motor::TypeDef*);

    void Update(const Motor::TypeDef*);

    void Write(const std::uint_fast8_t n, const std::uint_fast8_t val);

    void Reset(Motor::TypeDef*);

}

#endif // MOTOR_H
