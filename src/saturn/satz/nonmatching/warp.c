// SPDX-License-Identifier: AGPL-3.0-or-later
#include <stdint.h>
#include "../../warp.h"

extern void* volatile SpGourTbl;
extern SaturnSpriteFrameHeader* g_WarpSpriteBank16Frames[];
extern s32 WarpBackgroundPhase;
extern s32 g_WarpActive;
extern s32 bg_color_angle[16];

void WarpRoomAnimateBg(Entity* self);
s32 AllocPrimitives(s32 type, s32 count);
void CreateEntityFromCurrentEntity(u16 entityId, Entity* entity);
void PlaySfxPositional(s32 sfxId);
void StartColorOffsetFade(s32, s32);
s32 rcos(s32 angle);
s32 rsin(s32 angle);
u16 SPR_2LookupTblNoToVram(u16 tableNo);
void func_060DC4D4(Entity* self);

typedef struct {
    Primitive* primBg;
    s32 unk7C;
    Primitive* primFade;
    s32 unk84;
    u16 fade;
    u16 fadeOut;
    Primitive* primClip;
} ET_WarpRoom2;

typedef struct {
    s32 unk78[3];
    s32 timer;
} ET_WarpSmallRock;

#define PLAYER_STATUS_READY_MASK 0xC5CF3EF7

extern u16 g_WarpEInitExplosion[5];

extern SaturnSpriteFrameHeader* g_SaturnSharedSpriteBank3Frames[];
extern void (*func_8010E168)(s32, s32);
extern void* volatile SpGourTbl;

s32 PlaySfxVolPan(s32 sfxId, s32 sfxVol, s16 sfxPan);
s32 EntityIsNearPlayer(Entity* entity);

typedef struct {
    s32 unk78;
    s32 unk7C;
    s16 angle;
    s16 offsetX;
    Primitive* prims;
    Primitive* prim88;
} ET_WarpDoor;

_Static_assert(__builtin_offsetof(ET_WarpDoor, prims) ==
                   __builtin_offsetof(ET_PrimHolder, prim),
               "door");
_Static_assert(sizeof(ET_WarpDoor) <= sizeof(Ext), "ext size");

#define DOOR(e) ((ET_WarpDoor*)&(e)->ext)

extern void* volatile SpGourTbl;

typedef struct {
    s32 unk78;
    u8 aliveTimer;
    u8 pad7D[3];
    s32 fallSpeed;
    s16 gravity;
    s16 sparkleTimer;
    s32 unk88;
    s32 unk8C;
    s32 castleFlag;
} ET_WarpPrizeDrop;

_Static_assert(__builtin_offsetof(ET_WarpPrizeDrop, fallSpeed) ==
                   __builtin_offsetof(ET_EquipItemDrop, fallSpeed),
               "fallSpeed");
_Static_assert(__builtin_offsetof(ET_WarpPrizeDrop, castleFlag) ==
                   __builtin_offsetof(ET_EquipItemDrop, castleFlag),
               "castleFlag");

extern u16 g_WarpEInitExplosion[5];
#include <string.h>
#include "../../game.h"

extern void* volatile SpGourTbl;

typedef struct {
    u16 blinkTimer;
    u8 pad7A[2];
    u8 aliveTimer;
    u8 pad7D[0xB];
    s16 iconSlot;
    u8 pad8A[6];
    s32 castleFlag;
} ET_WarpEquipDrop;

_Static_assert(__builtin_offsetof(ET_WarpEquipDrop, castleFlag) ==
                   __builtin_offsetof(ET_EquipItemDrop, castleFlag),
               "castleFlag");

extern void* volatile SpGourTbl;

extern void* volatile SpGourTbl;

typedef struct {
    u16 timer;
    u16 size;
    s32 speed;
    s32 accelY[12];
} ET_WarpEnemyBlood;

_Static_assert(sizeof(ET_WarpEnemyBlood) <= sizeof(Ext), "ext size");

static u16 Gray15(u32 c);

static u16 FlagsToVram(u16 flags);

static u16* GourEntry(Primitive* prim);

static u16 Gray15_b5(u32 c);

static u16 Gray15(u32 c) { return (c << 10) + (c << 5) + c + 0x8000; }

void func_060DC4D4(Entity* self) {
    ET_WarpRoom2* ext = (ET_WarpRoom2*)&self->ext;
    Primitive* prim = &g_PrimBuf[self->primIndex];
    u16* gour;
    s32 x = self->posX.i.hi;
    s32 y = self->posY.i.hi;
    s32 sin, cos, i, k;

    ext->primClip = prim;
    prim->type = 0x1008;
    prim->x0 = 0x78;
    prim->y0 = 0x70;
    prim->x2 = 0xC7;
    prim->y2 = 0xBB;
    prim->priority = 1;
    prim->drawMode = DRAW_DEFAULT;
    prim = prim->next;
    prim->type = 0x1008;
    prim->x0 = DAT_0605AEA0[0].x;
    prim->y0 = DAT_0605AEA0[0].y;
    prim->x2 = DAT_0605AEA0[1].x;
    prim->y2 = DAT_0605AEA0[1].y;
    prim->priority = 32;
    prim->drawMode = DRAW_DEFAULT;
    prim = prim->next;
    ext->primBg = prim;
    for (i = 0; i < 16; i++, prim = prim->next) {
        prim->type = 0x1004;
        prim->unk4 = 0x4C0 | 4;
        prim->unk6 = (s16)0xFFFF;
        gour = (u16*)SpGourTbl + prim->unk1C * 4;
        for (k = 0; k < 4; k++) {
            gour[k] = 0xC210;
        }
        rsincos(i << 8, &sin, &cos);
        prim->x0 = x + (((cos >> 4) * 64) >> 8);
        prim->y0 = y - (((sin >> 4) * 64) >> 8);
        rsincos((i + 1) << 8, &sin, &cos);
        prim->x1 = x + (((cos >> 4) * 64) >> 8);
        prim->y1 = y - (((sin >> 4) * 64) >> 8);
        prim->x2 = prim->x3 = x;
        prim->y2 = prim->y3 = y;
        prim->priority = 5;
        prim->drawMode = DRAW_DITHERING | DRAW_COLORS | DRAW_UNK02;
    }
    ext->fade = 0;
    ext->primFade = prim;
    prim->type = 0x1004;
    prim->unk4 = 0x4C0 | 3;
    prim->x0 = prim->x3 = 120;
    prim->x1 = prim->x2 = 0xC8;
    prim->y0 = prim->y1 = 112;
    prim->y2 = prim->y3 = 0xC0;
    prim->unk6 = (s16)0xC210;
    prim->priority = 17;
    prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_UNK02 | DRAW_TRANSP;
    prim = prim->next;
    prim->type = 0x1000;
    prim->unk4 = 0x488;
    prim->unk8 = DAT_0605AEC0[g_WarpSpriteBank16.allocationIndex + 5][0];
    prim->unkA = DAT_0605AEC0[g_WarpSpriteBank16.allocationIndex + 5][1];
    prim->unk6 = SPR_2LookupTblNoToVram(1);
    prim->unk4 &= ~0x38;
    prim->unk6 = (prim->unk6 & 0x8FFF) | 0x7000;
    prim->x0 = 0x78;
    prim->y0 = 0x6C;
    prim->priority = 31;
    prim->drawMode = DRAW_DEFAULT;
}
