#include <iostream>
#include <iomanip>
#include "Bus.hpp"
#include "CPU6502.hpp"

void printCPU(const CPU6502& cpu){
    std::cout << "PC: $" << std::hex << std::setw(4) << std::setfill('0') << (int)cpu.pc
        << " | A: $" << std::setw(2) << (int)cpu.a
        << " | X: $" << std::setw(2) << (int)cpu.x
        << " | Y: $" << std::setw(2) << (int)cpu.y
        << " | SP: $" << std::setw(2) << (int)cpu.stkp
        << " | Flags: "
        << (cpu.getFlag(FLAGS6502::N) ? "N" : ".")
        << (cpu.getFlag(FLAGS6502::V) ? "V" : ".")
        << (cpu.getFlag(FLAGS6502::U) ? "U" : ".")
        << (cpu.getFlag(FLAGS6502::B) ? "B" : ".")
        << (cpu.getFlag(FLAGS6502::D) ? "D" : ".")
        << (cpu.getFlag(FLAGS6502::I) ? "I" : ".")
        << (cpu.getFlag(FLAGS6502::Z) ? "Z" : ".")
        << (cpu.getFlag(FLAGS6502::C) ? "C" : ".")
        << "\n";
}

int main(){
    std::cout << "Teste emulador 6502\n";

    Bus bus;
    CPU6502 cpu;
    cpu.connectBus(&bus);

    bus.ram[0xFFFC] = 0x00;
    bus.ram[0xFFFD] = 0x80;

    const uint8_t program[] = {
        0xA2, 0x05,
        0x8A,
        0x9D, 0x00, 0x02,
        0xCA,
        0xD0, 0xF9,
        0xEA
    };

    for(size_t i = 0; i <sizeof(program); i++){
        bus.ram[0x8000 + i] = program[i];
    }

    std::cout << "[1] executando reset...\n";
    cpu.reset();
    while(!cpu.complete()){
        cpu.clock();
    }
    printCPU(cpu);
    std::cout << "[2] Executando Loop\n";
    
    while (cpu.pc < 0x800A) {
        do {
            cpu.clock();
        } while (!cpu.complete());
        printCPU(cpu);
    }
    std::cout << "\n[3] Verificando valores gravados na RAM ($0201 a $0205):\n";
    for (uint16_t addr = 0x0201; addr <= 0x0205; addr++) {
        std::cout << "  RAM[$" << std::hex << std::setw(4) << std::setfill('0') << addr << "] = $"
                  << std::setw(2) << (int)bus.cpuRead(addr) << "\n";
    }

    return 0;
}