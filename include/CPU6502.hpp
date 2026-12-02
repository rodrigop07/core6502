#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include "IBus.hpp"

// flags do registrador de status
enum FLAGS6502{
    C = (1 << 0), // carry bit
    Z = (1 << 1), // zero
    I = (1 << 2), // interrupt disable
    D = (1 << 3), // decimal mode
    B = (1 << 4), // break
    U = (1 << 5), // unused
    V = (1 << 6), // overflow
    N = (1 << 7)  // negative
};


class CPU6502{
private:
    IBus *m_bus = nullptr;
    uint8_t read(uint16_t addr);
    void write(uint16_t addr, uint8_t data);

    // guarda o endereço de memória calculado por algum modo
    uint16_t addr_abs = 0x0000;
    // usado para saltos relativos
    uint16_t addr_rel = 0x0000;
    // guarda o dado para ser usado pela instrução
    uint8_t fetched = 0x0000;
    // código da instrução atual
    uint8_t opcode = 0x00;
    // ciclos de clock da instrução atual
    uint8_t cycles = 0;
    uint8_t fetch();

    // instruções disponíveis no 6502
    uint8_t NOP();
    uint8_t LDA();
    uint8_t STA();
    uint8_t LDX();
    uint8_t STX();
    uint8_t LDY();
    uint8_t STY();
    uint8_t TAX();
    uint8_t TXA();
    uint8_t TAY();
    uint8_t TYA();
    uint8_t TSX();
    uint8_t TXS();
    uint8_t INX();
    uint8_t DEX();
    uint8_t INY();
    uint8_t DEY();
    uint8_t BNE();
    uint8_t BEQ();
    uint8_t BCC();
    uint8_t BCS();
    uint8_t BPL();
    uint8_t BMI();
    uint8_t BVC();
    uint8_t BVS();
    uint8_t CLC();
    uint8_t SEC();
    uint8_t CLI();
    uint8_t SEI();
    uint8_t CLV();
    uint8_t CLD();
    uint8_t SED();
    uint8_t ADC();
    uint8_t SBC();
    uint8_t AND();
    uint8_t ORA();
    uint8_t EOR();
    uint8_t BIT();
    uint8_t CMP();
    uint8_t CPX();
    uint8_t CPY();
    uint8_t INC();
    uint8_t DEC();
    uint8_t ASL();
    uint8_t LSR();
    uint8_t ROL();
    uint8_t ROR();
    uint8_t PHA();
    uint8_t PLA();
    uint8_t PHP();
    uint8_t PLP();
    uint8_t JMP();
    uint8_t JSR();
    uint8_t RTS();
    uint8_t BRK();
    uint8_t RTI();
    uint8_t XXX();

public:
    // construtor
    CPU6502();
    // destrutor
    ~CPU6502();

    // registrador Acumulador
    uint8_t a = 0x00;
    // registrador de índice x
    uint8_t x = 0x00;
    // registrador de índice y
    uint8_t y = 0x00;
    // ponteiro da pilha
    uint8_t stkp = 0xFD;
    // program counter
    uint16_t pc = 0x0000;
    // registrador de status
    uint8_t status = 0x00;

    // flag para habilitar/desabilitar o modo BCD
    bool enableBCD = true;

    uint8_t getFlag(FLAGS6502 f) const;
    void setFlag(FLAGS6502 f, bool v);

    void connectBus(IBus *bus);

    void reset();
    void clock();
    bool complete() const {return cycles == 0;}
    void irq();
    void nmi();

    std::map<uint16_t, std::string> disassemble(uint16_t nStart, uint16_t nStop);

    // modo implícito
    uint8_t IMP();
    // modo imediato
    uint8_t IMM();
    // modo página zero
    uint8_t ZP0();
    // modo página 0 indexado com x
    uint8_t ZPX();
    // modo página 0 indexado com y
    uint8_t ZPY();
    // modo absoluto
    uint8_t ABS();
    // modo absoluto indexado com x
    uint8_t ABX();
    // modo absoluto indexado com y
    uint8_t ABY();
    // modo relativo
    uint8_t REL();
    // modo indireto
    uint8_t IND();
    // modo indireto indexado com x
    uint8_t IZX();
    // modo indireto indexado com y
    uint8_t IZY();

    struct INSTRUCTION{
        std::string name;
        uint8_t (CPU6502::*operate)(void) = nullptr;
        uint8_t (CPU6502::*addrmode)(void) = nullptr;
        uint8_t cycles = 0;
    };

    std::vector<INSTRUCTION> lookup;
};