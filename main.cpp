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

    bus.ram[0x8000] = 0xA9;
    bus.ram[0x8001] = 0x42;
    bus.ram[0x8002] = 0xEA;

    std::cout << "[1] executando reset...\n";
    cpu.reset();

    while(!cpu.complete()){
        cpu.clock();
    }
    std::cout << "Apos o Reset (esperado PC=$8000, A=$00):\n";
    printCPU(cpu);
    std::cout << "\n";

    std::cout << "[2] Executando 'LDA #$42'...\n";
    do {
        cpu.clock();
    } while (!cpu.complete());
    std::cout << "Apos LDA #$42 (esperado PC=$8002, A=$42):\n";
    printCPU(cpu);
    std::cout << "\n";
    // 5. Executa a segunda instrução (NOP)
    std::cout << "[3] Executando 'NOP'...\n";
    do {
        cpu.clock();
    } while (!cpu.complete());
    std::cout << "Apos NOP (esperado PC=$8003, A=$42 inalterado):\n";
    printCPU(cpu);
    std::cout << "\n";

    if(cpu.a == 0x42 && cpu.pc == 0x8003){
        std::cout << "Sucesso";
    }else{
        std::cout << "algo deu errado";
    }
    return 0;
}