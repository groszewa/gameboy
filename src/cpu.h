#pragma once

#include <cstdint>
#include "memory.h"
#include "microcode.h"

// Sharp LR35902 CPU core.
// Reference: Pan Docs (https://gbdev.io/pandocs/) — CPU registers & instruction set.
class Cpu {
public:
    explicit Cpu(Memory& mem);
    void reset();

    // Executes a single instruction and returns elapsed cycles
    int step();

    uint8_t a, b, c, d, e, h, l;
    uint8_t f; // flags
    uint16_t pc;

    // Flag bits (upper nibble of F)
    static constexpr uint8_t FLAG_Z = 0x80;
    static constexpr uint8_t FLAG_N = 0x40;
    static constexpr uint8_t FLAG_H = 0x20;
    static constexpr uint8_t FLAG_C = 0x10;

    // Flag getters and setters for convenience
    bool get_z_flag();
    void set_z_flag(bool v);
    bool get_n_flag();
    void set_n_flag(bool v);
    bool get_h_flag();
    void set_h_flag(bool v);
    bool get_c_flag();
    void set_c_flag(bool v);

private:
    Memory& mem;
    Microcode ucode;

    uint8_t fetch8();

    struct Flags {
        bool z, n, h, c;
    };

    struct AluResult {
        uint8_t value;
        Flags flags;
    };

    void apply_flags(Flags f);
    void load_flags(uint8_t v);

    static AluResult alu_add(uint8_t lhs, uint8_t rhs, bool carry_in);

    // Thin wrappers: apply result to a/f
    void add8(uint8_t rhs);
    void adc8(uint8_t rhs);
    void xor8(uint8_t rhs);
};
