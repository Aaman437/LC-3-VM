#pragma once 

#include "constants.h"

#include <array>
#include <fstream>

inline std::array<u16, MAX_MEM>memory;

// perform big endian swaps on read hex;
u16 swap16(u16 code);

// opens the give file
void openfile(const char* filename);

// stores the 16 bits hex value form the file to memory;
void readToMem(std::ifstream& file);

// this initializes the memory with value 0 so there is are no garbage vlaues causing 
// problems;
void mem_init();
