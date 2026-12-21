// SPDX-License-Identifier: AGPL-3.0-or-later
#include "sattypes.h"
#include "warp.h"

u16 aluric_subweapons_id[10] = {
    0, 14, 15, 17, 16, 19, 18, 20, 21, 22,
};

s16 g_PrizeDropCollisionOffsets[4] = {-6, 4, 0, -8};

extern char g_WarpGoldText5000[];
extern char g_WarpGoldText2000[];
extern char g_WarpGoldText1000[];
extern char g_WarpGoldText700[];
extern char g_WarpGoldText400[];
extern char g_WarpGoldText250[];
extern char g_WarpGoldText100[];
extern char g_WarpGoldText50[];
extern char g_WarpGoldText25[];
extern char g_WarpGoldText1[];

char* g_WarpGoldCollectTexts[10] = {
    g_WarpGoldText1,    g_WarpGoldText25,   g_WarpGoldText50,
    g_WarpGoldText100,  g_WarpGoldText250,  g_WarpGoldText400,
    g_WarpGoldText700,  g_WarpGoldText1000, g_WarpGoldText2000,
    g_WarpGoldText5000,
};

u8 g_WarpPrizeAnim00[] = {1, 0x0E, 0, 0};
u8 g_WarpPrizeAnim01[] = {
    2,    3, 6,    4, 5,    5,    5, 6,    4, 7,    3, 8,    4, 9, 5,
    0x0A, 5, 0x0B, 6, 0x0C, 7,    3, 6,    4, 5,    5, 5,    6, 4, 7,
    3,    8, 4,    9, 5,    0x0A, 5, 0x0B, 6, 0x0C, 2, 0x0D, 0, 0,
};
u8 g_WarpPrizeAnim02[] = {
    4, 0x14, 7, 0x15, 6, 0x16, 3, 0x17, 3, 0x18, 6, 0x19, 2, 0x15, 0, 0,
};
u8 g_WarpPrizeAnim03[] = {1, 0x1A, 0, 0};
u8 g_WarpPrizeAnim04[] = {1, 0x1B, 0, 0};
u8 g_WarpPrizeAnim05[] = {1, 0x1C, 0, 0};
u8 g_WarpPrizeAnim06[] = {1, 0x1D, 0, 0};
u8 g_WarpPrizeAnim07[] = {1, 0x1E, 0, 0};
u8 g_WarpPrizeAnim08[] = {1, 0x1F, 0, 0};
u8 g_WarpPrizeAnim09[] = {1, 0x20, 0, 0};
u8 g_WarpPrizeAnim10[] = {1, 0x21, 0, 0};
u8 g_WarpPrizeAnim11[] = {
    2,    0x22, 2,    0x23, 2,    0x24, 2,    0x25, 2,
    0x26, 2,    0x27, 2,    0x28, 2,    0x29, 0,    0,
};
u8 g_WarpPrizeAnim12[] = {
    0x1A, 0x0F, 6, 0x10, 4, 0x11, 2, 0x12, 4, 0x11, 6, 0x10, 0, 0,
};
u8 g_WarpPrizeAnim13[] = {1, 0x13, 0, 0};
u8 g_WarpPrizeAnim14[] = {
    5,    0x42, 5,    0x43, 5,    0x44, 5,    0x45, 5,
    0x46, 5,    0x47, 5,    0x48, 5,    0x49, 0,    0,
};
u8 g_WarpPrizeAnim15[] = {
    5,    0x3A, 5,    0x3B, 5,    0x3C, 5,    0x3D, 5,
    0x3E, 5,    0x3F, 5,    0x40, 5,    0x41, 0,    0,
};
u8 g_WarpPrizeAnim16[] = {
    5,    0x2A, 5,    0x2B, 5,    0x2C, 5,    0x2D, 5,
    0x2E, 5,    0x2F, 5,    0x30, 5,    0x31, 0,    0,
};
u8 g_WarpPrizeAnim17[] = {
    5,    0x32, 5,    0x33, 5,    0x34, 5,    0x35, 5,
    0x36, 5,    0x37, 5,    0x38, 5,    0x39, 0,    0,
};
u8 g_WarpPrizeAnim18[] = {
    5,    0x4A, 5,    0x4B, 5,    0x4C, 5,    0x4D, 5,
    0x4E, 5,    0x4F, 5,    0x50, 5,    0x51, 0,    0,
};
u8 g_WarpPrizeAnim19[] = {
    5,    0x52, 5,    0x53, 5,    0x54, 5,    0x55, 5,
    0x56, 5,    0x57, 5,    0x58, 5,    0x59, 0,    0,
};
u8 g_WarpPrizeAnim20[] = {
    5,    0x5A, 5,    0x5B, 5,    0x5C, 5,    0x5D, 5,
    0x5E, 5,    0x5F, 5,    0x60, 5,    0x61, 0,    0,
};
u8 g_WarpPrizeAnim21[] = {
    5,    0x62, 5,    0x63, 5,    0x64, 5,    0x65, 5,
    0x66, 5,    0x67, 5,    0x68, 5,    0x69, 0,    0,
};
u8 g_WarpPrizeAnim22[] = {
    5,    0x6A, 5,    0x6B, 5,    0x6C, 5,    0x6D, 5,
    0x6E, 5,    0x6F, 5,    0x70, 5,    0x71, 0,    0,
};
u8 g_WarpPrizeAnim23[] = {1, 0x8F, 0, 0};

u8* g_WarpPrizeAnimations[24] = {
    g_WarpPrizeAnim00, g_WarpPrizeAnim01, g_WarpPrizeAnim02, g_WarpPrizeAnim03,
    g_WarpPrizeAnim04, g_WarpPrizeAnim05, g_WarpPrizeAnim06, g_WarpPrizeAnim07,
    g_WarpPrizeAnim08, g_WarpPrizeAnim09, g_WarpPrizeAnim10, g_WarpPrizeAnim11,
    g_WarpPrizeAnim12, g_WarpPrizeAnim13, g_WarpPrizeAnim14, g_WarpPrizeAnim15,
    g_WarpPrizeAnim16, g_WarpPrizeAnim17, g_WarpPrizeAnim18, g_WarpPrizeAnim19,
    g_WarpPrizeAnim20, g_WarpPrizeAnim21, g_WarpPrizeAnim22, g_WarpPrizeAnim23,
};
