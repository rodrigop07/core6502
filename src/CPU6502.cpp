#include <sstream>
#include <iomanip>
#include "CPU6502.hpp"
#include "IBus.hpp"

CPU6502::CPU6502(){
    lookup.resize(256, { "???", &CPU6502::XXX, &CPU6502::IMP, 2 });

    // NOP
    lookup[0xEA] = { "NOP", &CPU6502::NOP, &CPU6502::IMP, 2 };
    
    // LDA
    lookup[0xA9] = { "LDA", &CPU6502::LDA, &CPU6502::IMM, 2 };
    lookup[0xA5] = { "LDA", &CPU6502::LDA, &CPU6502::ZP0, 3 };
    lookup[0xB5] = { "LDA", &CPU6502::LDA, &CPU6502::ZPX, 4 };
    lookup[0xAD] = { "LDA", &CPU6502::LDA, &CPU6502::ABS, 4 };
    lookup[0xBD] = { "LDA", &CPU6502::LDA, &CPU6502::ABX, 4 };
    lookup[0xB9] = { "LDA", &CPU6502::LDA, &CPU6502::ABY, 4 };
    lookup[0xA1] = { "LDA", &CPU6502::LDA, &CPU6502::IZX, 6 };
    lookup[0xB1] = { "LDA", &CPU6502::LDA, &CPU6502::IZY, 5 };

    // STA
    lookup[0x85] = { "STA", &CPU6502::STA, &CPU6502::ZP0, 3 };
    lookup[0x95] = { "STA", &CPU6502::STA, &CPU6502::ZPX, 4 };
    lookup[0x8D] = { "STA", &CPU6502::STA, &CPU6502::ABS, 4 };
    lookup[0x9D] = { "STA", &CPU6502::STA, &CPU6502::ABX, 5 };
    lookup[0x99] = { "STA", &CPU6502::STA, &CPU6502::ABY, 5 };
    lookup[0x81] = { "STA", &CPU6502::STA, &CPU6502::IZX, 6 };
    lookup[0x91] = { "STA", &CPU6502::STA, &CPU6502::IZY, 6 };

    // LDX
    lookup[0xA2] = { "LDX", &CPU6502::LDX, &CPU6502::IMM, 2 };
    lookup[0xA6] = { "LDX", &CPU6502::LDX, &CPU6502::ZP0, 3 };
    lookup[0xB6] = { "LDX", &CPU6502::LDX, &CPU6502::ZPY, 4 };
    lookup[0xAE] = { "LDX", &CPU6502::LDX, &CPU6502::ABS, 4 };
    lookup[0xBE] = { "LDX", &CPU6502::LDX, &CPU6502::ABY, 4 };

    // STX
    lookup[0x86] = { "STX", &CPU6502::STX, &CPU6502::ZP0, 3 };
    lookup[0x96] = { "STX", &CPU6502::STX, &CPU6502::ZPY, 4 };
    lookup[0x8E] = { "STX", &CPU6502::STX, &CPU6502::ABS, 4 };

    // LDY
    lookup[0xA0] = { "LDY", &CPU6502::LDY, &CPU6502::IMM, 2 };
    lookup[0xA4] = { "LDY", &CPU6502::LDY, &CPU6502::ZP0, 3 };
    lookup[0xB4] = { "LDY", &CPU6502::LDY, &CPU6502::ZPX, 4 };
    lookup[0xAC] = { "LDY", &CPU6502::LDY, &CPU6502::ABS, 4 };
    lookup[0xBC] = { "LDY", &CPU6502::LDY, &CPU6502::ABX, 4 };

    // STY
    lookup[0x84] = { "STY", &CPU6502::STY, &CPU6502::ZP0, 3 };
    lookup[0x94] = { "STY", &CPU6502::STY, &CPU6502::ZPX, 4 };
    lookup[0x8C] = { "STY", &CPU6502::STY, &CPU6502::ABS, 4 };

    // TAX
    lookup[0xAA] = { "TAX", &CPU6502::TAX, &CPU6502::IMP, 2 };

    // TXA
    lookup[0x8A] = { "TXA", &CPU6502::TXA, &CPU6502::IMP, 2 };

    // TAY
    lookup[0xA8] = { "TAY", &CPU6502::TAY, &CPU6502::IMP, 2 };

    // TYA
    lookup[0x98] = { "TYA", &CPU6502::TYA, &CPU6502::IMP, 2 };

    // TSX
    lookup[0xBA] = { "TSX", &CPU6502::TSX, &CPU6502::IMP, 2 };

    // TXS
    lookup[0x9A] = { "TXS", &CPU6502::TXS, &CPU6502::IMP, 2 };

    // INX
    lookup[0xE8] = { "INX", &CPU6502::INX, &CPU6502::IMP, 2 };

    // DEX
    lookup[0xCA] = { "DEX", &CPU6502::DEX, &CPU6502::IMP, 2 };

    // INY
    lookup[0xC8] = { "INY", &CPU6502::INY, &CPU6502::IMP, 2 };

    // DEY
    lookup[0x88] = { "DEY", &CPU6502::DEY, &CPU6502::IMP, 2 };

    // BNE
    lookup[0xD0] = { "BNE", &CPU6502::BNE, &CPU6502::REL, 2 };

    // BEQ
    lookup[0xF0] = { "BEQ", &CPU6502::BEQ, &CPU6502::REL, 2 };

    // BCC
    lookup[0x90] = { "BCC", &CPU6502::BCC, &CPU6502::REL, 2 };

    // BCS
    lookup[0xB0] = { "BCS", &CPU6502::BCS, &CPU6502::REL, 2 };

    // BPL
    lookup[0x10] = { "BPL", &CPU6502::BPL, &CPU6502::REL, 2 };

    // BMI
    lookup[0x30] = { "BMI", &CPU6502::BMI, &CPU6502::REL, 2 };

    // BVC
    lookup[0x50] = { "BVC", &CPU6502::BVC, &CPU6502::REL, 2 };

    // BVS
    lookup[0x70] = { "BVS", &CPU6502::BVS, &CPU6502::REL, 2 };

    // CLC
    lookup[0x18] = { "CLC", &CPU6502::CLC, &CPU6502::IMP, 2 };

    // SEC
    lookup[0x38] = { "SEC", &CPU6502::SEC, &CPU6502::IMP, 2 };

    // CLI
    lookup[0x58] = { "CLI", &CPU6502::CLI, &CPU6502::IMP, 2 };

    // SEI
    lookup[0x78] = { "SEI", &CPU6502::SEI, &CPU6502::IMP, 2 };

    // CLV
    lookup[0xB8] = { "CLV", &CPU6502::CLV, &CPU6502::IMP, 2 };

    // CLD
    lookup[0xD8] = { "CLD", &CPU6502::CLD, &CPU6502::IMP, 2 };

    // SED
    lookup[0xF8] = { "SED", &CPU6502::SED, &CPU6502::IMP, 2 };

    // ADC
    lookup[0x69] = { "ADC", &CPU6502::ADC, &CPU6502::IMM, 2 };
    lookup[0x65] = { "ADC", &CPU6502::ADC, &CPU6502::ZP0, 3 };
    lookup[0x75] = { "ADC", &CPU6502::ADC, &CPU6502::ZPX, 4 };
    lookup[0x6D] = { "ADC", &CPU6502::ADC, &CPU6502::ABS, 4 };
    lookup[0x7D] = { "ADC", &CPU6502::ADC, &CPU6502::ABX, 4 };
    lookup[0x79] = { "ADC", &CPU6502::ADC, &CPU6502::ABY, 4 };
    lookup[0x61] = { "ADC", &CPU6502::ADC, &CPU6502::IZX, 6 };
    lookup[0x71] = { "ADC", &CPU6502::ADC, &CPU6502::IZY, 5 };

    // SBC
    lookup[0xE9] = { "SBC", &CPU6502::SBC, &CPU6502::IMM, 2 };
    lookup[0xE5] = { "SBC", &CPU6502::SBC, &CPU6502::ZP0, 3 };
    lookup[0xF5] = { "SBC", &CPU6502::SBC, &CPU6502::ZPX, 4 };
    lookup[0xED] = { "SBC", &CPU6502::SBC, &CPU6502::ABS, 4 };
    lookup[0xFD] = { "SBC", &CPU6502::SBC, &CPU6502::ABX, 4 };
    lookup[0xF9] = { "SBC", &CPU6502::SBC, &CPU6502::ABY, 4 };
    lookup[0xE1] = { "SBC", &CPU6502::SBC, &CPU6502::IZX, 6 };
    lookup[0xF1] = { "SBC", &CPU6502::SBC, &CPU6502::IZY, 5 };

    // AND
    lookup[0x29] = { "AND", &CPU6502::AND, &CPU6502::IMM, 2 };
    lookup[0x25] = { "AND", &CPU6502::AND, &CPU6502::ZP0, 3 };
    lookup[0x35] = { "AND", &CPU6502::AND, &CPU6502::ZPX, 4 };
    lookup[0x2D] = { "AND", &CPU6502::AND, &CPU6502::ABS, 4 };
    lookup[0x3D] = { "AND", &CPU6502::AND, &CPU6502::ABX, 4 };
    lookup[0x39] = { "AND", &CPU6502::AND, &CPU6502::ABY, 4 };
    lookup[0x21] = { "AND", &CPU6502::AND, &CPU6502::IZX, 6 };
    lookup[0x31] = { "AND", &CPU6502::AND, &CPU6502::IZY, 5 };

    // ORA
    lookup[0x09] = { "ORA", &CPU6502::ORA, &CPU6502::IMM, 2 };
    lookup[0x05] = { "ORA", &CPU6502::ORA, &CPU6502::ZP0, 3 };
    lookup[0x15] = { "ORA", &CPU6502::ORA, &CPU6502::ZPX, 4 };
    lookup[0x0D] = { "ORA", &CPU6502::ORA, &CPU6502::ABS, 4 };
    lookup[0x1D] = { "ORA", &CPU6502::ORA, &CPU6502::ABX, 4 };
    lookup[0x19] = { "ORA", &CPU6502::ORA, &CPU6502::ABY, 4 };
    lookup[0x01] = { "ORA", &CPU6502::ORA, &CPU6502::IZX, 6 };
    lookup[0x11] = { "ORA", &CPU6502::ORA, &CPU6502::IZY, 5 };

    // EOR
    lookup[0x49] = { "EOR", &CPU6502::EOR, &CPU6502::IMM, 2 };
    lookup[0x45] = { "EOR", &CPU6502::EOR, &CPU6502::ZP0, 3 };
    lookup[0x55] = { "EOR", &CPU6502::EOR, &CPU6502::ZPX, 4 };
    lookup[0x4D] = { "EOR", &CPU6502::EOR, &CPU6502::ABS, 4 };
    lookup[0x5D] = { "EOR", &CPU6502::EOR, &CPU6502::ABX, 4 };
    lookup[0x59] = { "EOR", &CPU6502::EOR, &CPU6502::ABY, 4 };
    lookup[0x41] = { "EOR", &CPU6502::EOR, &CPU6502::IZX, 6 };
    lookup[0x51] = { "EOR", &CPU6502::EOR, &CPU6502::IZY, 5 };

    // BIT
    lookup[0x24] = { "BIT", &CPU6502::BIT, &CPU6502::ZP0, 3 };
    lookup[0x2C] = { "BIT", &CPU6502::BIT, &CPU6502::ABS, 4 };

    // CMP
    lookup[0xC9] = { "CMP", &CPU6502::CMP, &CPU6502::IMM, 2 };
    lookup[0xC5] = { "CMP", &CPU6502::CMP, &CPU6502::ZP0, 3 };
    lookup[0xD5] = { "CMP", &CPU6502::CMP, &CPU6502::ZPX, 4 };
    lookup[0xCD] = { "CMP", &CPU6502::CMP, &CPU6502::ABS, 4 };
    lookup[0xDD] = { "CMP", &CPU6502::CMP, &CPU6502::ABX, 4 };
    lookup[0xD9] = { "CMP", &CPU6502::CMP, &CPU6502::ABY, 4 };
    lookup[0xC1] = { "CMP", &CPU6502::CMP, &CPU6502::IZX, 6 };
    lookup[0xD1] = { "CMP", &CPU6502::CMP, &CPU6502::IZY, 5 };

    // CPX
    lookup[0xE0] = { "CPX", &CPU6502::CPX, &CPU6502::IMM, 2 };
    lookup[0xE4] = { "CPX", &CPU6502::CPX, &CPU6502::ZP0, 3 };
    lookup[0xEC] = { "CPX", &CPU6502::CPX, &CPU6502::ABS, 4 };

    // CPY
    lookup[0xC0] = { "CPY", &CPU6502::CPY, &CPU6502::IMM, 2 };
    lookup[0xC4] = { "CPY", &CPU6502::CPY, &CPU6502::ZP0, 3 };
    lookup[0xCC] = { "CPY", &CPU6502::CPY, &CPU6502::ABS, 4 };

    // INC
    lookup[0xE6] = { "INC", &CPU6502::INC, &CPU6502::ZP0, 5 };
    lookup[0xF6] = { "INC", &CPU6502::INC, &CPU6502::ZPX, 6 };
    lookup[0xEE] = { "INC", &CPU6502::INC, &CPU6502::ABS, 6 };
    lookup[0xFE] = { "INC", &CPU6502::INC, &CPU6502::ABX, 7 };

    // DEC
    lookup[0xC6] = { "DEC", &CPU6502::DEC, &CPU6502::ZP0, 5 };
    lookup[0xD6] = { "DEC", &CPU6502::DEC, &CPU6502::ZPX, 6 };
    lookup[0xCE] = { "DEC", &CPU6502::DEC, &CPU6502::ABS, 6 };
    lookup[0xDE] = { "DEC", &CPU6502::DEC, &CPU6502::ABX, 7 };

    // ASL
    lookup[0x0A] = { "ASL", &CPU6502::ASL, &CPU6502::IMP, 2 };
    lookup[0x06] = { "ASL", &CPU6502::ASL, &CPU6502::ZP0, 5 };
    lookup[0x16] = { "ASL", &CPU6502::ASL, &CPU6502::ZPX, 6 };
    lookup[0x0E] = { "ASL", &CPU6502::ASL, &CPU6502::ABS, 6 };
    lookup[0x1E] = { "ASL", &CPU6502::ASL, &CPU6502::ABX, 7 };

    // LSR
    lookup[0x4A] = { "LSR", &CPU6502::LSR, &CPU6502::IMP, 2 };
    lookup[0x46] = { "LSR", &CPU6502::LSR, &CPU6502::ZP0, 5 };
    lookup[0x56] = { "LSR", &CPU6502::LSR, &CPU6502::ZPX, 6 };
    lookup[0x4E] = { "LSR", &CPU6502::LSR, &CPU6502::ABS, 6 };
    lookup[0x5E] = { "LSR", &CPU6502::LSR, &CPU6502::ABX, 7 };

    // ROL
    lookup[0x2A] = { "ROL", &CPU6502::ROL, &CPU6502::IMP, 2 };
    lookup[0x26] = { "ROL", &CPU6502::ROL, &CPU6502::ZP0, 5 };
    lookup[0x36] = { "ROL", &CPU6502::ROL, &CPU6502::ZPX, 6 };
    lookup[0x2E] = { "ROL", &CPU6502::ROL, &CPU6502::ABS, 6 };
    lookup[0x3E] = { "ROL", &CPU6502::ROL, &CPU6502::ABX, 7 };

    // ROR
    lookup[0x6A] = { "ROR", &CPU6502::ROR, &CPU6502::IMP, 2 };
    lookup[0x66] = { "ROR", &CPU6502::ROR, &CPU6502::ZP0, 5 };
    lookup[0x76] = { "ROR", &CPU6502::ROR, &CPU6502::ZPX, 6 };
    lookup[0x6E] = { "ROR", &CPU6502::ROR, &CPU6502::ABS, 6 };
    lookup[0x7E] = { "ROR", &CPU6502::ROR, &CPU6502::ABX, 7 };

    // PHA
    lookup[0x48] = { "PHA", &CPU6502::PHA, &CPU6502::IMP, 3 };

    // PLA
    lookup[0x68] = { "PLA", &CPU6502::PLA, &CPU6502::IMP, 4 };

    // PHP
    lookup[0x08] = { "PHP", &CPU6502::PHP, &CPU6502::IMP, 3 };

    // PLP
    lookup[0x28] = { "PLP", &CPU6502::PLP, &CPU6502::IMP, 4 };

    // JMP
    lookup[0x4C] = { "JMP", &CPU6502::JMP, &CPU6502::ABS, 3 };
    lookup[0x6C] = { "JMP", &CPU6502::JMP, &CPU6502::IND, 5 };

    // JSR
    lookup[0x20] = { "JSR", &CPU6502::JSR, &CPU6502::ABS, 6 };

    // RTS
    lookup[0x60] = { "RTS", &CPU6502::RTS, &CPU6502::IMP, 6 };

    // BRK
    lookup[0x00] = { "BRK", &CPU6502::BRK, &CPU6502::IMP, 7 };

    // RTI
    lookup[0x40] = { "RTI", &CPU6502::RTI, &CPU6502::IMP, 6 };
}

