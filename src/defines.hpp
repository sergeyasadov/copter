#pragma once

#include <stm32f103xb.h>

#define TICKS_TO_US(x)  (((x) - 992) * 5 / 8 + 1500)
#define US_TO_TICKS(x)  (((x) - 1500) * 8 / 5 + 992)
