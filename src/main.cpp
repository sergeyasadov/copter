#include "defines.hpp"

// #include "drivers/MPU9250/MPU9250.h"
#include "drivers/motor/motor.hpp"
#include "drivers/CRSF/CRSF_Receiver.hpp"
#include "protocols/CRSF/CRSF.hpp"
#include "protocols/CRSF/CRSF_Defines.hpp"
// #include "debug/debug.h"
// #include "debug/status.h"
#include "utils/delay.hpp"
#include "utils/clock_config.hpp"
#include "utils/math.hpp"
// #include "utils/timers/TON/TON.h"

#include <cstdint>
#include <cstddef>
#include <algorithm>


int main(void) {
    System::ClockConfig::Init::HSE_72MHz();
    Utils::Delay::Ms(1024);

    // Debug_Init();

    auto crsf_receiver = Driver::CRSF::Receiver();
    auto motor = Driver::Motor();

    while(1) {
        if(crsf_receiver.read()) {
            const auto& crsf_protocol = crsf_receiver.protocol();
            const auto& motors_values = crsf_protocol.ConvertChannels();

            // Debug_Log(STATUS_OK, NULL);

            // DebugLogf(STATUS_OK, "%u\t%u\t%u\t%u\t\t%u\t%u\t%u\t%u",
            //     motor.value[0],
            //     motor.value[1],
            //     motor.value[2],
            //     motor.value[3],
            //     crsf.data[0],
            //     crsf.data[1],
            //     crsf.data[2],
            //     crsf.data[3]
            // );

            if(crsf_protocol.is_armed()) {
                motor.reset();
            }
            else {
                motor.update(motors_values);
            }


        }
    }
}



// volatile uint32_t* __RESTRICT const SOFTREBOOT = (volatile uint32_t*)(0x20004FFC);

//
//
// int main(void) {
//     ClockConfig_72MHz_HSE();
//
//     delay_ms(2000);
//
//     RCC->APB2ENR |= RCC_APB2ENR_IOPBEN;
//     RCC->APB2ENR |= RCC_APB2ENR_AFIOEN;
//
//     AFIO->MAPR = (AFIO->MAPR & ~AFIO_MAPR_SWJ_CFG) | AFIO_MAPR_SWJ_CFG_JTAGDISABLE;
//
//
//     DebugInit();
//     DebugLog(STATUS_EXCEPTION, "");
//     HardFault_Log();
//
//
//     // struct CRSF_TypeDef crsf;
//     // CRSF_Init(&crsf);
//     // uint16_t crsf_data[64];
//     // char buf[32];
//     // debug_log(STATUS_OK, "CRSF Init");
//
//     // MPU9250_Init();
//
//
//     // if(*SOFTREBOOT != 1) {
//     //     DebugLog(STATUS_EXCEPTION, "Software system reset");
//     //     delay_ms(1);
//     //     *SOFTREBOOT = 1;
//     //     NVIC_SystemReset();
//     // }
//     // *SOFTREBOOT = 0;
//
//
// //     DebugLogf(STATUS_OK, "ID = %x", MPU9250_Read(0x70));
// //     DebugLogf(STATUS_OK, "ID = %x", MPU9250_Read(0x6A));
//
// //     GPIOA->BSRR = (1UL << (7)) | (1UL << (5));
//     // GPIOA->BSRR = (1UL << (7 + 16)) | (1UL << (5 + 16));
//
//
//    // uint32_t got = 1;
//     while (1) {
//         DebugLog(STATUS_ERROR, "ERROR");
//         // DebugLogf(STATUS_OK, "%u", MPU9250_ReadReg(0x75));
//         // DebugLogf(STATUS_OK, "%u", MPU9250_ReadReg(0x6B));
//         delay_ms(1000);
//         DebugLog(STATUS_OK, "OK");
//         delay_ms(50);
//
//         // if(CRSF_Receive(&crsf) == STATUS_CRSF_RECEIVED) {
//         //     got = 1;
//         // }
//         // if(got) {
//         //     CRSF_DecodeChannels(&crsf, crsf_data);
//         //     snprintf(buf, sizeof(buf), "%u\t%u\t%u\t%u\t%u",
//         //         crsf_data[0],
//         //         crsf_data[1],
//         //         crsf_data[2],
//         //         crsf_data[3],
//         //         crsf_data[4]
//         //     );
//         //     debug_log(STATUS_OK, buf);
//         //     got = 0;
//         // }
//     }
// }