CPU6502::~CPU6502(){

}

uint8_t CPU6502::getFlag(FLAGS6502 f) const{
    return ((status & f) > 0) ? 1 : 0;
}

void CPU6502::setFlag(FLAGS6502 f, bool v){
    if(v)
        status |= f;
    else
        status &= ~f;
}

void CPU6502::reset(){
    // registrador Acumulador
    a = 0x00;
    // registrador de índice x
    x = 0x00;
    // registrador de índice y
    y = 0x00;
    // ponteiro da pilha
    stkp = 0xFD;
    // program counter
    pc = 0x0000;
    // registrador de status
    status = 0x00;

    setFlag(U, true);

    uint16_t lo = read(0xFFFC);
    uint16_t hi = read(0xFFFD);
    pc = (hi << 8) | lo;
    cycles = 8;
}

void CPU6502::connectBus(IBus *bus){
    CPU6502::m_bus = bus;
}

uint8_t CPU6502::read(uint16_t addr){
    return CPU6502::m_bus->cpuRead(addr);
}

void CPU6502::write(uint16_t addr, uint8_t data){
    CPU6502::m_bus->cpuWrite(addr, data);
}

void CPU6502::clock(){
    if(cycles == 0){
        // lê o opcode apontado por PC e avança
        opcode = read(pc++);

        setFlag(U, true);

        // pega a contagem de ciclos para esse opcode
        cycles = lookup[opcode].cycles;

        // executa o modo de endereçamento
        uint8_t add_cycle1 = (this->*lookup[opcode].addrmode)();

        // executa a instrução
        uint8_t add_cycle2 = (this->*lookup[opcode].operate)();

        // adiciona ciclo extra se ambos permitirem
        cycles += (add_cycle1 & add_cycle2);

        setFlag(U, true);
    }

    cycles--;
}

