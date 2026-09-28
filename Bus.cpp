#include "Bus.hpp"

Bus::Bus(){
    ram.fill(0x00);
}

Bus::~Bus(){
    
}

void Bus::cpuWrite(uint16_t addr, uint8_t data){
    Bus::ram[addr] = data;
}

uint8_t Bus::cpuRead(uint16_t addr, bool bReadOnly){
    (void)bReadOnly;
    return Bus::ram[addr];
}