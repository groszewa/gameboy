#pragma once

#include <cstdint>
#include <array>

#include "address_map.h"
#include "memory.h"

// Memory bus: decodes the 16-bit address space into cartridge ROM/RAM,
// VRAM, WRAM, I/O registers, etc. See the Pan Docs memory map.
class Bus : public Memory {
public:
    Bus();
    uint8_t read(uint16_t addr) override;
    void write(uint16_t addr, uint8_t value) override;

private:
    // TODO: address decoding; cartridge, RAM regions, I/O registers.
    std::array<uint8_t, ADDRESS_SPACE_SIZE> mem;
};
