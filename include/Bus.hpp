#pragma once

#include <cstdint>
#include <array>
#include "IBus.hpp"

class CPU6502;

class Bus: public IBus{
public:
    // construtor
    Bus();
    // destrutor
    ~Bus() override;

    // RAM com 64 kB
    std::array<uint8_t, 64 * 1024> ram;

    void cpuWrite(uint16_t addr, uint8_t data) override;
    uint8_t cpuRead(uint16_t addr, bool bReadOnly = false) override;
};