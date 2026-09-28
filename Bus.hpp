#pragma once

#include <cstdint>
#include <array>

class CPU6502;

class Bus{
public:
    // construtor
    Bus();
    // destrutor
    ~Bus();

    // RAM com 64 kB
    std::array<uint8_t, 64 * 1024> ram;

    void cpuWrite(uint16_t addr, uint8_t data);
    uint8_t cpuRead(uint16_t addr, bool bReadOnly = false);
};