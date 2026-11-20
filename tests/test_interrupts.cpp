#include <iostream>
#include <fstream>
#include <iomanip>
#include <array>
#include <cassert>
#include "IBus.hpp"
#include "Bus.hpp"
#include "CPU6502.hpp"


class InterruptBus: public IBus{
public:
    std::array<uint8_t, 64 * 1024> ram{};
    bool irqLine = false;
    bool nmiPending = false;

    void cpuWrite(uint16_t addr, uint8_t data) override{
        if(addr == 0xBFFC){
            uint8_t prev = ram[0xBFFC];
            if(!(prev & 0x02) && (data & 0x02)){
                nmiPending = true;
            }

            irqLine = (data & 0x01) != 0;
        }
        ram[addr] = data;
    }

    uint8_t cpuRead(uint16_t addr, bool bReadOnly = false) override{
        (void)bReadOnly;
        return ram[addr];
    }
};

int run_klaus_interrupt_test(){
    InterruptBus bus;
    CPU6502 cpu;
    cpu.connectBus(&bus);

    std::ifstream file("tests/6502_interrupt_test.bin", std::ios::binary);
    if(!file.is_open()){
        std::cerr << "Erro ao abrir tests/6502_interrupt_test.bin\n";
        return 1;
    }

    file.read(reinterpret_cast<char*>(bus.ram.data()), bus.ram.size());
    file.close();

    cpu.reset();
    while(!cpu.complete())
        cpu.clock();
    cpu.pc = 0x0800;

    std::cout << "[1] Rodando Klaus Dormann 6502 Interrupt Test\n";

    uint64_t instructions = 0;
    uint64_t MAX_INSTRUCTIONS = 100000000;

    while(instructions < MAX_INSTRUCTIONS){
        uint16_t prev_pc = cpu.pc;

        if(bus.nmiPending){
            bus.nmiPending = false;
            cpu.nmi();
            while(!cpu.complete())
                cpu.clock();
        }else if(bus.irqLine){
            cpu.irq();
            while(!cpu.complete())
                cpu.clock();
        }

        do{
            cpu.clock();
        }while(!cpu.complete());

        instructions++;

        if(cpu.pc == prev_pc){
            std::cout << "Trap detectado depois de " << std::dec << instructions << " instrucoes em $" 
                      << std::hex << std::setw(4) << std::setfill('0') << cpu.pc << "\n";

            if(cpu.pc == 0x0AF5){
                std::cout << ">>> Sucesso. Klaus Interrupt Test (IRQ, NMI, BRK) passou <<<\n";
                return 0;
            }else{
                std::cout << ">>> FALHA. Consulte $" << std::hex << cpu.pc
                          << " em tests/6502_interrupt_test.lst <<<\n";
                return 1;
            }
        }
    }

    std::cout << "Timeout atingido (PC: $" << std::hex << cpu.pc << ")\n";
    return 1;
}

void run_bcd_toggle_test(){
    std::cout << "[2] Testando enableBCD";
    Bus bus;
    CPU6502 cpu;
    cpu.connectBus(&bus);
    // SED (F8), CLC (18), LDA #$19 (A9 19), ADC #$28 (69 28)
    bus.ram[0xFFFC] = 0x00; bus.ram[0xFFFD] = 0x80;
    bus.ram[0x8000] = 0xF8;
    bus.ram[0x8001] = 0x18;
    bus.ram[0x8002] = 0xA9; bus.ram[0x8003] = 0x19;
    bus.ram[0x8004] = 0x69; bus.ram[0x8005] = 0x28;

    auto run4 = [&]() {
        cpu.reset();
        while (!cpu.complete()) cpu.clock();
        for (int i = 0; i < 4; i++) {
            do { cpu.clock(); } while (!cpu.complete());
        }
    };

    // com BCD ligado: 19 + 28 = 47 ($47)
    cpu.enableBCD = true;
    run4();
    assert(cpu.getFlag(FLAGS6502::D) == 1);
    assert(cpu.a == 0x47);

    // com BCD desligado: $19 + $28 = $41, flag D continua 1
    cpu.enableBCD = false;
    run4();
    assert(cpu.getFlag(FLAGS6502::D) == 1);
    assert(cpu.a == 0x41);
    std::cout << "\nPASSOU\n";
}

int main(){
    if(run_klaus_interrupt_test() != 0) return 1;
    run_bcd_toggle_test();
    return 0;
}