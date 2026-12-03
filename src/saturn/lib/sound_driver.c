#include "sattypes.h"

// clang-format off

// sound area map
u16 DAT_0603AA40[] = {
    0x1000, 0xB000, 0x8000, 0x57BC, // sequence data, ID num: 0, start address: 0xB000,  L: 1, area size: 0x57BC
    0x0001, 0x07BC, 0x8003, 0x2B64, // tone data,     ID num: 0, start address: 0x107BC, L: 1, area size: 0x32B64
    0x1104, 0x3320, 0x8000, 0x0878, // sequence data, ID num: 1, start address: 0x43320, L: 1, area size: 0x878
    0x0104, 0x3B98, 0x8000, 0xA790, // tone data,     ID num: 1, start address: 0x43B98, L: 1, area size: 0xA790
    0x1204, 0xE328, 0x8000, 0x0800, // sequence data, ID num: 2, start address: 0x4E328, L: 1, area size: 0x800
    0x1304, 0xEB28, 0x8000, 0x1260, // sequence data, ID num: 3, start address: 0x4EB28, L: 1, area size: 0x1260
    0x0204, 0xFD88, 0x8002, 0x6278, // tone data,     ID num: 2, start address: 0x4FD88, L: 1, area size: 0x26278
    0xFFFF, 0x0000,
};

// clang-format on

// 68k sound driver
u16 g_SoundDriver68k[] = {
#include "snd_driver_68k.inc"
};