std::map<uint16_t, std::string> CPU6502::disassemble(uint16_t nStart, uint16_t nStop){
    uint32_t addr = nStart;
    std::map<uint16_t, std::string> mapLines;

    // função lambda para formatar números em hexadecimal com 0s a esquerda
    auto hex = [](uint32_t n, uint32_t digits){
        std::stringstream ss;
        ss << std::hex << std::uppercase << std::setw(digits) << std::setfill('0') << n;
        return ss.str();
    };

    while(addr <= (uint32_t)nStop){
        uint16_t line_addr = addr;
        std::string sInst = "$" + hex(addr, 4) + ": ";

        uint8_t op = m_bus->cpuRead(addr++, true);
        sInst += lookup[op].name + " ";

        if(lookup[op].addrmode == &CPU6502::IMP){
            sInst += "{IMP}";
        }else if(lookup[op].addrmode == &CPU6502::IMM){
            uint8_t value = m_bus->cpuRead(addr++, true);
            sInst += "#$" + hex(value, 2) + " {IMM}";
        }else if(lookup[op].addrmode == &CPU6502::ZP0){
            uint8_t lo = m_bus->cpuRead(addr++, true);
            sInst += "$" + hex(lo, 2) + " {ZP0}";
        }else if(lookup[op].addrmode == &CPU6502::ZPX){
            uint8_t lo = m_bus->cpuRead(addr++, true);
            sInst += "$" + hex(lo, 2) + ", X {ZPX}";
        }else if(lookup[op].addrmode == &CPU6502::ZPY){
            uint8_t lo = m_bus->cpuRead(addr++, true);
            sInst += "$" + hex(lo, 2) + ", Y {ZPY}";
        }else if(lookup[op].addrmode == &CPU6502::IZX){
            uint8_t lo = m_bus->cpuRead(addr++, true);
            sInst += "($" + hex(lo, 2) + ", X) {IZX}";
        }else if(lookup[op].addrmode == &CPU6502::IZY){
            uint8_t lo = m_bus->cpuRead(addr++, true);
            sInst += "($" + hex(lo, 2) + "), Y {IZY}";
        }else if(lookup[op].addrmode == &CPU6502::ABS){
            uint8_t lo = m_bus->cpuRead(addr++, true);
            uint8_t hi = m_bus->cpuRead(addr++, true);
            sInst += "$" + hex((hi << 8) | lo, 4) + " {ABS}";
        }else if(lookup[op].addrmode == &CPU6502::ABX){
            uint16_t lo = m_bus->cpuRead(addr++, true);
            uint16_t hi = m_bus->cpuRead(addr++, true);
            sInst += "$" + hex((hi << 8) | lo, 4) + ", X {ABX}";
        }else if(lookup[op].addrmode == &CPU6502::ABY){
            uint16_t lo = m_bus->cpuRead(addr++, true);
            uint16_t hi = m_bus->cpuRead(addr++, true);
            sInst += "$" + hex((hi << 8) | lo, 4) + ", Y {ABY}";
        }else if(lookup[op].addrmode == &CPU6502::IND){
            uint16_t lo = m_bus->cpuRead(addr++, true);
            uint16_t hi = m_bus->cpuRead(addr++, true);
            sInst += "($" + hex((hi << 8) | lo, 4) + ") {IND}";
        }else if(lookup[op].addrmode == &CPU6502::REL){
            uint16_t value = m_bus->cpuRead(addr++, true);
            uint16_t target = addr+ (int8_t)value;
            sInst += "$" + hex(value, 2) + " [$" + hex(target, 4) + "] {REL}";
        }

        mapLines[line_addr] = sInst;
    }

    return mapLines;
}

