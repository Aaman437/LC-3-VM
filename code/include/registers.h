#pragma once 

#include <array>
#include <cstdint>

#include "constants.h"

enum : u16 {
    r0 = 0x0000, r1, r2, r3, r4, r5, r6, r7, // all the general purpose registers;
    pc,                                      // register for program counter;
    psr,                                    // register for condition states like negitive zero or positive
    count                                    // counts all the present register; 
};

enum condFlag : u16 {
    positive = 0b0001,  // positive register condition value
    zero     = 0b0010,  // zero     register condition value
    negative = 0b0100   // negitive register condition value
};

// actual registers are this, they compute and store the value; 
inline std::array<u16, count> REG;

