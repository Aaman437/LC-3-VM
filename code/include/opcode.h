#pragma once 

#include "../include/constants.h"

enum : u16 {
    OP_BR = 0x0000, /* branch */
    OP_ADD,         /* add  */
    OP_LD,          /* load */
    OP_ST,          /* store */
    OP_JSR,         /* jump register */
    OP_AND,         /* bitwise and */
    OP_LDR,         /* load register */
    OP_STR,         /* store register */
    OP_RTI,         /* unused */
    OP_NOT,         /* bitwise not */
    OP_LDI,         /* load indirect */
    OP_STI,         /* store indirect */
    OP_JMP,         /* jump */
    OP_RES,         /* reserved (unused) */
    OP_LEA,         /* load effective address */
    OP_TRAP         /* execute trap */
};

// Branch:
void BR(u16 inst);

// ADD:
void ADD(u16 inst);

// Load from memory;
void LD(u16 inst);

// Store to memory;
void ST(u16 inst);

// Jump to register value;
void JSR(u16 inst);

// AND (bitwise AND);
void AND(u16 inst);

// LDR (load form register value);
void LDR(u16 inst);

// STR (Store form register value);
void STR(u16 inst);

//RTI ()
void RTI(u16 inst);

// NOT (bitwise NOT);
void NOT(u16 inst);

// LDI (load indirectly) 
void LDI(u16 inst);

// STI 
void STI(u16 inst);

// JMP 
void JMP(u16 inst);

// RES;
void RES(u16 inst);

// LEA 
void LEA(u16 inst);

// TRAP 
void TRAP(u16 inst);

// execute the propor operation based on the opcode present; 
void OPEXEC(u16 inst); 

// Trap vector table: 

enum trap_vec : u16 {
	vGETC = 0x20,
	vOUT  = 0x21,
	vPUTS = 0x22,
	vIN   = 0x23,
	vPUTSP= 0x24,
	vHALT = 0x25
};

void GETC();
void OUT();
void PUTS();
void IN();
void PUTSP();
void HALT();