// modos de enderaçamento do 6502

uint8_t CPU6502::IMP(){
    fetched = a;
    return 0;
}

uint8_t CPU6502::IMM(){
    addr_abs = pc++;
    return 0;
}

uint8_t CPU6502::ZP0(){
    addr_abs = read(pc++);
    addr_abs &= 0x00FF;
    return 0;
}

uint8_t CPU6502::ZPX(){
    addr_abs = (read(pc++) + x) & 0x00FF;
    return 0;
}

uint8_t CPU6502::ZPY(){
    addr_abs = (read(pc++) + y) & 0x00FF;
    return 0;
}

uint8_t CPU6502::ABS(){
    uint16_t lo = read(pc++);
    uint16_t hi = read(pc++);
    addr_abs = (hi << 8) | lo;
    return 0;
}

uint8_t CPU6502::ABX(){
    uint16_t lo = read(pc++);
    uint16_t hi = read(pc++);
    addr_abs = ((hi << 8) | lo) + x;

    // verifica se houve cruzamento de página
    if((addr_abs & 0xFF00) != (hi << 8))
        return 1;
    return 0;
}

uint8_t CPU6502::ABY(){
    uint16_t lo = read(pc++);
    uint16_t hi = read(pc++);
    addr_abs = ((hi << 8) | lo) + y;

    // verifica se houve cruzamento de página
    if((addr_abs & 0xFF00) != (hi << 8))
        return 1;
    return 0;
}

