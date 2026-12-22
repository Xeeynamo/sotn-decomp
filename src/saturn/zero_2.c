// SPDX-License-Identifier: AGPL-3.0-or-later
#include "inc_asm.h"
#include "sattypes.h"
#include "zero.h"
#include "zero/fontmap.h"
#include "zero/text.h"
#include "zero/overlay.h"

void func_06019058(Entity* self) {
    if (self->step == 0) {
        self->step++;
    }
}

const s16 DAT_6019072 = 0;

static u16 LookupTblNoToVram(u16 arg0) {
    if (arg0 & 0x4000) {
        return LocalLookupTblNoToVram(arg0 & 0xFFF);
    } else {
        return SPR_2LookupTblNoToVram(arg0 & 0xFFF);
    }
}

static void SetUnk(Primitive* prim, u16* arg1) {
    prim->unk8 = arg1[0];
    prim->unkA = arg1[1];
}

void BottomCornerText(char* str, u8 leftAlign) {
    u8 toPrint[0x40];
    s32 textWidth;
    s32 primitiveCount;

    func_06019560(str, toPrint, &textWidth, &primitiveCount);
    g_unkGraphicsStruct.BottomCornerTextPrims =
        AllocPrimitives(0, primitiveCount + 4);
    if (g_unkGraphicsStruct.BottomCornerTextPrims != -1) {
        func_060190D8(textWidth, toPrint, leftAlign);
        g_unkGraphicsStruct.BottomCornerTextTimer = 0x130;
    }
}

void func_060190D8(s32 textWidth, u8* arg1, u8 leftAlign) {
    Primitive* prim;
    s32 xPos;
    s32 xPos2;
    SaturnSpriteResource* temp_r12;
    u16* ptr;
    u8* str;

    temp_r12 = DAT_060645EC[0xC];
    prim = &g_PrimBuf[g_unkGraphicsStruct.BottomCornerTextPrims];
    prim->type = 0x1004;
    prim->unk4 = 0x4C0;
    prim->unk6 = LookupTblNoToVram(temp_r12->flags) & 0x8FFF | 0x4000;
    prim->unk4 &= 0xFFC7;

    if (leftAlign) {
        prim->unk6 = prim->unk6;
    } else {
        prim->unk6 = prim->unk6 + 1;
    }

    textWidth <<= 3;

    if (leftAlign) {
        textWidth += 4;
    }
    if (leftAlign) {
        xPos = 8;
    } else {
        xPos = 0x109 - textWidth;
    }
    prim->x0 = prim->x3 = xPos;
    prim->x1 = prim->x2 = xPos + textWidth + 0x20;
    prim->y0 = prim->y1 = 0xD0;
    prim->y3 = prim->y2 = 0xDF;
    prim->priority = 0x1EE;
    prim->drawMode = 0x11;
    prim = prim->next;

    SetUnk(prim, DAT_0605AEC0[temp_r12->allocationIndex + 0]);
    prim->unk6 = LookupTblNoToVram(temp_r12->flags) & 0x8FFF | 0x4000;
    prim->unk4 &= 0xFFC7;
    prim->x0 = xPos - 8;
    prim->y0 = 0xCB;
    prim->priority = 0x1EF;
    prim = prim->next;

    SetUnk(prim, DAT_0605AEC0[temp_r12->allocationIndex + 1]);
    prim->unk6 = LookupTblNoToVram(temp_r12->flags) & 0x8FFF | 0x4000;
    prim->unk4 &= 0xFFC7;
    prim->x0 = xPos + textWidth + 0xE;
    prim->y0 = 0xCB;
    prim->priority = 0x1EF;
    prim = prim->next;

    prim->type = 0x1001;
    prim->unk4 = 0x1488;
    SetUnk(prim, DAT_0605AEC0[temp_r12->allocationIndex + 2]);
    prim->unk6 = LookupTblNoToVram(temp_r12->flags) & 0x8FFF | 0x4000;
    prim->unk4 &= 0xFFC7;
    prim->x0 = prim->x3 = xPos + 0xE;
    prim->x1 = prim->x2 = xPos + textWidth + 0xE;
    prim->y0 = prim->y1 = 0xCB;
    prim->y2 = prim->y3 = 0xE2;
    prim->priority = 0x1EF;
    prim = prim->next;

    xPos2 = xPos + 0x10;
    temp_r12 = DAT_060645EC[0xD];
    str = arg1;
    while (prim != NULL) {
        u8 ch = *str++;
        if (ch) {
            prim->unk8 = DAT_0605AEC0[temp_r12->allocationIndex][0];
            prim->unk8 += ch * 4;
            prim->unkA = 0x108;
            prim->unk6 = LookupTblNoToVram(temp_r12->flags) & 0x8FFF | 0x4000;
            prim->unk4 &= 0xFFC7;
            prim->priority = 0x1F0;
            prim->drawMode = 0;
            prim->x0 = xPos2;
            prim->y0 = 0xD4;
            prim = prim->next;
        }
        ch = *str++;
        if (ch) {
            prim->unk8 = DAT_0605AEC0[temp_r12->allocationIndex][0];
            prim->unk8 += ch * 4;
            prim->unkA = 0x108;
            prim->unk6 = LookupTblNoToVram(temp_r12->flags) & 0x8FFF | 0x4000;
            prim->unk4 &= 0xFFC7;
            prim->priority = 0x1F0;
            prim->drawMode = 0;
            prim->x0 = xPos2;
            prim->y0 = 0xCC;
            prim = prim->next;
        }

        if (ch >= 0xF0 && ch < 0xFD) {
            xPos2 += 12;
        } else {
            xPos2 += 8;
        }
    }
}

