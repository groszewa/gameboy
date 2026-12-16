#pragma once

#include <cstdint>
#include <stddef.h>

class Memory {
public:
    static constexpr size_t ADDRESS_SPACE_SIZE = 0x10000;

    virtual ~Memory() = default;
    virtual uint8_t read(uint16_t addr) = 0;
    virtual void write(uint16_t addr, uint8_t value) = 0;
};
