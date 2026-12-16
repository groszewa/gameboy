// Bus tests: address decoding and RAM-region behavior.
// Scoped to regions that stay plain RAM (WRAM, HRAM); ROM-space and
// MMIO cases land with cartridge decoding and I/O registers.

#include <doctest/doctest.h>

#include <cstdint>
#include <ios>

#include "bus.h"

// Write a per-address pattern over [start, end], then read it all back.
// Write-all-then-read-all catches address aliasing that an interleaved
// write/read loop would miss.
static void check_pattern_sweep(Bus& bus, int start, int end) {
    for (int addr = start; addr <= end; ++addr) {
        bus.write(static_cast<uint16_t>(addr),
                  static_cast<uint8_t>(addr ^ (addr >> 8)));
    }
    int violations = 0;
    int first_bad_addr = -1;
    for (int addr = start; addr <= end; ++addr) {
        uint8_t expected = static_cast<uint8_t>(addr ^ (addr >> 8));
        if (bus.read(static_cast<uint16_t>(addr)) != expected) {
            if (first_bad_addr < 0) {
                first_bad_addr = addr;
            }
            ++violations;
        }
    }
    CHECK_MESSAGE(violations == 0,
                  violations << " mismatches, first at 0x" << std::hex
                             << first_bad_addr);
}

TEST_CASE("bus: fresh reads are 0xff") {
    Bus bus;
    CHECK(bus.read(0xc000) == 0xff);
    CHECK(bus.read(0xdfff) == 0xff);
    CHECK(bus.read(0xff80) == 0xff);
    CHECK(bus.read(0xfffe) == 0xff);
}

TEST_CASE("bus: write/read round-trip at RAM boundaries") {
    Bus bus;
    bus.write(0xc000, 0x12);
    bus.write(0xdfff, 0x34);
    bus.write(0xff80, 0x56);
    bus.write(0xfffe, 0x78);
    CHECK(bus.read(0xc000) == 0x12);
    CHECK(bus.read(0xdfff) == 0x34);
    CHECK(bus.read(0xff80) == 0x56);
    CHECK(bus.read(0xfffe) == 0x78);
}

TEST_CASE("bus: overwrite wins") {
    Bus bus;
    bus.write(0xc000, 0x12);
    bus.write(0xc000, 0x34);
    CHECK(bus.read(0xc000) == 0x34);
}

TEST_CASE("bus: addresses are independent") {
    Bus bus;
    bus.write(0xc000, 0x12);
    bus.write(0xc001, 0x34);
    bus.write(0xd000, 0x56);
    CHECK(bus.read(0xc000) == 0x12);
    CHECK(bus.read(0xc001) == 0x34);
    CHECK(bus.read(0xd000) == 0x56);
}

TEST_CASE("bus: WRAM pattern sweep") {
    Bus bus;
    check_pattern_sweep(bus, 0xc000, 0xdfff);
}

TEST_CASE("bus: HRAM pattern sweep") {
    Bus bus;
    check_pattern_sweep(bus, 0xff80, 0xfffe);
}