uint8_t CPU6502::REL(){
    addr_rel = read(pc++);
    // verifica se é um número negativo
    if(addr_rel & 0x80)
        addr_rel |= 0xFF00;
    return 0;
}

uint8_t CPU6502::IND(){
    uint16_t ptr_lo = read(pc++);
    uint16_t ptr_hi = read(pc++);
    uint16_t ptr = (ptr_hi << 8) | ptr_lo;

    if(ptr_lo == 0x00FF){
        // reproduz o bug de hardware do 6502
        addr_abs = (read(ptr & 0xFF00) << 8) | read(ptr);
    }else{
        addr_abs = (read(ptr + 1) << 8) | read(ptr);
    }
    return 0;
}

uint8_t CPU6502::IZX(){
    uint16_t t = read(pc++);
    uint16_t lo = read((uint16_t)(t + (uint16_t)x) & 0x00FF);
    uint16_t hi = read((uint16_t)(t + (uint16_t)x + 1) & 0x00FF);
    addr_abs = (hi << 8) | lo;
    return 0;
}

uint8_t CPU6502::IZY(){
    uint16_t t = read(pc++);
    uint16_t lo = read(t & 0x00FF);
    uint16_t hi = read((t + 1) & 0x00FF);
    addr_abs = ((hi << 8) | lo) + y;

    // verifica se houve cruzamento de página
    if((addr_abs & 0xFF00) != (hi << 8))
        return 1;
    return 0;
}

