#pragma once

#include <cstdint>

class IBus{
public:
    // destrutor virtual
    virtual ~IBus() = default;

    // métodos virtuais, qualquer classe herdada é obrigada a implementar
    virtual void cpuWrite(uint16_t addr, uint8_t data) = 0;
    virtual uint8_t cpuRead(uint16_t addr, bool bReadOnly = false) = 0;
};