// SPDX-License-Identifier: AGPL-3.0-or-later
#include "../../zero.h"
#include "../../game.h"
#include "../../zero/overlay.h"

void func_0600C1A0(void);
s32 func_800F0CD8(u16);
void InitServant(s32 mode);
void func_06074BF4(void);
void PlaySfx(s32 sfxId);

extern s32 DAT_0608550C;
extern s16 g_AlternateStatusHudSpriteOffsets[];
extern u16 g_AlternateStatusHudPrimitiveLayout[16];
s32 func_06012F7C(void);
s32 func_0607284C(void);

s32 GetEnemyPlayerCharaAddr(void);
void func_060097B4(Unk0605CD90* arg0, s32 arg1);
void SCL_DisplayFrame(void);

extern s32 g_GameDataEnd;

#define _SPR2_
#include "../../lib/spr/spr.h"

static u16 LookupTblNoToVram_b2(u16 arg0);

void func_0606C774(u16 layoutId) {
    SaturnLayerCompressedSizes* sizes = &DAT_060645F4[layoutId];
    SaturnLayerMapOffsets* offsets = &DAT_06064654[layoutId];
    SaturnRoomLayerSetup* setup = &DAT_0606466C[layoutId];
    Unk0605CD90* layer = DAT_0605CD90;
    s32 extra = 0;
    s32 i, k, size;
    u16* map;
    u8* base;

    Scl_s_reg.dispenbl = 0;
    SclProcess = 1;
    if (g_CurrentRoom.stageID == 0x1A || g_CurrentRoom.stageID == 0x18 ||
        g_CurrentRoom.stageID == 0x39) {
        extra = GetEnemyPlayerCharaAddr();
    }
    base = (u8*)&DAT_00252000 + extra;
    for (i = 0; i < 3; i++, layer++) {
        layer->unk18 = sizes->layers[i].characterGraphics;
        layer->unk1C = sizes->layers[i].palettes;
        layer->unk20 = sizes->layers[i].tilemap;
        layer->unkC = base + offsets->layers[i].characterGraphics;
        layer->unk10 = base + offsets->layers[i].palettes;
        layer->unk14 = base + offsets->layers[i].tilemap;
        layer->divisorX = setup->layers[i].scrollDivisorX;
        layer->divisorY = setup->layers[i].scrollDivisorY;
        layer->flags = setup->layers[i].wrapFlags;
        func_060097B4(layer, i);
        if (layer->unk18 != 0) {
            Scl_s_reg.dispenbl |= 2 << i;
            SclProcess = 1;
            DAT_0605D6C0[i].tileFlags = 7;
            map = (u16*)DAT_0605D7DC;
            DAT_0605C120[i] = (s16*)map;
            size = DecompressLZSS((u8*)layer->unk14, (u8*)map, layer->unk20);
            for (k = 0; k < size / 2; k++) {
                map[k] = (u16)((map[k] >> 8) | (map[k] << 8));
            }
            DAT_0605D7DC += size;
            if ((uptr)DAT_0605D7DC & 1) {
                DAT_0605D7DC++;
            }
            layer->width = map[0];
            layer->height = map[1];
        } else {
            Scl_s_reg.dispenbl &= ~(2 << i);
            SclProcess = 1;
        }
    }
    SCL_DisplayFrame();
    DAT_0605c680.unk24 = 0;
    DAT_0605c680.unk28 =
        (s32)((double)(DAT_0605CD90[0].width * 8 - 320) * 65536.0);
    DAT_0605c680.unk2C = 0x000A0000;
    DAT_0605c680.unk30 =
        (s32)((double)(DAT_0605CD90[0].height * 8 - 256) * 65536.0);
    size = DAT_060645C8[layoutId].dataSize;
    DecompressLZSS(
        base + DAT_060645C8[layoutId].dataOffset, DAT_0608FFF8, size);
}

