#include <iostream>

#include "../include/constants.h"
#include "../include/opcode.h"
#include "../include/memory.h"
#include "../include/registers.h"

int main(const int argc, const char* argv[]) {
	run = true;
	mem_init();
	for(int i = 1; i < argc; i++) {
		openfile(argv[i]);
		std::cout << "File number " << i << " is open;\n";
		REG[pc] = origin;
		while(run){
			u16 instruction_buf = memory[REG[pc]];
			// std::cout << "instruction_buffer is 0x" << std::hex << instruction_buf << "\n";
			REG[pc]++;
			OPEXEC(instruction_buf);
		}
	}
	return 0;
}