void func_06019560(u8* str, u8* out, s32* textWidth, s32* primitiveCount) {
    s32 count;
    s32 width;
    s32 i;
    u8 ch;

    width = 0;
    count = 0;
    memset(out, 0, 0x40);
    for (i = 0; i < 0x40; i += 2) {
        ch = *str++;
        if (ch == 0xFF) {
            ch = *str++;
            if (ch == 0) {
                break;
            }
            *out++ = ch;
        } else {
            *out++ = ch;
        }
        width++;
        if (ch) {
            count++;
        }
        ch = str[0];
        if (ch == 0xFF) {
            ch = str[1];
            if (ch == 0) {
                break;
            }
            if (ch != 0xFF) {
                *out = ch;
                count++;
                str += 2;
                out++;
            } else {
                out++;
            }
        } else {
            out++;
        }
    }
    *textWidth = width;
    *primitiveCount = count;
}

void func_060195F0(void) {
    DAT_060476A4 = 0;
    DAT_060476A0 = 0;
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f601960C, func_0601960C);

#define ExtractBit(x)                                                          \
    x & 1;                                                                     \
    x >>= 1

u16* func_0601992C(u16 ch);
u16* func_060199F8(u16 ch);

// very similar to func_80106A28
u16* func_0601972C(u16 ch) {
    u16* srcPtr;
    u16 row;
    u16* bitmap;
    u16* temp_r0;
    u16 val0, val1, val2;
    u16 b0, b1, b2, b3;
    s32 i;

    if ((DAT_0605C6E4 != 0) || (DAT_060476A4 != 0)) {
        temp_r0 = func_060199F8(ch);
    } else {
        temp_r0 = func_0601992C(ch);
    }
    if (temp_r0 == NULL) {
        return NULL;
    }
    DMA_CpuMemCopy2(DAT_06064500, temp_r0, 0x10);
    while (DMA_CpuResult() == DMA_CPU_BUSY) {
    }
    bitmap = DAT_06064500;
    srcPtr = DAT_06064520;
    for (i = 16; i > 0; --i) {
        val0 = val2 = val1 = 0;

        row = *bitmap;

        if (row & 0xF) {
            b0 = ExtractBit(row);
            b1 = ExtractBit(row);
            b2 = ExtractBit(row);
            b3 = ExtractBit(row);

            val2 |= (b0 * 3 + b1);
            val2 |= (b1 * 2 + b2 * 2) << 4;
            val2 |= (b2 + b3 * 3) << 8;
        } else {
            row >>= 4;
        }
        if (row & 0xF) {
            b0 = ExtractBit(row);
            b1 = ExtractBit(row);
            b2 = ExtractBit(row);
            b3 = ExtractBit(row);

            val2 |= (b0 * 3 + b1) << 12;
            val1 |= (b1 * 2 + b2 * 2);
            val1 |= (b2 + b3 * 3) << 4;
        } else {
            row >>= 4;
        }
        if (row & 0xF) {
            b0 = ExtractBit(row);
            b1 = ExtractBit(row);
            b2 = ExtractBit(row);
            b3 = ExtractBit(row);

            val1 |= (b0 * 3 + b1) << 8;
            val1 |= (b1 * 2 + b2 * 2) << 12;
            val0 |= (b2 + b3 * 3);
        } else {
            row >>= 4;
        }
        if (row & 0xF) {
            b0 = ExtractBit(row);
            b1 = ExtractBit(row);
            b2 = ExtractBit(row);
            b3 = ExtractBit(row);

            val0 |= (b0 * 3 + b1) << 4;
            val0 |= (b1 * 2 + b2 * 2) << 8;
            val0 |= (b2 + b3 * 3) << 12;
        } else {
            row >>= 4;
        }
        *srcPtr++ = val0;
        *srcPtr++ = val1;
        *srcPtr++ = val2;
        bitmap++;
    }
    return DAT_06064520;
}

u16 func_060198F4(u16 arg0) {
    SaturnFontGlyphMapping* glyph;
    u16* mapped;
    u16 key;
    u16 result;

    glyph = g_SaturnFontGlyphMappings;
    key = glyph->shiftJis;
    result = 0x1800;
    if (key != 0) {
        mapped = &glyph->characterOffset;
        do {
            if (key == arg0) {
                return *mapped;
            }
            glyph++;
            key = glyph->shiftJis;
            mapped += 2;
        } while (key != 0);
    }
    return result;
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f601992C, func_0601992C);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f60199F8, func_060199F8);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6019A7C, func_06019A7C);

// original name: INIT_NOW_LOADING
void func_06019FA0(s32 arg0) {
    func_0600C6E4(arg0);
    SetVdp2BackgroundColorRgb(0, 0, 0);
    if (arg0 == 0) {
        DAT_06057C90 = arg0;
        func_06019A7C(&DAT_06057C90, 80, 112, 0);
    }
}

void func_06019FE4(s32 arg0) {
    if (arg0 == 0) {
        func_06019A7C(&DAT_06057C90, 80, 112, 0);
    } else if (arg0 == 1) {
        func_0601A020();
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f601A020, func_0601A020);
