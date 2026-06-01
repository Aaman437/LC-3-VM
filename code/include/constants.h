#pragma once

#include <cstdint>

typedef uint16_t u16;

#include "registers.h"

// defines the maximum amount of memory possible in lc3
inline constexpr uint32_t MAX_MEM = (1 << 16);
// origin position of the instruction;
inline u16 origin{};

inline u16 OPCODE(u16 code) { return (code >> 12) & 0x000f; }

inline u16 R_DR(u16 code) { return (code >> 9) & 0x0007; }

inline u16 R_SR1(u16 code) { return (code >> 6) & 0x0007; }

inline u16 R_SR2(u16 code) { return (code & 0x0007); }

inline u16 R_imm5(u16 code) { return (code & 0x001f); }

inline bool run; // determines if the program should stop or not; 

inline bool immediate(u16 code) { 
    if ((code >> 5) & 0x0001) return true;
    return false;
}

inline u16 R_BaseR(u16 code) { return (code >> 6) & 0x0007; }

inline u16 bit11(u16 code) { return (code >> 11) & 0x0001; }

// sign extend the value for proper ADDition, AND operation ect;
inline u16 SEXT(u16 x, int bitcount) {
    if((x >> (bitcount - 1)) & 0x0001) 
        return (x | static_cast<u16>(0xFFFFu << bitcount));
    return x; 
}

inline u16 ZEXT(u16 x, int bitcount) {
	return (x & static_cast<u16>((1u << bitcount) - 1));
}

// set the condition state of according to the value stored in the destination reg
inline void setcc(u16 regIndx) {
    // first remove the previous set psrition:
    REG[psr] &= static_cast<u16>(~0x0007);
    int16_t temp = static_cast<int16_t>(REG[regIndx]);
    // just to make it look full
    if(temp < 0) REG[psr] |= condFlag::negative;
    else if (temp > 0) REG[psr] |= condFlag::positive;
    else REG[psr] |= condFlag::zero;
}

// some offset comprision value 
enum : u16 {
    offset6 = 0x003F,
    offset9 = 0x01FF,
    offset11= 0x07FF
};