s32 func_0607284C(void) {
    switch ((u32)DAT_0608550C) {
    case 0:
    case 1:
        break;
    case 2:
        if (CdSoundCommandQueueEmpty() == 0) {
            return 1;
        }
        break;
    case 3:
        if (func_06012F7C() == 0) {
            return 1;
        }
        DAT_0608550C = 0;
        return 0;
    default:
        DAT_0608550C = 0;
        return 0;
    }
    DAT_0608550C++;
    return 1;
}

static u16 LookupTblNoToVram_b2(u16 arg0) {
    if (arg0 & 0x4000) {
        return LocalLookupTblNoToVram(arg0 & 0xFFF);
    }
    return SPR_2LookupTblNoToVram(arg0 & 0xFFF);
}

void func_0607672C(void) {
    Primitive* prim;
    s16* ofs;
    s16* t;
    s32 i;

    D_801397FC = 0;
    D_80139008 = 0;
    g_PlayerHud.unk28 = 0;
    D_8003C744 = 0;
    g_PlayerHud.unk0C = 0x190;
    g_PlayerHud.unk10 = 0x190;
    g_PlayerHud.unk14 = 0x40;
    g_PlayerHud.unk18 = 0;
    g_PlayerHud.unk20 = 0x64;
    g_PlayerHud.unk1C = 0x64;
    g_PlayerHud.unk24 = 0;
    g_PlayerHud.primIndex1 = AllocPrimitives(0, 8);
    ofs = g_AlternateStatusHudSpriteOffsets;
    for (prim = &g_PrimBuf[g_PlayerHud.primIndex1]; prim != NULL;
         prim = prim->next) {
        u16* ptr = DAT_0605AEC0[(u16)DAT_06086388->allocationIndex + *ofs++];
        prim->unk8 = ptr[0];
        prim->unkA = ptr[1];
        prim->unk6 =
            (LookupTblNoToVram_b2(DAT_06086388->flags + *ofs++) & 0x8FFF) |
            0x4000;
    }

    t = (s16*)g_AlternateStatusHudPrimitiveLayout;
    prim = &g_PrimBuf[g_PlayerHud.primIndex1];
    prim->x0 = t[0];
    prim->y0 = t[1];
    t += 2;
    prim->priority = 0x1BF;
    prim->drawMode = 0x2000;
    prim = prim->next;

    prim->type = 0x1001;
    prim->unk4 = 0x1480;
    prim->x0 = t[0];
    prim->y0 = t[1];
    t += 2;
    prim->y2 = prim->y0 - 0x20;
    prim->x2 = prim->x0 + 8;
    prim->priority = 0x1C0;
    prim->drawMode = 0x2000;
    prim = prim->next;

    prim->type = 0x1004;
    prim->unk4 = 0x04C0;
    prim->x0 = t[0];
    prim->y0 = t[1];
    t += 2;
    prim->y2 = prim->y0 - 0x20;
    prim->x1 = prim->x2 = prim->x0 + 4;
    prim->y1 = prim->y0;
    prim->x3 = prim->x0;
    prim->y3 = prim->y2;
    prim->priority = 0x1BE;
    prim->drawMode = 0x2000;

    for (i = 0; i < 4; i++) {
        prim = prim->next;
        prim->x0 = t[0];
        prim->y0 = t[1];
        t += 2;
        prim->priority = 0x1C0;
        prim->drawMode = 0x2000;
    }

    prim = prim->next;
    prim->x0 = t[0];
    prim->y0 = t[1];
    prim->priority = 0x1BF;
    prim->drawMode = 0x2000;

    for (prim = &g_PrimBuf[g_PlayerHud.primIndex1]; prim != NULL;
         prim = prim->next) {
        prim->unk4 &= 0xFFC7;
    }
}

Uint32 MTH_GetRand(void) {
    g_GameDataEnd = g_GameDataEnd * 5 + 0x3573;
    return g_GameDataEnd;
}
