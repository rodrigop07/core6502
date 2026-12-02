#include <iostream>
#include <fstream>
#include <iomanip>
#include "Bus.hpp"
#include "CPU6502.hpp"

int main(){
    Bus bus;
    CPU6502 cpu;
    cpu.connectBus(&bus);

    // carrega o binário na RAM
    std::ifstream file("tests/6502_functional_test.bin", std::ios::binary);
    if(!file.is_open()){
        std::cerr << "Erro ao abrir tests/6502_functional_test.bin\n";
        return 1;
    }

    file.read(reinterpret_cast<char*>(bus.ram.data()), bus.ram.size());
    file.close();

    // reseta a CPU e aponta o PC para o início do teste ($0400)
    cpu.reset();
    while(!cpu.complete()){
        cpu.clock();
    }
    cpu.pc = 0x0400;

    std::cout << "Rodando Klaus Dormann 6502 Functional Test\n";

    uint64_t instructions = 0;
    const uint64_t MAX_INSTRUCTIONS = 100000000;

    while(instructions < MAX_INSTRUCTIONS){
        uint16_t prev_pc = cpu.pc;

        do{
            cpu.clock();
        }while(!cpu.complete());

        instructions++;

        if(cpu.pc == prev_pc){
            std::cout << "Trap detectado depois de " << instructions << " instrucoes\n";
            std::cout << "PC parou em: $" << std::hex << std::setw(4) << std::setfill('0') << cpu.pc << "\n";
            std::cout << "A: $" << std::setw(2) << (int)cpu.a
                      << " | X: $" << std::setw(2) << (int)cpu.x
                      << " | Y: $" << std::setw(2) << (int)cpu.y
                      << " | SP: $" << std::setw(2) << (int)cpu.stkp
                      << " | Status: $" << std::setw(2) << (int)cpu.status << "\n";

            if(cpu.pc == 0x3469){
                std::cout << "\n>>> Sucesso, o teste do Klaus dormann passou sem erros <<<\n";
                return 0;
            }else{
                std::cout << "\n>>> ERRO. Consulte o endereco $" << std::hex << cpu.pc << " em tests/6502_functional_test.lst para ver qual teste falhou <<<\n";
                return 1;
            }
        }
    }

    std::cout << "Limite de instrucoes atingido sem atingir um trap (PC atual: $" << std::hex << cpu.pc << ")\n";
    return 1;
}