uint8_t CPU6502::fetch(){
    if(!(lookup[opcode].addrmode == &CPU6502::IMP))
        fetched = read(addr_abs);
    return fetched;
}

uint8_t CPU6502::NOP(){
    return 0;
}

uint8_t CPU6502::LDA(){
    // busca o dado na memória apontado por addr_abs
    fetch();
    a = fetched;

    // atualiza as flags de com o valor de a
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);

    return 1;
}

uint8_t CPU6502::STA(){
    write(addr_abs, a);
    return 0;
}

uint8_t CPU6502::LDX(){
    fetch();
    x = fetched;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 1;
}

uint8_t CPU6502::STX(){
    write(addr_abs, x);
    return 0;
}

uint8_t CPU6502::LDY(){
    fetch();
    y = fetched;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 1;
}

uint8_t CPU6502::STY(){
    write(addr_abs, y);
    return 0;
}

uint8_t CPU6502::TAX(){
    x = a;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 0;
}

uint8_t CPU6502::TXA(){
    a = x;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 0;
}

uint8_t CPU6502::TAY(){
    y = a;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 0;
}

uint8_t CPU6502::TYA(){
    a = y;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 0;
}

uint8_t CPU6502::TSX(){
    x = stkp;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 0;
}

uint8_t CPU6502::TXS(){
    stkp = x;
    return 0;
}

uint8_t CPU6502::INX(){
    x++;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 0;
}

uint8_t CPU6502::DEX(){
    x--;
    setFlag(Z, x == 0x00);
    setFlag(N, x & 0x80);
    return 0;
}

uint8_t CPU6502::INY(){
    y++;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 0;
}

uint8_t CPU6502::DEY(){
    y--;
    setFlag(Z, y == 0x00);
    setFlag(N, y & 0x80);
    return 0;
}

