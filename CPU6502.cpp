#include "CPU6502.hpp"
#include "Bus.hpp"

CPU6502::CPU6502(){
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
}

void CPU6502::connectBus(Bus *bus){
    CPU6502::m_bus = bus;
}

uint8_t CPU6502::read(uint16_t addr){
    return CPU6502::m_bus->cpuRead(addr);
}

void CPU6502::write(uint16_t addr, uint8_t data){
    CPU6502::m_bus->cpuWrite(addr, data);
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

uint8_t CPU6502::XXX(){
    return 0;
}