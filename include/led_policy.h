#pragma once
#include <cstdint>
namespace led_policy {
constexpr uint32_t TEST_MS=4000;
inline uint32_t testColor(uint32_t elapsed){
 switch(elapsed/800){case 0:return 0xff0000;case 1:return 0x00ff00;case 2:return 0x0000ff;case 3:return 0xa0a0a0;default:return 0;}
}
}
