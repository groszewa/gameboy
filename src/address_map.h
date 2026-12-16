#pragma once

#include <cstdint>
#include <stddef.h>

// Game Boy address space layout (Pan Docs memory map).
// Each region is a base address plus a size; regions tile the full
// 64KB space with no gaps. Tests hard-code literal addresses rather
// than including this header, so a wrong constant here fails a test
// instead of agreeing with it.
namespace addr_map {

inline constexpr uint16_t ROM_BASE = 0x0000;
inline constexpr size_t ROM_SIZE = 0x8000;

inline constexpr uint16_t VRAM_BASE = 0x8000;
inline constexpr size_t VRAM_SIZE = 0x2000;

inline constexpr uint16_t SRAM_BASE = 0xa000;
inline constexpr size_t SRAM_SIZE = 0x2000;

inline constexpr uint16_t WRAM_BASE = 0xc000;
inline constexpr size_t WRAM_SIZE = 0x2000;

inline constexpr uint16_t ECHO_BASE = 0xe000;
inline constexpr size_t ECHO_SIZE = 0x1e00;

inline constexpr uint16_t OAM_BASE = 0xfe00;
inline constexpr size_t OAM_SIZE = 0x00a0;

inline constexpr uint16_t NOT_USABLE_BASE = 0xfea0;
inline constexpr size_t NOT_USABLE_SIZE = 0x0060;

inline constexpr uint16_t IO_BASE = 0xff00;
inline constexpr size_t IO_SIZE = 0x0080;

inline constexpr uint16_t HRAM_BASE = 0xff80;
inline constexpr size_t HRAM_SIZE = 0x007f;

inline constexpr uint16_t IE_BASE = 0xffff;
inline constexpr size_t IE_SIZE = 0x0001;

// Regions are contiguous and cover the whole address space.
static_assert(ROM_BASE + ROM_SIZE == VRAM_BASE);
static_assert(VRAM_BASE + VRAM_SIZE == SRAM_BASE);
static_assert(SRAM_BASE + SRAM_SIZE == WRAM_BASE);
static_assert(WRAM_BASE + WRAM_SIZE == ECHO_BASE);
static_assert(ECHO_BASE + ECHO_SIZE == OAM_BASE);
static_assert(OAM_BASE + OAM_SIZE == NOT_USABLE_BASE);
static_assert(NOT_USABLE_BASE + NOT_USABLE_SIZE == IO_BASE);
static_assert(IO_BASE + IO_SIZE == HRAM_BASE);
static_assert(HRAM_BASE + HRAM_SIZE == IE_BASE);
static_assert(IE_BASE + IE_SIZE == 0x10000);

} // namespace addr_map
