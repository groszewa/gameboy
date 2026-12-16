#pragma once

#include <array>
#include <cstdint>
#include "memory.h"

class FlatMemory : public Memory {
private:
    std::array<uint8_t, ADDRESS_SPACE_SIZE> flat_mem;
public:
    FlatMemory() {
        flat_mem.fill(0xff);
    }
    uint8_t read(uint16_t addr) override {
        return flat_mem[addr];
    }
    void write(uint16_t addr, uint8_t data) override {
        flat_mem[addr] = data;
    }
};
