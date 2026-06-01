#include <iostream>
// #include <cstdint>

#include "../include/constants.h"
#include "../include/memory.h"
#include "../include/registers.h"
#include "../include/opcode.h"


void BR(u16 inst) {
	u16 PCoffset9 = SEXT((inst & offset9), 9);
	u16 inst_condition = (inst >> 9) & 0x0007;
	u16 current_cond_state = REG[psr] & 0x0007;
	if ((inst_condition & current_cond_state)) {
		REG[pc] = static_cast<u16>(REG[pc] + PCoffset9);
	}
}

void ADD(u16 inst) {
    u16 DR = R_DR(inst);
    u16 SR1 = R_SR1(inst);
    if (immediate(inst)) {
        u16 imm5 = SEXT(R_imm5(inst), 5);
        REG[DR] = REG[SR1] + imm5;
    }
    else {
        u16 SR2 = R_SR2(inst);
        REG[DR] = REG[SR1] + REG[SR2];
    }
    setcc(DR);
}

void AND(u16 inst) {
    u16 DR = R_DR(inst);
    u16 SR1 = R_SR1(inst);
    if (immediate(inst)) {
        u16 imm5 = SEXT(R_imm5(inst), 5);
        REG[DR] = REG[SR1] & imm5;
    }
    else {
        u16 SR2 = R_SR2(inst);
        REG[DR] = REG[SR1] & REG[SR2];
    }
    setcc(DR);
}

void NOT(u16 inst) {
    u16 DR = R_DR(inst);
    u16 SR = R_SR1(inst);
    REG[DR] = ~REG[SR];
    setcc(DR);
}

void LD(u16 inst) {
    u16 DR = R_DR(inst);
    u16 PCoffset9 = SEXT((inst & offset9), 9);
    REG[DR] = memory[REG[pc] + PCoffset9];
    setcc(DR);
}

void LDI(u16 inst) {
    u16 DR = R_DR(inst);
    u16 PCoffset9 = SEXT((inst & offset9), 9);
    REG[DR] = memory[memory[REG[pc] + PCoffset9]];
    setcc(DR);
}

void LDR(u16 inst) {
    u16 DR = R_DR(inst);
    u16 BaseR = R_BaseR(inst);
    u16 Offset6 = SEXT((inst & offset6), 6);
    REG[DR] = memory[REG[BaseR] + Offset6];
    setcc(DR);
}

void LEA(u16 inst) {
    u16 DR = R_DR(inst);
    u16 PCoffset9 = SEXT((inst & offset9), 9);
    REG[DR] = REG[pc] + PCoffset9;
    setcc(DR);
}

void ST(u16 inst) {
    u16 SR = R_DR(inst);
    u16 PCoffset9 = SEXT((inst & offset9), 9);
    memory[REG[pc] + PCoffset9] = REG[SR];
}

void STI(u16 inst) {
    u16 SR = R_DR(inst);
    u16 PCoffset9 = SEXT((inst & offset9), 9);
    memory[memory[REG[pc] + PCoffset9]] = REG[SR];
}

void STR(u16 inst) {
    u16 SR = R_DR(inst);
    u16 BaseR = R_BaseR(inst);
    u16 Offset6 = SEXT((inst & offset6), 6);
    memory[REG[BaseR] + Offset6] = REG[SR];
}

void JMP(u16 inst) {
    u16 BaseR = R_BaseR(inst);
    REG[pc] = REG[BaseR];
}

void JSR(u16 inst) {
    REG[r7] = REG[pc];
    if (bit11(inst)) { 
        u16 PCoffset11 = SEXT((inst & offset11), 11);
        REG[pc] = REG[pc] + PCoffset11;
    }
    else {
        u16 BaseR = R_BaseR(inst);
        REG[pc] = REG[BaseR];
    }
}

void RTI(u16 inst) {

}

void TRAP(u16 inst) {
	REG[r7] = REG[pc];
	u16 vec8 = ZEXT(inst, 8);
	switch(vec8) {
		case trap_vec::vGETC : GETC();	break;
		case trap_vec::vOUT  : OUT();	break;
		case trap_vec::vPUTS : PUTS();	break;
		case trap_vec::vIN	 : IN();	break;
		case trap_vec::vPUTSP: PUTSP();	break;
		case trap_vec::vHALT : HALT();	break;
	}
	// REG[pc] = REG[r7];
}

void GETC() {
	char a{};
	std::cin >> a;
	u16 b = static_cast<u16>(a);
	REG[r0] = ZEXT(a, 8);
}

void OUT() {
	std::cout << static_cast<char>(ZEXT(REG[r0], 8)) << '\n';
}

void PUTS() {
	u16 addr = REG[r0];
	while(memory[addr]){
		std::cout << static_cast<char>(ZEXT(memory[addr], 8)); // since ascii are stored in 8 bits, some garbage bit after can cause problesm;
		addr++;
	}
	std::cout << '\n';
}

void IN() {
	std::cout << "enter a single character: ";
	char reg_buf{};
	std::cin >> reg_buf;
	REG[r0] = static_cast<u16>(ZEXT(reg_buf, 8));
	setcc(r0);
}

void PUTSP() {
	u16 addr = REG[r0];
	while (memory[addr]) {
		char ch1 = ZEXT(memory[addr] & 0x00FF, 8);
		char ch2 = ZEXT((memory[addr] & 0xFF00) >> 8, 8);
		std::cout << ch1; 
		if (ch2) std::cout << ch2;
		addr++;
	}
	std::cout << '\n';
}

void HALT() {
	run = false;
}

void RES(u16 inst) {
	std::cout << "Unreserved opcode used";
}

void OPEXEC(u16 inst) {
    u16 opcode = OPCODE(inst);
    switch (opcode) {
        case OP_BR  :   BR(inst); break;
        case OP_ADD :  ADD(inst); break;
        case OP_LD  :   LD(inst); break;
        case OP_ST  :   ST(inst); break;
        case OP_JSR :  JSR(inst); break;
        case OP_AND :  AND(inst); break;
        case OP_LDR :  LDR(inst); break;
        case OP_STR :  STR(inst); break;
        case OP_RTI :  RTI(inst); break;
        case OP_NOT :  NOT(inst); break;
		case OP_LDI :  LDI(inst); break;
		case OP_STI :  STI(inst); break;
        case OP_JMP :  JMP(inst); break;
        case OP_RES :  RES(inst); break;
        case OP_LEA :  LEA(inst); break;
        case OP_TRAP: TRAP(inst); break;
        default: 
            std::cout << "not an actual opcode, or something is wrong\n";
    }
}