uint8_t CPU6502::BNE(){
    if(getFlag(Z) == 0){
        // +1 ciclo por ter entrado na branch
        cycles++;

        // calcula o novo endereço
        addr_abs = pc + addr_rel;

        // verifica se houve salto de página
        if((addr_abs & 0xFF00) != (pc & 0xFF00)){
            cycles++;
        }

        // vai para o novo endereço
        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::BEQ(){
    if(getFlag(Z) == 1){
        cycles++;
        addr_abs = pc + addr_rel;

        if((addr_abs & 0xFF00) != (pc & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::BCC(){
    if(getFlag(C) == 0){
        cycles++;
        addr_abs = pc + addr_rel;

        if((addr_abs & 0xFF00) != (pc & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::BCS(){
    if(getFlag(C) == 1){
        cycles++;
        addr_abs = pc + addr_rel;

        if((pc & 0xFF00) != (addr_abs & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::BPL(){
    if(getFlag(N) == 0){
        cycles++;
        addr_abs = pc + addr_rel;

        if((pc & 0xFF00) != (addr_abs & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::BMI(){
    if(getFlag(N) == 1){
        cycles++;
        addr_abs = pc + addr_rel;

        if((addr_abs & 0xFF00) != (pc & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::BVC(){
    if(getFlag(V) == 0){
        cycles++;
        addr_abs = pc + addr_rel;

        if((addr_abs & 0xFF00) != (pc & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }
    return 0;
}

uint8_t CPU6502::BVS(){
    if(getFlag(V) == 1){
        cycles++;
        addr_abs = pc + addr_rel;

        if((pc & 0xFF00) != (addr_abs & 0xFF00)){
            cycles++;
        }

        pc = addr_abs;
    }

    return 0;
}

uint8_t CPU6502::CLC(){
    setFlag(C, false);
    return 0;
}

uint8_t CPU6502::SEC(){
    setFlag(C, true);
    return 0;
}

uint8_t CPU6502::CLI(){
    setFlag(I, false);
    return 0;
}

uint8_t CPU6502::SEI(){
    setFlag(I, true);
    return 0;
}

uint8_t CPU6502::CLV(){
    setFlag(V, false);
    return 0;
}

uint8_t CPU6502::CLD(){
    setFlag(D, false);
    return 0;
}

uint8_t CPU6502::SED(){
    setFlag(D, true);
    return 0;
}

uint8_t CPU6502::ADC(){
    fetch();

    if(enableBCD && getFlag(D)){
        // modo BCD
        uint8_t c = getFlag(C);
        uint16_t bin = (uint16_t)a + (uint16_t)fetched + (uint16_t)c;
        uint16_t al = (a & 0x0F) + (fetched & 0x0F) + c;
        uint16_t ah = (a & 0xF0) + (fetched & 0xF0);

        setFlag(Z, (bin & 0xFF) == 0);

        // ajuste no nibble inferior
        if(al > 9){
            al += 6;
            ah += 0x10;
        }

        setFlag(V, (~((uint16_t)a ^ (uint16_t)fetched) & ((uint16_t)a ^ ah)) & 0x80);

        // ajuste no nibble superior
        if(ah > 0x90){
            ah += 0x60;
        }

        setFlag(C, ah > 0xFF);
        setFlag(N, ah & 0x80);

        a = (ah & 0xF0) | (al & 0x0F);
    }else{
        // modo binário padrão
        uint16_t temp = (uint16_t)a + (uint16_t)fetched + (uint16_t)getFlag(C);
        setFlag(C, temp > 255);
        setFlag(Z, (temp & 0x00FF) == 0);
        setFlag(V, (~((uint16_t)a ^ (uint16_t)fetched) & ((uint16_t)a ^temp)) & 0x0080);
        setFlag(N, temp & 0x80);
        a = temp & 0x00FF;
    }

    return 1;
}

uint8_t CPU6502::SBC(){
    fetch();

    if(enableBCD && getFlag(D)){
        // modo BCD
        uint8_t c = getFlag(C);
        uint16_t bin = (uint16_t)a - (uint16_t)fetched - (1 - c);
        uint16_t al = (a & 0x0F) - (fetched & 0x0F) - (1 - c);
        uint16_t ah = (a & 0xF0) - (fetched & 0xF0);

        setFlag(C, bin < 0x100);
        setFlag(Z, (bin & 0xFF) == 0);
        setFlag(V, (((uint16_t)a ^ (uint16_t)fetched) & ((uint16_t)a ^ bin)) & 0x80);
        setFlag(N, bin & 0x80);

        if(al & 0x10){
            al -= 6;
            ah -= 0x10;
        }

        if(ah & 0x100){
            ah -= 0x60;
        }

        a = (ah & 0xF0) | (al & 0x0F);
    }else{
        // modo binário
        uint16_t value = ((uint16_t)fetched) ^ 0x00FF;
        uint16_t temp = (uint16_t)a + value + (uint16_t)getFlag(C);
        setFlag(C, temp & 0xFF00);
        setFlag(Z, (temp & 0x00FF) == 0);
        setFlag(V, (temp ^ (uint16_t)a) & (temp ^ value) & 0x0080);
        setFlag(N, temp & 0x0080);
        a = temp & 0x00FF;
    }

    return 1;
}

uint8_t CPU6502::AND(){
    fetch();
    a = a & fetched;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint8_t CPU6502::ORA(){
    fetch();
    a = a | fetched;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint8_t CPU6502::EOR(){
    fetch();
    a = a ^ fetched;
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 1;
}

uint8_t CPU6502::BIT(){
    fetch();
    uint16_t temp = a & fetched;
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, fetched & (1 << 7));
    setFlag(V, fetched & (1 << 6));
    return 0;
}

uint8_t CPU6502::CMP(){
    fetch();
    uint16_t temp = (uint16_t)a - (uint16_t)fetched;
    setFlag(C, a >= fetched);
    setFlag(Z, (temp & 0x00FF) == 0x0000);
    setFlag(N, temp & 0x0080);
    return 1;
}

uint8_t CPU6502::CPX(){
    fetch();
    uint16_t temp = (uint16_t)x - (uint16_t)fetched;
    setFlag(C, x >= fetched);
    setFlag(Z, (temp & 0x00FF) == 0x0000);
    setFlag(N, temp & 0x0080);
    return 0;
}

uint8_t CPU6502::CPY(){
    fetch();
    uint16_t temp = (uint16_t)y - (uint16_t)fetched;
    setFlag(C, y >= fetched);
    setFlag(Z, (temp & 0x00FF) == 0x0000);
    setFlag(N, temp & 0x0080);
    return 0;
}

uint8_t CPU6502::INC(){
    fetch();
    uint8_t temp = fetched + 1;
    write(addr_abs, temp);
    setFlag(Z, temp == 0x00);
    setFlag(N, temp & 0x80);
    return 0;
}

uint8_t CPU6502::DEC(){
    fetch();
    uint8_t temp = fetched - 1;
    write(addr_abs, temp);
    setFlag(Z, temp == 0x00);
    setFlag(N, temp & 0x80);
    return 0;
}

uint8_t CPU6502::ASL(){
    fetch();
    uint16_t temp = (uint16_t)fetched << 1;
    setFlag(C, (temp & 0xFF00) > 0);
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x80);

    if(lookup[opcode].addrmode == &CPU6502::IMP){
        a = temp & 0x00FF;
    }else{
        write(addr_abs, temp & 0x00FF);
    }

    return 0;
}

uint8_t CPU6502::LSR(){
    fetch();
    setFlag(C, fetched & 0x0001);
    uint16_t temp = fetched >> 1;
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x0080);

    if(lookup[opcode].addrmode == &CPU6502::IMP){
        a = temp & 0x00FF;
    }else{
        write(addr_abs, temp & 0x00FF);
    }

    return 0;
}

uint8_t CPU6502::ROL(){
    fetch();
    uint16_t temp = (uint16_t)(fetched << 1) | getFlag(C);
    setFlag(C, temp & 0xFF00);
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x0080);

    if(lookup[opcode].addrmode == &CPU6502::IMP){
        a = temp & 0x00FF;
    }else{
        write(addr_abs, temp & 0x00FF);
    }

    return 0;
}

uint8_t CPU6502::ROR(){
    fetch();
    uint16_t temp = (uint16_t)(getFlag(C) << 7) | (fetched >> 1);
    setFlag(C, fetched & 0x01);
    setFlag(Z, (temp & 0x00FF) == 0x00);
    setFlag(N, temp & 0x0080);

    if(lookup[opcode].addrmode == &CPU6502::IMP){
        a = temp & 0x00FF;
    }else{
        write(addr_abs, temp & 0x00FF);
    }

    return 0;
}

uint8_t CPU6502::PHA(){
    write(0x0100 + stkp, a);
    stkp--;
    return 0;
}

uint8_t CPU6502::PLA(){
    stkp++;
    a = read(0x0100 + stkp);
    setFlag(Z, a == 0x00);
    setFlag(N, a & 0x80);
    return 0;
}

uint8_t CPU6502::PHP(){
    write(0x0100 + stkp, status | B | U);
    stkp--;
    return 0;
}

uint8_t CPU6502::PLP(){
    stkp++;
    status = read(0x0100 + stkp);
    setFlag(U, true);
    setFlag(B, false);
    return 0;
}

uint8_t CPU6502::JMP(){
    pc = addr_abs;
    return 0;
}

uint8_t CPU6502::JSR(){
    pc--;
    write(0x0100 + stkp, (pc >> 8) & 0x00FF);
    stkp--;
    write(0x0100 + stkp, pc & 0x00FF);
    stkp--;
    pc = addr_abs;
    return 0;
}

uint8_t CPU6502::RTS(){
    stkp++;
    uint16_t lo = read(0x0100 + stkp);
    stkp++;
    uint16_t hi = read(0x0100 + stkp);
    pc = ((hi << 8) | lo) + 1;
    return 0;
}

uint8_t CPU6502::BRK(){
    pc++; // pula o byte de assinatura após o opcode BRK

    // salva o PC na pilha
    write(0x0100 + stkp, (pc >> 8) & 0x00FF);
    stkp--;
    write(0x0100 + stkp, pc & 0x00FF);
    stkp--;

    // salva status na pilha
    write(0x0100 + stkp, status | B | U);
    stkp--;

    // desabilita novas interrupções mascaráveis durante o tratamento
    setFlag(I, true);

    // carrega o endereço do vetor do BRK ($FFFE/$FFFF)
    uint16_t lo = read(0xFFFE);
    uint16_t hi = read(0xFFFF);
    pc = (hi << 8) | lo;

    return 0;
}

uint8_t CPU6502::RTI(){
    stkp++;
    status = read(0x0100 + stkp);
    setFlag(B, false);
    setFlag(U, true);

    stkp++;
    uint16_t lo = read(0x0100 + stkp);
    stkp++;
    uint16_t hi = read(0x0100 + stkp);
    pc = (hi << 8) | lo;

    return 0;
}

void CPU6502::irq(){
    if(getFlag(I) == 0){
        write(0x0100 + stkp, (pc >> 8) & 0x00FF);
        stkp--;
        write(0x0100 + stkp, pc & 0x00FF);
        stkp--;

        write(0x0100 + stkp, (status & ~B) | U);
        stkp--;

        setFlag(I, true);

        uint16_t lo = read(0xFFFE);
        uint16_t hi = read(0xFFFF);
        pc = (hi << 8) | lo;

        cycles = 7;
    }
}

void CPU6502::nmi(){
    write(0x0100 + stkp, (pc >> 8) & 0x00FF);
    stkp--;
    write(0x0100 + stkp, pc & 0x00FF);
    stkp--;

    write(0x0100 + stkp, (status & ~B) | U);
    stkp--;

    setFlag(I, true);

    // lê o vetor de NMI ($FFFA/$FFFB)
    uint16_t lo = read(0xFFFA);
    uint16_t hi = read(0xFFFB);
    pc = (hi << 8) | lo;

    cycles = 7;
}

uint8_t CPU6502::XXX(){
    return 0;
}