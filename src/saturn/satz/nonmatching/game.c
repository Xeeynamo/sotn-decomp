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

s32 GetEnemyPlayerCharaAddr(void);
void func_060097B4(Unk0605CD90* arg0, s32 arg1);
void SCL_DisplayFrame(void);

extern s32 g_GameDataEnd;

#define _SPR2_
#include "../../lib/spr/spr.h"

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
