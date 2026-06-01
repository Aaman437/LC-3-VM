#include <array>
#include <fstream>
#include <iostream>

#include "../include/memory.h"

// performs big endian swaps on the read hex value; 
u16 swap16(u16 code) {
    return ((code << 8) & 0xff00) | ((code >> 8) & 0x00ff);
}

// open the file
void openfile(const char *filename) {
    std::ifstream file(filename, std::ios::binary);

    if(!file.is_open()) {
        std::cout << "file not found, or could not be opened;\n";
    }
    readToMem(file);
}

// read / load / store all the 16 bits hex value in memory;
void readToMem(std::ifstream &file) {
    file.read(reinterpret_cast<char*>(&origin), sizeof(u16));
    origin = swap16(origin);
    std::cout << ".ORIG = 0x" << std::hex << origin << "\n";
    uint32_t current_pos = origin;
    while(file.read(reinterpret_cast<char*>(&memory[current_pos]), sizeof(u16))) {
        if (current_pos == MAX_MEM) {
            std::cout << "memory is completely full\n";
            break;
        }
        memory[current_pos] = swap16(memory[current_pos]);
        ++current_pos;
    }
}

void mem_init() {
	uint32_t i = 0; 
	while (i < MAX_MEM) {
		memory[i] = 0x0000;
		i++;
	}
}
