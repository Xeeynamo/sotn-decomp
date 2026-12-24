// SPDX-License-Identifier: AGPL-3.0-or-later
#include "inc_asm.h"
#include "sattypes.h"

#include "warp.h"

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

extern s32 g_WarpActive;
extern Point16 WarpRoomCoords[];
extern s32 WarpBackgroundAmplitiude;
extern s32 WarpBackgroundBrightness;
extern s32 WarpBackgroundPhase;
extern s32 DestinationWarpRoom;

void func_060DC4D4(Entity* self);
void WarpRoomAnimateBg(Entity* self);
void StartColorOffsetFade(s32, u16);
void FreePrimitives(s32);
void AddToInventory(u16 id, EquipKind kind);
void PlaySfxVolPan();

#define PLAYER_STATUS_READY_MASK 0xC5CF3EF7

void EntityWarpRoom(Entity* self) {
    Primitive* prim;
    s32 i;
    Entity* entity;
    s32 move_room;
    s32 moveX, moveY;
    Point16* warpCoords;
    s32 primIndex;
    u16 c;

    switch (self->step) {
    case 0:
        TekiInit(self, 5);
        self->step++;
        primIndex = AllocPrimitives(3, 26);
        if (primIndex == -1) {
            self->step = 0;
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        func_060DC4D4(self);
        WarpBackgroundAmplitiude = 0x100;
        for (i = 0; i < 0x20; i++) {
            entity = AllocEntity(&g_Entities[0xA0], &g_Entities[0x100]);
            if (entity != NULL) {
                CreateEntityFromCurrentEntity(UNK_ENTITY_17, entity);
                entity->posY.i.hi = 0xCC - g_Tilemap.scrollY.i.hi;
                entity->posX.i.hi = (Random() & 0x7F) + 0x60;
            }
        }
        self->hitboxState = 1;
        self->hitboxOffY += 0x10;
        self->hitboxWidth = 2;
        self->hitboxHeight = 0x10;
        g_CastleFlags[WRP_UNLOCKS] |= 1;
        g_CastleFlags[WRP_UNLOCKS] |= 1 << self->params;
        g_WarpActive = 0;
        moveX = PLAYER.posX.i.hi + g_Tilemap.scrollX.i.hi;
        if (moveX > 0x78 && moveX < 0xC8) {
            g_Player.padSim = PAD_NONE;
            g_Player.demo_timer = 0x10;
            g_PauseAllowed = false;
            self->step = 5;
            g_WarpActive = 1;
            break;
        }
        /* fallthrough */
    case 1:
        if (self->hitFlags != 0 && g_pads[0].pressed & PAD_UP) {
            if (D_80097C98 == 0 &&
                !(g_Player.status & PLAYER_STATUS_READY_MASK)) {
                g_Player.padSim = PAD_NONE;
                g_Player.demo_timer = 0x80;
                g_PauseAllowed = false;
                entity = &PLAYER;
                entity->velocityX = 0;
                entity->velocityY = 0;
                self->step++;
            }
        }
        break;

    case 2:
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x80;
        g_PauseAllowed = false;
        entity = &PLAYER;
        g_unkGraphicsStruct.g_zEntityCenter = 9;
        if (entity->unk0 != NULL) {
            entity->unk0->zPriority = 9;
        }
        prim = self->ext.warpRoom.primFade;
        self->ext.warpRoom.unk88_2 += 2;
        c = (self->ext.warpRoom.unk88_2 >> 4) + 0x10;
        prim->unk6 = RGB16_COLOR(c, c, c);
        if (self->ext.warpRoom.unk88_2 > 0x60) {
            g_WarpActive = 1;
            PlaySfx(SFX_TELEPORT_BANG_B);
            StartColorOffsetFade(2, 0x7F);
            self->step++;
        }
        break;

    case 3:
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x80;
        g_PauseAllowed = false;
        entity = &PLAYER;
        g_unkGraphicsStruct.g_zEntityCenter = 9;
        if (entity->unk0 != NULL) {
            entity->unk0->zPriority = 9;
        }
        prim = self->ext.warpRoom.primFade;
        prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_TRANSP;
        if (self->ext.warpRoom.unk88_2 < 0xF0) {
            self->ext.warpRoom.unk88_2 += 2;
            c = (self->ext.warpRoom.unk88_2 >> 4) + 0x10;
            prim->unk6 = RGB16_COLOR(c, c, c);
        }
        if (DAT_0605BECC == 0) {
            self->step++;
        }
        break;

    case 4:
        move_room = self->params + 1;
        for (i = 0; i < 6; i++) {
            if (move_room > 5) {
                move_room = 0;
            }
            if (g_CastleFlags[WRP_UNLOCKS] & (1 << move_room)) {
                break;
            }
            move_room++;
        }
        DestinationWarpRoom = move_room;
        warpCoords = &WarpRoomCoords[move_room];
        moveX = warpCoords->x - g_Tilemap.left;
        moveY = warpCoords->y - g_Tilemap.top;
        entity = &PLAYER;
        entity->posX.i.hi += moveX * 0x140;
        entity->posY.i.hi += moveY * 0x100;
        self->step = 0x80;
        D_80097C98 = 2;
        break;

    case 5:
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x10;
        g_PauseAllowed = false;
        entity = &PLAYER;
        g_unkGraphicsStruct.g_zEntityCenter = 0x90;
        if (entity->unk0 != NULL) {
            entity->unk0->zPriority = 0x90;
        }
        prim = self->ext.warpRoom.primFade;
        self->ext.warpRoom.unk88_2 = 0;
        prim->unk6 = RGB16_COLOR(16, 16, 16);
        self->ext.warpRoom.unk8A = 0xF8;
        self->step++;
        /* fallthrough */
    case 6:
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x10;
        g_PauseAllowed = false;
        self->ext.warpRoom.unk8A -= 4;
        if (DAT_0605BECC == 0) {
            self->ext.warpRoom.unk8A = 0;
            g_PauseAllowed = true;
            self->step = 1;
        }
        if (self->ext.warpRoom.unk8A < 0x28) {
            g_WarpActive = 0;
        }
        break;
    }
    WarpRoomAnimateBg(self);
}

// inlined in case 0 of EntityWarpRoom on PSX
INCLUDE_ASM("asm/saturn/warp/f_nonmat", f60DC4D4, func_060DC4D4);

typedef struct {
    u16 entry[4];
} SprGourTbl;

extern SprGourTbl* SpGourTbl;

static SprGourTbl* GetGourTbl(u16 idx) { return &SpGourTbl[idx]; }

extern u32 bg_color_angle[];

// inlined in the final chunk of code from EntityWarpRoom on PSX
void WarpRoomAnimateBg(Entity* self) {
    Primitive* prim;
    s32 r, g, b;
    s32 i;
    s32 angle;

    WarpBackgroundPhase += 0x10;
    WarpBackgroundBrightness = (rsin(WarpBackgroundPhase) >> 8) + 0xD0;
    if (WarpBackgroundBrightness < 0) {
        WarpBackgroundBrightness = 0;
    } else if (WarpBackgroundBrightness > 0xFF) {
        WarpBackgroundBrightness = 0xFF;
    }

    WarpBackgroundAmplitiude = (rcos(WarpBackgroundPhase) >> 8) + 0xD0;
    prim = self->ext.warpRoom.primBg;
    for (i = 0; i < 0x10; i++) {
        SprGourTbl* gourTbl = GetGourTbl(prim->unk1C);

        angle = bg_color_angle[(i + 0) % 0x10];
        r = ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 0x800;
        angle = bg_color_angle[(i + 5) % 0x10];
        g = ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 0x800;
        angle = bg_color_angle[(i + 10) % 0x10];
        b = ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 0x800;
        gourTbl->entry[0] = RGB16_COLOR(r, g, b);

        angle = bg_color_angle[(i + 1) % 0x10];
        r = ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 0x800;
        angle = bg_color_angle[(i + 6) % 0x10];
        g = ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 0x800;
        angle = bg_color_angle[(i + 11) % 0x10];
        b = ((rsin(angle) + 0x1000) >> 6) * WarpBackgroundAmplitiude / 0x800;
        gourTbl->entry[1] = RGB16_COLOR(r, g, b);

        r = g = b = WarpBackgroundBrightness / 8;
        gourTbl->entry[2] = gourTbl->entry[3] = RGB16_COLOR(r, g, b);
        bg_color_angle[i] += 0x20;
        prim = prim->next;
    }
}

void EntityWarpSmallRocks(Entity* self) {
    SpriteObject* sprite;
    s32 x, y;
    s32 rotation;
    s16 angle;

    switch (self->step) {
    case 0:
        TekiInit(self, 5);
        self->step++;
        sprite = CreateSpriteObject(
            g_WarpSpriteBank16.allocationIndex, g_WarpSpriteBank16.flags,
            g_WarpSpriteBank16.images, 1);
        self->unk0 = sprite;
        self->drawFlags = ENTITY_ROTATE;
        self->rotate = Random() * 0x10;
        self->animCurFrame = (Random() % 5) + 1;
        sprite->flags |= FLAG_UNK_40;
        func_0600AFA8(sprite, g_WarpSpriteBank16Frames[self->animCurFrame]);
        if (g_WarpActive != 0) {
            self->posY.i.hi = (Random() & 0x1F) + 0x90;
            self->step = 4;
            break;
        }
    case 1:
        if (g_WarpActive != 0) {
            self->ext.warpRoom.unk88 = Random() & 0x3F;
            self->velocityY = FIX(-4);
            self->step++;
        }
        break;

    case 2:
        if (self->ext.warpRoom.unk88 != 0) {
            self->ext.warpRoom.unk88--;
        } else {
            MoveEntity(self);
            self->velocityY += FIX(0.25);
            if (self->velocityY > FIX(-1.0)) {
                self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
                self->scaleX = self->scaleY = 0x100;
                self->step++;
            }
        }
        break;

    case 3:
        x = 0xA0 - self->posX.i.hi;
        y = 0xA0 - self->posY.i.hi;
        angle = ratan2(y, x);
        self->velocityX = rcos(angle) * 0x20;
        self->velocityY = rsin(angle) * 0x20;
        MoveEntity(self);
        rotation = x * x + y * y;
        rotation = SquareRoot0(rotation);
        rotation *= 2;
        if (rotation > 0x100) {
            rotation = 0x100;
        }
        self->scaleX = self->scaleY = rotation;
        if (rotation < 8) {
            DestroyEntity(self);
            return;
        }
        break;

    case 4:
        angle = self->rotate += ROT(2.8125);
        self->velocityY = rsin(angle) * 4;
        if (g_WarpActive == 0) {
            self->ext.warpRoom.unk88 = 0x10;
            self->step++;
        }
        break;

    case 5:
        if (--self->ext.warpRoom.unk88 == 0) {
            PlaySfxPositional(SFX_WALL_DEBRIS_B);
        }
        MoveEntity(self);
        self->velocityY += FIX(0.1875);
        y = self->posY.i.hi + g_Tilemap.scrollY.i.hi + 5;
        if (y > 0xD0) {
            self->posY.i.hi = 0xCB - g_Tilemap.scrollY.i.hi;
            self->step = 1;
        }
        break;
    }

    if (self->unk0 != NULL) {
        sprite = self->unk0;
        sprite->posX = self->posX.val;
        sprite->posY = self->posY.val;
        if (self->drawFlags & (ENTITY_SCALEX | ENTITY_SCALEY)) {
            sprite->scaleY = sprite->scaleX = self->scaleX / 4;
        } else {
            sprite->scaleY = sprite->scaleX = 0x40;
        }
        if (self->drawFlags & ENTITY_ROTATE) {
            sprite->rotate = self->rotate;
        } else {
            sprite->rotate = 0;
        }
    }
}

const char g_WarpGoldText5000[] = _S("$5000");
const char g_WarpGoldText2000[] = _S("$2000");
const char g_WarpGoldText1000[] = _S("$1000");
const char g_WarpGoldText700[] = _S("$700");
const char g_WarpGoldText400[] = _S("$400");
const char g_WarpGoldText250[] = _S("$250");
const char g_WarpGoldText100[] = _S("$100");
const char g_WarpGoldText50[] = _S("$50");
const char g_WarpGoldText25[] = _S("$25");
const char g_WarpGoldText1[] = _S("$1");

static void PrizeDropFall(void) {
    Entity* self = g_CurrentEntity;

    if (self->velocityY >= 0) {
        self->ext.equipItemDrop.fallSpeed += self->ext.equipItemDrop.gravity;
        self->velocityX = self->ext.equipItemDrop.fallSpeed;
        if (self->velocityX == FIX(1) || self->velocityX == FIX(-1)) {
            self->ext.equipItemDrop.gravity = -self->ext.equipItemDrop.gravity;
        }
    }
    if (self->velocityY < FIX(0.25)) {
        self->velocityY += FIX(0.125);
    }
}

static void PrizeDropFall2(u16 arg0) {
    Collider collider;
    Entity* self;

    self = g_CurrentEntity;
    if (self->velocityY < 0) {
        CheckCollision(self->posX.val, self->posY.val - FIX(7), &collider, 0);
        if (collider.effects & (EFFECT_SINK | EFFECT_SOLID)) {
            self->velocityY = 0;
        }
    }

    CheckCollision(self->posX.val, self->posY.val + FIX(8), &collider, 0);
    if (arg0) {
        if (!(collider.effects & (EFFECT_SINK | EFFECT_SOLID))) {
            MoveEntity(self);
            FallEntity(self);
            return;
        }

        self->velocityX = 0;
        self->velocityY = 0;
        if (collider.effects & EFFECT_SINK) {
            self->posY.val += FIX(0.125);
        } else {
            self->posY.val += collider.unk18;
        }
        self->posY.i.hi++;
        self->posY.i.lo = 0;
    } else if (!(collider.effects & (EFFECT_SINK | EFFECT_SOLID))) {
        MoveEntity(self);
        PrizeDropFall();
    }
}

extern s16 g_PrizeDropCollisionOffsets[];
extern char* g_goldCollectTexts[];
extern u8* g_SubweaponAnimPrizeDrop[];
extern s8 c_HeartPrizes[];
extern u32 c_GoldPrizes[];

static void CollectHeart(u16 heartIdx) {
    PlaySfx(SFX_HEART_PICKUP);
    g_Status.hearts += c_HeartPrizes[heartIdx];
    if (g_Status.hearts > g_Status.heartsMax) {
        g_Status.hearts = g_Status.heartsMax;
    }
    DestroyEntity(g_CurrentEntity);
}

static void CollectGold(u16 goldSize) {
    PlaySfx(SFX_GOLD_PICKUP);
    goldSize -= 2;
    g_Status.gold += c_GoldPrizes[goldSize];
    if (g_Status.gold > 999999) {
        g_Status.gold = 999999;
    }
    if (g_unkGraphicsStruct.BottomCornerTextTimer != 0) {
        FreePrimitives(g_unkGraphicsStruct.BottomCornerTextPrims);
        g_unkGraphicsStruct.BottomCornerTextTimer = 0;
    }
    BottomCornerText(g_goldCollectTexts[goldSize], true);
    DestroyEntity(g_CurrentEntity);
}

static void CollectSubweapon(u16 subWeaponIdx) {
    Entity* entity;
    Entity* player;
    SpriteObject* sprite;
    u16 subWeapon;

    entity = g_CurrentEntity;
    PlaySfx(SFX_ITEM_PICKUP);
    player = &PLAYER;
    subWeapon = g_Status.subWeapon;
    g_Status.subWeapon = aluric_subweapons_idx[subWeaponIdx - 14];
    if (subWeapon == g_Status.subWeapon) {
        subWeapon = 1;
        entity->unk6D[0] = 0x10;
    } else {
        subWeapon = aluric_subweapons_id[subWeapon];
        entity->unk6D[0] = 0x60;
    }

    if (subWeapon) {
        entity->params = subWeapon;
        entity->posY.i.hi = player->posY.i.hi + 12;
        SetStep(7);
        sprite = entity->unk0;
        sprite->flags |= 8;
        entity->ext.equipItemDrop.sparkleTimer = 5;
        entity->velocityY = FIX(-2.5);
        if (player->facingLeft ^ 1) {
            entity->velocityX = FIX(-2.5);
        } else {
            entity->velocityX = FIX(2.5);
        }
    } else {
        DestroyEntity(entity);
    }
}

static void CollectHeartVessel(void) {
    if (g_PlayableCharacter != 0) {
        PlaySfx(SFX_HEART_PICKUP);
        g_Status.hearts += 30;
        if (g_Status.hearts > g_Status.heartsMax) {
            g_Status.hearts = g_Status.heartsMax;
        }
    } else {
        PlaySfx(SFX_HEART_PICKUP);
        func_800FE044(5, 0x4000);
    }
    DestroyEntity(g_CurrentEntity);
}

static void CollectLifeVessel(void) {
    PlaySfx(SFX_HEART_PICKUP);
    func_800FE044(5, 0x8000);
    DestroyEntity(g_CurrentEntity);
}

static void CollectDummy(void) { DestroyEntity(g_CurrentEntity); }

void EntityPrizeDrop(Entity* self) {
    Collider col;
    Primitive* prim;
    SpriteObject* sprite;
    s32 primIndex;
    s16 index;
    u16 itemId;

    itemId = self->params & 0x7FFF;
    if (self->step != 0) {
        AnimateEntityWithSpriteData(self, g_SubweaponAnimPrizeDrop[itemId],
                                    g_SaturnSharedBreakableFrames);
    }
    if (self->step > 1 && self->step < 5) {
        if (self->hitFlags != 0) {
            self->step = 5;
        }
    }
    self->palette = 0;
    if (self->unk6D[0] > 0x17) {
        if (!(g_GameTimer & 2)) {
            if (self->params != 1) {
                self->palette = PAL_FLAG(PAL_FILL_WHITE);
            }
        }
    }
    switch (self->step) {
    case 0:
        TekiInit(self, 1);
        self->unk0 = CreateSpriteObject(
            g_SaturnSharedSpriteBank0Resource.allocationIndex,
            g_SaturnSharedSpriteBank0Resource.flags,
            g_SaturnSharedSpriteBank0Resource.images, 3);
        self->step++;
        self->unk0->zPriority = 0x84;
        self->blendMode = BLEND_NO;
        if (itemId > 0x17) {
            self->params = 0;
            itemId = 0;
        }
        if (itemId >= 0xE && itemId < 0x17 &&
            (itemId == aluric_subweapons_id[g_Status.subWeapon])) {
            itemId = 1;
            self->params = 1;
        }
        if ((itemId == 0) || (itemId == 2)) {
            self->hitboxWidth = 5;
        }
        break;

    case 1:
        CheckCollision(self->posX.val, self->posY.val, &col, 0);
        if (col.effects & (EFFECT_SINK | EFFECT_SIDE | EFFECT_SOLID)) {
            DestroyEntity(self);
        } else {
            self->step++;
            index = self->ext.equipItemDrop.castleFlag;
            if (index != 0) {
                index--;
                g_CastleFlags[(index >> 3) + ENEMY_LIST_RAREDROP_1B0] |=
                    1 << (index & 7);
            }
        }
        if (itemId == 0) {
            self->ext.equipItemDrop.fallSpeed = FIX(-1);
            self->ext.equipItemDrop.gravity = FIX(0.03125);
        }
        break;

    case 2:
        if (self->velocityY < 0) {
            CheckCollision(self->posX.val, self->posY.val - FIX(7), &col, 0);
            if (col.effects & (EFFECT_SINK | EFFECT_SOLID)) {
                self->velocityY = 0;
            }
        }
        MoveEntity(self);
        CheckCollision(self->posX.val, self->posY.val + FIX(7), &col, 0);
        if (itemId != 0) {
            if ((col.effects & (EFFECT_SINK | EFFECT_SOLID)) &&
                (self->velocityY > 0)) {
                self->velocityX = 0;
                self->velocityY = 0;
                self->posY.i.hi += col.unk18 >> 0x10;
                self->ext.equipItemDrop.aliveTimer = 0xF0;
                self->step++;
            } else {
                FallEntity(self);
            }
            SyncSpriteObjectPos(self);
            CheckFieldCollision(self, g_PrizeDropCollisionOffsets, 2);
        } else if (col.effects & (EFFECT_SINK | EFFECT_SOLID)) {
            self->posY.i.hi += col.unk18 >> 0x10;
            self->ext.equipItemDrop.aliveTimer = 0x60;
            self->step++;
        } else {
            PrizeDropFall();
        }
        break;

    case 3:
        PrizeDropFall2(itemId);
        if (!(self->params & 0x8000)) {
            if (!--self->ext.equipItemDrop.aliveTimer) {
                if (itemId != 0) {
                    self->ext.equipItemDrop.aliveTimer = 0x50;
                } else {
                    self->ext.equipItemDrop.aliveTimer = 0x40;
                }
                self->step++;
            }
        }
        break;

    case 4:
        PrizeDropFall2(itemId);
        if (!--self->ext.equipItemDrop.aliveTimer) {
            DestroyEntity(self);
        } else {
            if (self->ext.equipItemDrop.aliveTimer & 2) {
                self->animCurFrame = 0;
                self->unk0->flags |= 8;
            }
        }
        break;

    case 5:
        if (itemId < 2) {
            CollectHeart(itemId);
        } else if (itemId < 0xC) {
            CollectGold(itemId);
        } else if (itemId == 0xC) {
            CollectHeartVessel();
        } else if (itemId < 0xE) {
            CollectDummy();
        } else if (itemId < 0x17) {
            CollectSubweapon(itemId);
        } else if (itemId == 0x17) {
            CollectLifeVessel();
        } else {
            DestroyEntity(self);
        }
        break;
    case 6:
    case 7:
        switch (self->step_s) {
        case 0:
            self->animCurFrame = 0;
            self->unk0->flags |= 8;
            if (itemId >= 0xE && itemId < 0x17) {
                if (itemId == aluric_subweapons_id[g_Status.subWeapon]) {
                    self->params = 1;
                }
            }
            primIndex = AllocPrimitives(0x8001, 1);
            if (primIndex != -1) {
                u16 temp_2;
                SprGourTbl* gourTbl;
                self->primIndex = primIndex;
                self->flags |= FLAG_HAS_PRIMS;
                prim = &g_PrimBuf[primIndex];
                gourTbl = GetGourTbl(prim->unk1C);
                prim->unk6 = LookupTblNoToVram(
                    g_SaturnSharedSpriteBank0Resource.flags + 3);
                SetUnk(prim, DAT_0605AEC0[g_SaturnSharedSpriteBank0Resource
                                              .allocationIndex +
                                          0x2D]);
                temp_2 = self->unk0->zPriority;
                prim->priority = temp_2 + 1;
                prim->drawMode = DRAW_HIDE;
                gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
                    gourTbl->entry[3] = RGB16_COLOR(16, 16, 16);
            }
            self->step_s++;
            break;

        case 1:
            MoveEntity(self);
            CheckCollision(self->posX.val, self->posY.val + FIX(7), &col, 0);
            if ((col.effects & (EFFECT_SINK | EFFECT_SOLID)) &&
                (self->velocityY > 0)) {
                self->velocityX = 0;
                self->velocityY = 0;
                self->posY.i.hi += col.unk18 >> 0x10;
                self->step_s++;
            } else {
                FallEntity(self);
            }
            SyncSpriteObjectPos(self);
            CheckFieldCollision(self, g_PrizeDropCollisionOffsets, 2);
            self->animCurFrame = 0;
            self->unk0->flags |= 8;
            if (self->ext.equipItemDrop.sparkleTimer != 0) {
                self->ext.equipItemDrop.sparkleTimer--;
            } else {
                prim = &g_PrimBuf[self->primIndex];
                prim->x0 = self->posX.i.hi - 1;
                prim->x2 = self->posX.i.hi + 1;
                prim->y0 = self->posY.i.hi - 1;
                prim->y2 = self->posY.i.hi + 1;
                prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS |
                                 DRAW_UNK02 | DRAW_TRANSP;
            }
            break;
        case 2:
            PrizeDropFall2(itemId);
            prim = &g_PrimBuf[self->primIndex];
            self->ext.equipItemDrop.sparkleTimer++;
            if (self->ext.equipItemDrop.sparkleTimer <= 0x10) {
                index = self->ext.equipItemDrop.sparkleTimer;
                self->animCurFrame = 0;
                self->unk0->flags |= 8;
            } else {
                SprGourTbl* gourTbl;
                index = 0x20 - self->ext.equipItemDrop.sparkleTimer;
                gourTbl = GetGourTbl(prim->unk1C);
                gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
                    gourTbl->entry[3] = RGB16_COLOR(index, index, index);
            }
            prim->x0 = self->posX.i.hi - index;
            prim->x2 = self->posX.i.hi + index;
            prim->y0 = self->posY.i.hi - index;
            prim->y2 = self->posY.i.hi + index;
            if (self->ext.equipItemDrop.sparkleTimer == 0x20) {
                FreePrimitives(self->primIndex);
                self->flags &= ~FLAG_HAS_PRIMS;
                self->ext.equipItemDrop.aliveTimer = 0xD0;
                self->step = 3;
                self->step_s = 0;
            }
            break;
        }
        break;
    }
    sprite = self->unk0;
    if (sprite != NULL) {
        sprite->posX = self->posX.val;
        sprite->posY = self->posY.val;
    }
}

extern s16 g_PrizeDropCollisionOffsets[];
extern u16 g_ItemIconSlots[];

static void BlinkItem(Entity* self, u16 timer) {
    Primitive* prim;
    SprGourTbl* gourTbl;

    prim = &g_PrimBuf[self->primIndex];
    gourTbl = GetGourTbl(prim->unk1C);
    prim->x0 = self->posX.i.hi - 7;
    prim->y0 = self->posY.i.hi - 7;

    if (timer & 2) {
        gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
            gourTbl->entry[3] = RGB16_COLOR(31, 31, 31);
    } else {
        gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
            gourTbl->entry[3] = RGB16_COLOR(16, 16, 16);
    }
}

void EntityEquipItemDrop(Entity* self) {
    Collider collider;
    Primitive* prim;
    s16 i;
    u16 itemId;
    u16 index;
    s32 primIndex;
    char* name;

    itemId = self->params & 0x7FFF;
    if (self->step > 1 && self->step < 5) {
        if (self->hitFlags != 0) {
            self->step = 5;
        }
    }
    switch (self->step) {
    case 0:
        if (g_PlayableCharacter != 0) {
            self->params = 0;
            self->pfnUpdate = EntityPrizeDrop;
            self->entityId = 3;
            SetStep(0);
            EntityPrizeDrop(self);
            return;
        }
        TekiInit(self, 1);
        self->step++;
        self->ext.equipItemDrop.timer = 0;
        break;

    case 1:
        CheckCollision(self->posX.val, self->posY.val, &collider, 0);
        if (collider.effects & (EFFECT_SINK | EFFECT_SIDE | EFFECT_SOLID)) {
            DestroyEntity(self);
            break;
        }
        for (i = 0; i < 0x20; i++) {
            if (g_ItemIconSlots[i] == 0) {
                break;
            }
        }
        if (i >= 0x20) {
            DestroyEntity(self);
            return;
        }
        index = self->ext.equipItemDrop.castleFlag;
        if (index != 0) {
            index--;
            g_CastleFlags[(index >> 3) + ENEMY_LIST_RAREDROP_1B0] |=
                (1 << (index & 7));
        }
        primIndex = AllocPrimitives(0x8000, 1);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        g_ItemIconSlots[i] = 0x1E0;
        self->ext.equipItemDrop.iconSlot = i;
        if (itemId < 0xB0) {
            LoadEquipIcon(
                i, g_EquipDefs[itemId].icon, g_EquipDefs[itemId].palette);
        } else {
            itemId -= 0xB0;
            LoadEquipIcon(i, g_AccessoryDefs[itemId].icon,
                          g_AccessoryDefs[itemId].palette);
        }
        prim = &g_PrimBuf[primIndex];
        prim->unk8 = (i * 0x10) + DAT_0605AEC0[0][0];
        prim->unkA = 0x210;
        prim->unk6 = LookupTblNoToVram(i + 0x10);
        prim->priority = 0x84;
        prim->drawMode = DRAW_COLORS | DRAW_UNK02;
        self->ext.equipItemDrop.timer = 0x80;
        self->step++;
        break;

    case 2:
        if (self->velocityY < 0) {
            CheckCollision(
                self->posX.val, self->posY.val - FIX(7), &collider, 0);
            if (collider.effects & (EFFECT_SINK | EFFECT_SOLID)) {
                self->velocityY = 0;
            }
        }
        MoveEntity(self);
        CheckCollision(self->posX.val, self->posY.val + FIX(7), &collider, 0);
        if ((collider.effects & (EFFECT_SINK | EFFECT_SOLID)) &&
            self->velocityY > 0) {
            self->velocityX = 0;
            self->velocityY = 0;
            self->posY.i.hi += collider.unk18 >> 0x10;
            self->ext.equipItemDrop.aliveTimer = 240;
            self->step++;
        } else {
            FallEntity(self);
        }
        SyncSpriteObjectPos(self);
        CheckFieldCollision(self, g_PrizeDropCollisionOffsets, 2);
        break;

    case 3:
        PrizeDropFall2(1);
        if (!(self->params & 0x8000)) {
            if (!--self->ext.equipItemDrop.aliveTimer) {
                self->ext.equipItemDrop.aliveTimer = 0x50;
                self->step++;
            }
        } else {
            i = self->ext.equipItemDrop.iconSlot;
            g_ItemIconSlots[i] = 0x10;
        }
        break;

    case 4:
        PrizeDropFall2(1);
        if (--self->ext.equipItemDrop.aliveTimer) {
            prim = &g_PrimBuf[self->primIndex];
            if (self->ext.equipItemDrop.aliveTimer & 2) {
                prim->drawMode = DRAW_HIDE;
            } else {
                prim->drawMode = DRAW_UNK02;
            }
        } else {
            DestroyEntity(self);
        }
        break;

    case 5:
        if (g_unkGraphicsStruct.BottomCornerTextTimer != 0) {
            FreePrimitives(g_unkGraphicsStruct.BottomCornerTextPrims);
            g_unkGraphicsStruct.BottomCornerTextTimer = 0;
        }
        PlaySfx(SFX_ITEM_PICKUP);
        if (itemId < 0xB0) {
            name = g_EquipDefs[itemId].name;
            AddToInventory(itemId, 0);
        } else {
            itemId -= 0xB0;
            name = g_AccessoryDefs[itemId].name;
            AddToInventory(itemId, 2);
        }
        BottomCornerText(name, true);
        DestroyEntity(self);
        break;
    }
    if (self->step > 1) {
        if (self->ext.equipItemDrop.timer) {
            self->ext.equipItemDrop.timer--;
        }
        BlinkItem(self, self->ext.equipItemDrop.timer);
    }
    SyncSpriteObjectPos(self);
}

const char g_WarpObtainedText[] = "を入手した";

extern char* g_RelicOrbTexts[];
extern s16 g_RelicOrbTextBg1EY[];
extern s16 g_RelicOrbTextBg1SY[];
extern s16 g_RelicOrbTextBg2SY[];
extern s16 g_RelicOrbTextBg2EY[];

static void SetUnkTrans(u16 arg0, u32 size, void* src) {
    QueueVramTransfer(0x25C00C00 + DAT_0605AEC0[arg0][0] * 8, src, size);
}

void EntityRelicOrb(Entity* self) {
    XyInt sp0;
    XyInt sp4;
    Primitive* prim;
    s32 primIndex;
    u16 orbUnk7C;
    s16 iconSlot;
    s32 i;
    u16 msgLen;
    u32 relicId;
    char* src;

    relicId = self->params & 0x7FFF;
    if (self->step != 0) {
        if ((self->step < 5) && (self->hitFlags != 0)) {
            self->step = 5;
        }
    }
    switch (self->step) {
    case 0:
        if (g_Status.relics[relicId] & 1) {
            DestroyEntity(self);
            return;
        }
        TekiInit(self, 1);
        self->step++;
        for (iconSlot = 0; iconSlot < 0x1F; iconSlot++) {
            if (g_ItemIconSlots[iconSlot] == 0) {
                break;
            }
        }
        if (iconSlot > 0x1E) {
            self->step = 0;
            return;
        }
        primIndex = AllocPrimitives(0x8002, 7);
        if (primIndex == -1) {
            self->step = 0;
            return;
        }
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        self->ext.relicOrb.iconSlot = iconSlot;
        g_ItemIconSlots[iconSlot] = 0x10;
        LoadEquipIcon(
            iconSlot, g_RelicDefs[relicId].icon, g_RelicDefs[relicId].palette);
        prim = &g_PrimBuf[primIndex];
        for (i = 0; prim != NULL; i++) {
            if (i != 0) {
                prim->drawMode = DRAW_HIDE;
            } else {
                prim->type = 0x1000;
                prim->unk4 = 0x488;
                prim->unk8 = DAT_0605AEC0[0][0];
                prim->unk8 += iconSlot * 0x10;
                prim->unkA = 0x210;
                prim->unk6 = LookupTblNoToVram(iconSlot + 0x10);
                prim->drawMode = DRAW_COLORS | DRAW_UNK02;
            }
            if (i > 2) {
                prim->unk4 |= 0x100;
            }
            prim->priority = 0x7E;
            prim = prim->next;
        }
        self->posY.i.lo = 0x8000;
        self->velocityY = FIX(0.25);
        self->ext.relicOrb.floatTimer = 0x40;
        self->ext.relicOrb.yFloatSpeed = -0x200;
        break;

    case 1:
        self->velocityY += self->ext.relicOrb.yFloatSpeed;
        if (!--self->ext.relicOrb.floatTimer) {
            self->ext.relicOrb.floatTimer = 0x40;
            self->ext.relicOrb.yFloatSpeed = -self->ext.relicOrb.yFloatSpeed;
        }
        MoveEntity(self);
        iconSlot = self->ext.relicOrb.iconSlot;
        g_ItemIconSlots[iconSlot] = 0x10;
        break;

    case 5:
        func_800FE044(relicId, 0x2000);
        if (relicId > 0x15 && relicId < 0x14) {
            g_Status.relics[relicId] ^= 2;
        }
        self->flags |= FLAG_UNK_10000;
        prim = &g_PrimBuf[self->primIndex];
        for (i = 0; i < 3; i++) {
            if (i == 0) {
                prim->type = 0x1000;
                prim->unk4 = 0x488;
                prim->unk8 = DAT_0605AEC0[1][0] + 0x180;
                prim->unkA = 0x3010;
                prim->x0 = 0x14;
                prim->y0 = 0xA0;
                prim->unk6 = LookupTblNoToVram(
                    g_SaturnSharedSpriteBank12Resource.flags + 1);
                prim->unk4 &= ~0x38;
                prim->unk6 = prim->unk6 & 0x8FFF | 0x4000;
                prim->priority = 0x1FE;
                prim->drawMode = DRAW_HIDE;
            } else {
                prim->type = 0x1004;
                prim->unk4 = 0x4C0;
                prim->x0 = prim->x1 = prim->x2 = prim->x3 = 0xA0;
                prim->y0 = prim->y1 = prim->y2 = prim->y3 = 0xA7;
                prim->unk6 = LookupTblNoToVram(
                    g_SaturnSharedSpriteBank13Resource.flags + 1);
                prim->unk6 = prim->unk6 & 0x8FFF | 0x4000;
                prim->unk4 &= ~0x38;
                if (i == 1) {
                    prim->unk6 += 0xF;
                } else {
                    prim->unk6 += 1;
                }
                prim->priority = 0x1FD;
                prim->drawMode = DRAW_TPAGE | DRAW_TRANSP;
            }
            prim = prim->next;
        }
        self->step++;
        break;

    case 6:
        src = g_RelicDefs[relicId].name;
        memset(&g_WorkBuffer.stage.vram[0x1000], 0, 0xC00);
        sp0 = (XyInt){0x180, 0x10};
        sp4 = (XyInt){0, 0};
        func_0601960C(src, &g_WorkBuffer.stage.vram[0x1000], &sp0, &sp4, 1);
        src = g_RelicOrbTexts[0];
        func_0601960C(src, &g_WorkBuffer.stage.vram[0x1000], &sp0, &sp4, 1);
        msgLen = sp4.x / 12;
        SetUnkTrans(1, 0xC00, &g_WorkBuffer.stage.vram[0x1000]);
        self->ext.relicOrb.unk7E = msgLen;
        self->ext.relicOrb.unk7C = 0;
        self->step++;
        break;

    case 7:
        prim = &g_PrimBuf[self->primIndex];
        prim = prim->next;
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                prim->x3 -= 3;
                prim->x2 += 3;
                prim->y0 -= 4;
                prim->y1 = prim->y0;
                prim->y2 += 2;
                prim->y3 = prim->y2;
            } else {
                prim->x0 -= 3;
                prim->x1 += 3;
                prim->y0 -= 2;
                prim->y1 = prim->y0;
                prim->y2 += 4;
                prim->y3 = prim->y2;
            }
            prim = prim->next;
        }
        self->ext.relicOrb.unk7C++;
        if (self->ext.relicOrb.unk7C == 8) {
            self->ext.relicOrb.unk7C = 0;
            prim = &g_PrimBuf[self->primIndex];
            prim = prim->next;
            for (i = 0; i < 2; i++) {
                prim->type = 0x1002;
                prim->unk4 = 0x1488;
                prim->unk6 = LookupTblNoToVram(
                                 g_SaturnSharedSpriteBank13Resource.flags + 1) &
                                 0x8FFF |
                             0x4000;
                prim->type &= ~0x30;
                prim->type |= 0x20;
                prim->unk4 &= ~0x38;
                SetUnk(prim, DAT_0605AEC0[g_SaturnSharedSpriteBank13Resource
                                              .allocationIndex +
                                          3]);
                prim = prim->next;
            }
            self->step++;
        }
        break;

    case 8:
        orbUnk7C = self->ext.relicOrb.unk7C;
        prim = &g_PrimBuf[self->primIndex];
        prim = prim->next;
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                prim->x1 = 0xA0 - (orbUnk7C + 1) * 0xF;
                prim->x0 = 0xA0 + (orbUnk7C + 1) * 0xF;
                prim->x3 = 0x82 + (orbUnk7C * 0x96) / 7;
                prim->x2 = 0xBE - (orbUnk7C * 0x96) / 7;
                prim->y0 = prim->y1 = g_RelicOrbTextBg1SY[orbUnk7C] + 0xA7;
                prim->y3 = prim->y2 = g_RelicOrbTextBg1EY[orbUnk7C] + 0xA7;
            } else {
                prim->x0 = 0x82 + (orbUnk7C * 0x96) / 7;
                prim->x1 = 0xBE - (orbUnk7C * 0x96) / 7;
                prim->x2 = 0xA0 - (orbUnk7C + 1) * 0xF;
                prim->x3 = 0xA0 + (orbUnk7C + 1) * 0xF;
                prim->y0 = prim->y1 = g_RelicOrbTextBg2SY[orbUnk7C] + 0xA7;
                prim->y3 = prim->y2 = g_RelicOrbTextBg2EY[orbUnk7C] + 0xA7;
            }
            prim = prim->next;
        }
        self->ext.relicOrb.unk7C++;
        if (self->ext.relicOrb.unk7C == 8) {
            self->step++;
            self->ext.relicOrb.unk7C = 0;
        }
        break;

    case 9:
        prim = &g_PrimBuf[self->primIndex];
        prim->x0 = 0xA0 - self->ext.relicOrb.unk7E * 6;
        prim->drawMode = DRAW_DEFAULT;
        self->ext.relicOrb.unk7C++;
        if (self->ext.relicOrb.unk7C > 0x60) {
            DestroyEntity(self);
            return;
        }
        break;
    }
    func_060DE574(self);
    SyncSpriteObjectPos(self);
}

extern s16 g_RelicOrbSparkleX[];
extern s16 g_RelicOrbSparkleY[];

void func_060DE574(Entity* self) {
    Primitive* prim;
    SprGourTbl* gourTbl;
    u16 var_s8;
    s32 iconSlot;
    s32 i;

    if (self->step < 2) {
        BlinkItem(self, g_Timer);

        prim = &g_PrimBuf[self->primIndex];
        for (i = 0; i < 3; i++) {
            prim = prim->next;
        }
        if (self->ext.relicOrb.sparkleCycle == 0) {
            for (i = 0; i < 4; i++) {
                if (prim->drawMode == DRAW_HIDE) {
                    gourTbl = GetGourTbl(prim->unk1C);
                    SetUnk(prim, DAT_0605AEC0[g_SaturnSharedSpriteBank7Resource
                                                  .allocationIndex]);
                    prim->unk6 = LookupTblNoToVram(
                        g_SaturnSharedSpriteBank7Resource.flags + 0xE);
                    var_s8 = self->ext.relicOrb.sparkleAnim & 7;
                    iconSlot = self->posX.i.hi + g_RelicOrbSparkleX[var_s8];
                    prim->x0 = prim->x3 = iconSlot - 7;
                    prim->x1 = prim->x2 = iconSlot + 7;
                    iconSlot = self->posY.i.hi + g_RelicOrbSparkleY[var_s8];
                    prim->y0 = prim->y1 = iconSlot - 6;
                    prim->y2 = prim->y3 = iconSlot + 6;
                    gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
                        gourTbl->entry[3] = RGB16_COLOR(16, 16, 16);
                    self->ext.relicOrb.unkA4[i] = 0;
                    self->ext.relicOrb.unkA8[i] = 0x80;
                    prim->priority = 0x7F;
                    prim->drawMode = DRAW_TPAGE2 | DRAW_TPAGE | DRAW_COLORS |
                                     DRAW_UNK02 | DRAW_TRANSP;
                    break;
                }
                prim = prim->next;
            }
            self->ext.relicOrb.sparkleCycle = 4;
            self->ext.relicOrb.sparkleAnim++;
        } else {
            self->ext.relicOrb.sparkleCycle--;
        }
    }
    prim = &g_PrimBuf[self->primIndex];
    for (i = 0; i < 3; i++) {
        prim = prim->next;
    }
    for (i = 0; prim != NULL; i++) {
        if (prim->drawMode != DRAW_HIDE) {
            gourTbl = GetGourTbl(prim->unk1C);
            if (self->ext.relicOrb.unkA4[i] & 3) {
                prim->y0 = prim->y1;
                prim->y1 -= 1;
                prim->y3 = prim->y2;
                prim->y2 -= 1;
            } else {
                prim->y2 -= 2;
                prim->y3 = prim->y2;
                prim->x0 = prim->x3;
                prim->x1 = prim->x2;
                prim->x3 += 1;
                prim->x2 -= 1;
            }
            self->ext.relicOrb.unkA8[i] -= 6;
            var_s8 = self->ext.relicOrb.unkA8[i] / 8;
            gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
                gourTbl->entry[3] = RGB16_COLOR(var_s8, var_s8, var_s8);
            self->ext.relicOrb.unkA4[i]++;
            if (self->ext.relicOrb.unkA4[i] > 0x10) {
                prim->drawMode = DRAW_HIDE;
            }
        }
        prim = prim->next;
    }
}

void EntityPersistentItemDrop(Entity* self) {
    PfnEntityUpdate update;
    u16 index;

    if (!self->step) {
        index = self->ext.persistentDrop.unkB4 = self->params;
        if ((g_CastleFlags[(index >> 3) + CASTLE_COLLECTIBLES_100] >>
             (index & 7)) &
            1) {
            DestroyEntity(self);
            return;
        }
        index = ((u16*)g_WarpHLayout49)[index];
        if (index < 0x80) {
            self->unkB4 = EntityPrizeDrop;
        } else {
            self->unkB4 = EntityEquipItemDrop;
            index -= 0x80;
        }
        self->params = index + 0x8000;
    } else {
        index = self->ext.persistentDrop.unkB4;
        if (self->step < 5 && self->hitFlags != 0) {
            g_CastleFlags[(index >> 3) + CASTLE_COLLECTIBLES_100] |=
                1 << (index & 7);
            self->step = 5;
        }
    }
    update = (PfnEntityUpdate)self->unkB4;
    update(self);
}

INCLUDE_ASM("asm/saturn/warp/f_nonmat", f60DE9A4, EntityWarpMessageBox);

void EntityRedDoor(Entity* self) {
    s16 endX;
    s16 x;
    s16 angle;
    s32 i;
    Primitive* prim;
    Entity* player;
    u16 shade;

    player = &PLAYER;

    switch (self->step) {
    case 0:
        TekiInit(self, 3);
        self->unk0 = CreateSpriteObject(
            g_SaturnSharedSpriteBank3Resource.allocationIndex,
            g_SaturnSharedSpriteBank3Resource.flags,
            g_SaturnSharedSpriteBank3Resource.images, 3);
        self->animCurFrame = 1;
        self->step++;
        if (func_060DF580(self) == 0) {
            return;
        }
        break;

    case 1:
        if (player->facingLeft != ((GetSideToPlayer2() & 1) ^ 1)) {
            break;
        }
        if ((player->step != 0x19 || g_PlayableCharacter == 0) &&
            (player->step != 0x13 || g_PlayableCharacter != 0) &&
            player->step != 1) {
            break;
        }

        if (EntityIsNearPlayer(self) != 0) {
            if (!(self->params & 0x100)) {
                PlaySfxVolPan(SFX_DOOR_OPEN, 0x60, -6);
            } else {
                PlaySfxVolPan(SFX_DOOR_OPEN, 0x60, 6);
            }
            prim = self->ext.redDoor.unk84;
            for (i = 0; prim != NULL; i++) {
                if (i == 0) {
                    prim->drawMode &= ~DRAW_HIDE;
                }
                if ((i == 1) && !(self->params & 0x100)) {
                    prim->drawMode &= ~DRAW_HIDE;
                }
                if ((i == 2) && (self->params & 0x100)) {
                    prim->drawMode &= ~DRAW_HIDE;
                }
                prim = prim->next;
            }
            self->animCurFrame = 0;
            self->unk0->flags |= 8;
            prim = self->ext.redDoor.unk88;
            prim->drawMode |= DRAW_HIDE;
            g_Player.padSim = PAD_NONE;
            g_Player.demo_timer = 2;
            self->step++;
        }
        break;

    case 2:
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x18;
        if (!(self->params & 0x100)) {
            self->ext.redDoor.angle += 0x20;
            if (self->ext.redDoor.angle >= 0x1000) {
                self->ext.redDoor.angle = 0x1000;
            }
            if (self->ext.redDoor.angle == 0x1000) {
                self->step++;
            }
        } else {
            self->ext.redDoor.angle -= 0x20;
            if (self->ext.redDoor.angle <= 0x800) {
                self->ext.redDoor.angle = 0x800;
            }
            if (self->ext.redDoor.angle == 0x800) {
                self->step++;
            }
        }
        break;

    case 3:
        if (g_Player.demo_timer > 3) {
            return;
        }
        g_Player.padSim = !(self->params & 0x100) ? PAD_LEFT : PAD_RIGHT;
        g_Player.demo_timer = 3;
        break;

    case 4:
        g_Player.padSim = !(self->params & 0x100) ? PAD_RIGHT : PAD_LEFT;
        g_Player.demo_timer = 4;
        if (EntityIsNearPlayer(self) == 0) {
            self->step++;
        }
        break;

    case 5:
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 4;
        if (!(self->params & 0x100)) {
            self->ext.redDoor.angle -= 0x20;
            if (self->ext.redDoor.angle <= 0xC00) {
                self->ext.redDoor.angle = 0xC00;
            }
        } else {
            self->ext.redDoor.angle += 0x20;
            if (self->ext.redDoor.angle >= 0xC00) {
                self->ext.redDoor.angle = 0xC00;
            }
        }
        if (self->ext.redDoor.angle == 0xC00) {
            prim = self->ext.redDoor.unk84;
            while (prim != NULL) {
                prim->drawMode |= DRAW_HIDE;
                prim = prim->next;
            }

            if (!(self->params & 0x100)) {
                PlaySfxVolPan(SFX_DOOR_CLOSE_A, 0x60, -6);
            } else {
                PlaySfxVolPan(SFX_DOOR_CLOSE_A, 0x60, 6);
            }
            self->animCurFrame = 1;
            self->unk0->flags &= ~8;
            prim = self->ext.redDoor.unk88;
            prim->drawMode &= ~DRAW_HIDE;
            self->step = 1;
        }
        break;
    }
    if (self->step != 1) {
        func_06064588(1, 1);
        func_8010E168(1, 0x20);
    }
    x = self->posX.i.hi - self->ext.redDoor.xOffset;
    if (self->params & 0x100) {
        x--;
    } else {
        x++;
    }
    angle = self->ext.redDoor.angle;
    prim = self->ext.redDoor.unk84;
    for (i = 0; prim != NULL; i++) {
        SprGourTbl* gourTbl = GetGourTbl(prim->unk1C);
        if (!(prim->drawMode & DRAW_HIDE)) {
            if (!(self->params & 0x100)) {
                if (i == 0) {
                    endX = prim->x0 = x + ((rcos(angle) * 0x28) >> 0xC);
                    prim->x2 = prim->x0 - (((rsin(angle) >> 4) * 8) >> 8);
                    if (angle > 0xF80) {
                        prim->x2 = prim->x0;
                    }
                    if (angle == 0x1000) {
                        gourTbl->entry[1] = gourTbl->entry[3] =
                            RGB16_COLOR(8, 8, 8);
                    } else {
                        shade = 0x7F - ((angle & 0x3FF) >> 4);
                        shade /= 8;
                        gourTbl->entry[1] = gourTbl->entry[3] =
                            RGB16_COLOR(shade, shade, shade);
                    }
                } else {
                    prim->x0 = x;
                    prim->x2 = endX;
                    if (angle == 0x1000) {
                        gourTbl->entry[0] = gourTbl->entry[2] =
                            RGB16_COLOR(8, 8, 8);
                    } else {
                        shade = (angle & 0x3FF) >> 4;
                        shade /= 8;
                        gourTbl->entry[0] = gourTbl->entry[2] =
                            RGB16_COLOR(shade, shade, shade);
                    }
                }
            } else {
                if (i == 0) {
                    endX = prim->x2 = x + ((rcos(angle) * 0x28) >> 0xC);
                    prim->x0 = prim->x2 + (((rsin(angle) >> 4) * 8) >> 8);
                    if (angle < 0x880) {
                        prim->x0 = prim->x2;
                    }
                    if (angle == 0x800) {
                        gourTbl->entry[0] = gourTbl->entry[2] =
                            RGB16_COLOR(16, 16, 16);
                    } else {
                        shade = 0x3F + ((angle & 0x3FF) >> 4);
                        shade /= 8;
                        gourTbl->entry[0] = gourTbl->entry[2] =
                            RGB16_COLOR(shade, shade, shade);
                    }
                } else {
                    prim->x0 = endX - 1;
                    prim->x2 = x;
                    if (angle == 0x800) {
                        gourTbl->entry[1] = gourTbl->entry[3] =
                            RGB16_COLOR(8, 8, 8);
                    } else {
                        shade = 0x3F - ((angle & 0x3FF) >> 4);
                        shade /= 8;
                        gourTbl->entry[1] = gourTbl->entry[3] =
                            RGB16_COLOR(shade, shade, shade);
                    }
                }
            }
        }
        prim = prim->next;
    }
    SetEntityCollisionTiles(self);
    if (self->unk0 != NULL) {
        self->unk0->posX = self->posX.val;
        self->unk0->posY = self->posY.val;
    }
}

s32 EntityIsNearPlayer(Entity* self) {
    Entity* player = &PLAYER;
    s16 diff;

    diff = player->posX.i.hi - self->posX.i.hi;
    diff = ABS(diff);
    if (diff > 0x16) {
        return 0;
    }
    diff = player->posY.i.hi - self->posY.i.hi;
    diff = ABS(diff);
    if (diff > 0x20) {
        return 0;
    }
    return 1;
}

s32 func_060DF580(Entity* self) {
    Primitive* prim;
    SpriteObject* sprite;
    s16 y;
    s32 i;

    sprite = self->unk0;
    func_0600AFA8(sprite, g_SaturnSharedSpriteBank3Frames[1]);
    sprite->zPriority = 0x70;
    sprite->clutBase = 0x8009;
    self->facingLeft = 0;
    self->posY.i.hi += 0x1F;
    self->ext.redDoor.xOffset = (self->params & 0x100) ? -5 : 5;
    self->posX.i.hi += self->ext.redDoor.xOffset;
    self->primIndex = AllocPrimitives(0x8001, 4);
    if (self->primIndex == -1) {
        DestroyEntity(self);
        return 0;
    }
    self->flags |= FLAG_HAS_PRIMS;
    prim = &g_PrimBuf[self->primIndex];
    self->ext.redDoor.unk88 = prim;
    prim->type = 0x1000;
    prim->unk4 = 0x488;
    SetUnk(
        prim, DAT_0605AEC0[g_SaturnSharedSpriteBank3Resource.allocationIndex]);
    prim->unk6 = LookupTblNoToVram(g_SaturnSharedSpriteBank3Resource.flags);
    prim->x0 = self->posX.i.hi - 4;
    prim->y0 = self->posY.i.hi - 0x1F;
    prim->priority = 0x71;
    prim->drawMode = DRAW_COLORS | DRAW_UNK02;
    prim = prim->next;
    self->ext.redDoor.unk84 = prim;
    y = self->posY.i.hi - 0x1F;
    for (i = 0; prim != NULL; i++) {
        SprGourTbl* gourTbl = GetGourTbl(prim->unk1C);
        u16 var_r1 = g_SaturnSharedSpriteBank3Resource.allocationIndex;

        if (i > 0) {
            var_r1 += 2;
        } else {
            var_r1 += 0;
        }
        SetUnk(prim, DAT_0605AEC0[var_r1]);
        prim->unk6 = LookupTblNoToVram(g_SaturnSharedSpriteBank3Resource.flags);
        prim->priority = 0x70;
        prim->drawMode = DRAW_COLORS | DRAW_UNK02;
        if (i == 2) {
            prim->type &= ~0x30;
            prim->type |= 0x10;
        }
        if (i == 2 && !(self->params & 0x100)) {
            prim->drawMode |= DRAW_HIDE;
        }
        if (i == 1 && (self->params & 0x100)) {
            prim->drawMode |= DRAW_HIDE;
        }
        prim->y0 = prim->y1 = y;
        prim->y2 = prim->y3 = y + 0x3E;
        gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
            gourTbl->entry[3] = RGB16_COLOR(16, 16, 16);
        prim = prim->next;
    }
    if (EntityIsNearPlayer(self) != 0) {
        if (!(self->params & 0x100)) {
            PlaySfxVolPan(SFX_DOOR_OPEN, 0x60, -6);
            self->ext.redDoor.angle = 0x1000;
        } else {
            PlaySfxVolPan(SFX_DOOR_OPEN, 0x60, 6);
            self->ext.redDoor.angle = 0x800;
        }
        self->animCurFrame = 0;
        sprite->flags |= 8;
        prim = self->ext.redDoor.unk88;
        prim->drawMode |= DRAW_HIDE;
        self->step = 4;
        PLAYER.velocityY = 0;
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x18;
    } else {
        self->ext.redDoor.angle = 0xC00;
        prim = self->ext.redDoor.unk84;
        i = 0;
        while (prim != NULL) {
            prim->drawMode |= DRAW_HIDE;
            i++;
            if (i == 3) {
                break;
            }
            prim = prim->next;
        }
    }
    return 1;
}

#include "set_entity_collision_tiles.h"

extern s16 g_eDamageDisplayClut[];

void EntityDamageDisplay(Entity* self) {
    Primitive* prim;
    SprGourTbl* gourTbl;
    s32 primIndex;
    DamageDisplayRect* rect;
    u16* nDigits;
    SaturnSpriteResource* res;
    u16 params;

    rect = self->ext.ndmg.unk88_2;
    nDigits = &self->ext.ndmg.nDigits;
    res = &g_SaturnSharedSpriteBank4Resource;
    if (self->ext.ndmg.unk88 != 0) {
        self->posX.val = PLAYER.posX.val;
        self->posY.val = PLAYER.posY.val - FIX(16);
    }
    switch (self->step) {
    case 0:
        if (self->step_s == 9) {
            DestroyEntity(self);
            return;
        }
        params = self->params;

        if (self->step_s == 0) {
            TekiInit(self, 3);
            self->step = 0;
            if (params == 0xC000) {
                self->ext.ndmg.nPrims++;
            } else {
                u16 clut = params & 0x3FFF;
                u16 iDigit = clut / 1000;

                if (iDigit != 0) {
                    self->ext.ndmg.nPrims++;
                    *nDigits += 1;
                }
                self->ext.ndmg.digits[0] = iDigit;

                clut -= iDigit * 1000;
                iDigit = clut / 100;
                if ((iDigit != 0) || (*nDigits != 0)) {
                    self->ext.ndmg.nPrims++;
                    *nDigits += 1;
                }
                self->ext.ndmg.digits[1] = iDigit;

                clut -= iDigit * 100;
                iDigit = clut / 10;
                if ((iDigit != 0) || (*nDigits != 0)) {
                    self->ext.ndmg.nPrims++;
                    *nDigits += 1;
                }
                self->ext.ndmg.digits[2] = iDigit;

                clut -= iDigit * 10;
                self->ext.ndmg.nPrims++;
                *nDigits += 1;
                self->ext.ndmg.digits[3] = clut;
                if (params & 0x4000) {
                    self->ext.ndmg.nPrims++;
                }
            }
        }
        primIndex = AllocPrimitives(2, self->ext.ndmg.nPrims);
        if (primIndex != -1) {
            u16 digit;
            s32 primInitStep;
            s16 xOffset;
            s32 iDigit;

            self->primIndex = primIndex;
            self->flags |= FLAG_HAS_PRIMS;
            primInitStep = 0;
            prim = &g_PrimBuf[primIndex];
            digit = 4 - *nDigits;
            xOffset = -2 * *nDigits;
            while (prim != NULL) {
                if (primInitStep == 0) {
                    primInitStep = 1;
                    if ((params & 0xC000) == 0xC000) {
                        SetUnk(prim, DAT_0605AEC0[15 + res->allocationIndex]);
                        rect->w = 0x10;
                        rect->h = 5;
                        rect->x = 3;
                        rect->y = -0x12;
                    } else if (params & 0x4000) {
                        SetUnk(prim, DAT_0605AEC0[14 + res->allocationIndex]);
                        rect->w = 0x14;
                        rect->h = 5;
                        rect->x = 3;
                        rect->y = -0x1A;
                    } else {
                        continue;
                    }
                } else {
                    rect->x = xOffset;
                    rect->y = -0x12;
                    if (params & 0x4000) {
                        rect->w = 4;
                        rect->h = 5;
                    } else {
                        rect->w = 0x18;
                        rect->h = 0;
                    }
                    iDigit = self->ext.ndmg.digits[digit];
                    if (iDigit == 0) {
                        iDigit = 10;
                    }
                    iDigit += 3;
                    SetUnk(prim, DAT_0605AEC0[iDigit + res->allocationIndex]);
                    xOffset += 5;
                    digit++;
                }
                prim->unk4 &= ~0x38;
                prim->unk6 = (prim->unk6 & 0x8FFF) | 0x4000;
                prim->priority = 0x1F8;
                prim->drawMode = DRAW_HIDE;

                gourTbl = GetGourTbl(prim->unk1C);
                gourTbl->entry[0] = gourTbl->entry[1] = gourTbl->entry[2] =
                    gourTbl->entry[3] = RGB16_COLOR(16, 16, 16);
                prim = prim->next;
                rect++;
            }
            self->step++;
            self->step_s = 0;
            self->ext.ndmg.timer = 0x40;
        }
        self->step_s++;
        break;

    case 1:
        if (!--self->ext.ndmg.timer) {
            DestroyEntity(self);
            return;
        } else {
            u16 time;
            u16 iDigit;
            u16 clut;
            s16 x, y;

            time = self->ext.ndmg.timer;
            time &= 1;
            iDigit = (self->params & 0xC000) / 0x2000;
            time |= iDigit;
            clut = g_eDamageDisplayClut[time] + res->flags;
            prim = &g_PrimBuf[self->primIndex];
            if (iDigit != 0 && iDigit != 4) {
                while (prim != NULL) {
                    if (self->ext.ndmg.timer >= 60) {
                        rect->w++;
                        rect->h++;
                    } else if (self->ext.ndmg.timer >= 56) {
                        rect->w--;
                        rect->h--;
                    }
                    x = self->posX.i.hi + rect->x;
                    y = self->posY.i.hi + rect->y;
                    prim->x0 = prim->x3 = x - rect->w;
                    prim->x1 = prim->x2 = x + rect->w;
                    prim->y0 = prim->y1 = y - rect->h;
                    prim->y2 = prim->y3 = y + rect->h - 1;
                    prim->unk6 = LookupTblNoToVram(clut);
                    if (self->ext.ndmg.timer < 6) {
                        gourTbl = GetGourTbl(prim->unk1C);
                        gourTbl->entry[0] -= RGB16_COLOR(1, 1, 1) & 0x7FFF;
                        gourTbl->entry[1] = gourTbl->entry[2] =
                            gourTbl->entry[3] = gourTbl->entry[0];
                        prim->drawMode = DRAW_TPAGE | DRAW_UNK02 | DRAW_TRANSP;
                    } else {
                        prim->drawMode = DRAW_UNK02;
                    }

                    prim = prim->next;
                    rect++;
                }
                if (self->ext.ndmg.unk88 == 0) {
                    self->posY.val -= FIX(0.5);
                }
            } else {
                while (prim != NULL) {
                    if (rect->w > 4) {
                        rect->w--;
                    }
                    if (rect->h < 10) {
                        rect->h++;
                    }
                    x = self->posX.i.hi + rect->x;
                    y = self->posY.i.hi + rect->y + 5 - rect->h;
                    prim->x0 = x - rect->w;
                    prim->x1 = x + rect->w - 1;
                    prim->x2 = x + 3;
                    prim->x3 = x - 4;

                    prim->y0 = prim->y1 = y;
                    prim->y2 = prim->y3 = y + rect->h - 1;
                    prim->unk6 = LookupTblNoToVram(clut);
                    if (self->ext.ndmg.timer < 6) {
                        gourTbl = GetGourTbl(prim->unk1C);
                        gourTbl->entry[0] -= RGB16_COLOR(1, 1, 1) & 0x7FFF;
                        gourTbl->entry[1] = gourTbl->entry[2] =
                            gourTbl->entry[3] = gourTbl->entry[0];
                        prim->drawMode = DRAW_TPAGE | DRAW_UNK02 | DRAW_TRANSP;
                    } else {
                        prim->drawMode = DRAW_UNK02;
                    }
                    prim = prim->next;
                    rect++;
                }
                self->posY.val -= FIX(0.5);
            }
        }
        break;
    }
}

extern s32 g_ExplosionYVelocities[];
extern u8* g_ExplosionAnimations[];
extern u16 g_WarpEInitExplosion[];

void EntityExplosion(Entity* self) {
    SpriteObject* sprite;
    SpriteObject* sprite2;
    s32 params;
    s32 params2;

    params = self->params;
    params2 = params & 0xF;
    if (self->step == 0) {
        TekiInit(self, 2);
        sprite = CreateSpriteObject(
            g_SaturnSharedSpriteBank1Resource.allocationIndex,
            g_SaturnSharedSpriteBank1Resource.flags,
            g_SaturnSharedSpriteBank1Resource.images,
            g_WarpEInitExplosion[params2]);
        self->unk0 = sprite;
        self->step++;
        self->pose = 0;
        self->poseTimer = 0;
        self->animSet = 2;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        if (params & 0xF0) {
            sprite->clutBase =
                g_SaturnSharedSpriteBank5Resource.flags | FLAG_UNK_8000;
            self->blendMode = BLEND_TRANSP;
        }
        if (params & 0xFF00) {
            sprite->zPriority = (params & 0xFF00) >> 8;
        }
        if (self->scaleX != 0) {
            sprite->flags |= FLAG_UNK_40;
            sprite->scaleX = self->scaleX >> 2;
        }
        if (self->scaleY != 0) {
            sprite->flags |= FLAG_UNK_40;
            sprite->scaleY = self->scaleY >> 2;
        }
        self->params &= 0xF;
        self->velocityY = g_ExplosionYVelocities[params2];
    } else {
        self->posY.val += self->velocityY;
        if (AnimateEntityWithSpriteData(self, g_ExplosionAnimations[params2],
                                        g_SaturnSharedSpriteBank1Frames) == 0) {
            DestroyEntity(self);
        }
    }
    sprite2 = self->unk0;
    if (sprite2 != NULL) {
        sprite2->posX = self->posX.val;
        sprite2->posY = self->posY.val;
    }
}

void EntityIntenseExplosion(Entity* self) {
    SpriteObject* sprite;

    if (self->step == 0) {
        TekiInit(self, 2);
        self->step++;
        sprite = CreateSpriteObject(
            g_SaturnSharedSpriteBank5Resource.allocationIndex,
            g_SaturnSharedSpriteBank1Resource.flags,
            g_SaturnSharedSpriteBank5Resource.images, 1);
        self->unk0 = sprite;
        func_0600B004(sprite, g_SaturnSharedSpriteBank5Frames[1]);
        self->animCurFrame = 1;
        self->blendMode = BLEND_ADD | BLEND_TRANSP;
        if (self->scaleX != 0) {
            sprite->flags |= FLAG_UNK_40;
            sprite->scaleX = self->scaleX >> 2;
        }
        if (self->scaleY != 0) {
            sprite->flags |= FLAG_UNK_40;
            sprite->scaleY = self->scaleY >> 2;
        }
        if (self->drawFlags & ENTITY_ROTATE) {
            sprite->flags |= FLAG_UNK_40;
            sprite->rotate = self->rotate;
        }
        if (self->params & 0xF0) {
            sprite->clutBase =
                g_SaturnSharedSpriteBank5Resource.flags | FLAG_UNK_8000;
            self->blendMode = BLEND_TRANSP;
        }
        if ((self->params & 0xFF00) != 0) {
            sprite->zPriority = (self->params & 0xFF00) >> 8;
        }
        sprite->zPriority += 8;
    } else {
        self->poseTimer++;
        self->posY.val -= FIX(0.25);
        if ((self->poseTimer % 2) == 0) {
            self->animCurFrame++;
            func_0600B004(self->unk0,
                          g_SaturnSharedSpriteBank5Frames[self->animCurFrame]);
        }
        if (self->poseTimer > 0x24) {
            DestroyEntity(self);
        }
    }
    SyncSpriteObjectPos(self);
}

void EntityUnkId13(Entity* self) {
    switch (self->step) {
    case 0:
        TekiInit(self, 2);
        self->step++;
        self->ext.ent13.parentId = self->ext.ent13.parent->entityId;
    case 1:
        if (self->ext.ent13.fiveFrameCounter++ > 4) {
            Entity* newEntity = AllocEntity(&g_Entities[224], &g_Entities[256]);
            if (newEntity != NULL) {
                CreateEntityFromEntity(E_EXPLOSION, self, newEntity);
                newEntity->entityId = E_EXPLOSION;
                newEntity->pfnUpdate = EntityExplosion;
                newEntity->params = self->params;
            }
            self->ext.ent13.fiveFrameCounter = 0;
        }

        self->posX.i.hi = self->ext.ent13.parent->posX.i.hi;
        self->posY.i.hi = self->ext.ent13.parent->posY.i.hi;
        if (self->ext.ent13.parent->entityId != self->ext.ent13.parentId) {
            DestroyEntity(self);
        }
        break;
    }
}

extern s32 explode_yVel[];
extern u8 explode_startFrame[];
extern u16 explode_lifetime[];

void EntityExplosionVariants(Entity* self) {
    SpriteObject* sprite;
    s32 params;

    params = self->params & 0xF;
    if (self->step == 0) {
        if (self->unk0 != NULL) {
            sprite = self->unk0;
        } else {
            sprite = CreateSpriteObject(
                g_SaturnSharedSpriteBank1Resource.allocationIndex,
                g_SaturnSharedSpriteBank1Resource.flags,
                g_SaturnSharedSpriteBank1Resource.images,
                g_WarpEInitExplosion[params]);
        }
        self->unk0 = sprite;
        sprite->clutBase =
            g_SaturnSharedSpriteBank5Resource.flags | FLAG_UNK_8000;
        self->animCurFrame = explode_startFrame[params];
        func_0600AFA8(
            sprite, g_SaturnSharedSpriteBank1Frames[self->animCurFrame]);
        if (self->scaleX != 0) {
            sprite->flags |= FLAG_UNK_40;
            sprite->scaleX = self->scaleX >> 2;
        }
        if (self->scaleY != 0) {
            sprite->flags |= FLAG_UNK_40;
            sprite->scaleY = self->scaleY >> 2;
        }
        self->velocityY = explode_yVel[self->ext.destructAnim.index];
        self->flags =
            FLAG_POS_CAMERA_LOCKED | FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_UNK_2000;
        self->blendMode = BLEND_TRANSP;
        self->step++;
    } else {
        self->posY.val -= self->velocityY;
        self->poseTimer++;
        if ((self->poseTimer % 2) == 0) {
            self->animCurFrame++;
            func_0600B004(self->unk0,
                          g_SaturnSharedSpriteBank1Frames[self->animCurFrame]);
        }
        if (self->poseTimer > explode_lifetime[params]) {
            DestroyEntity(self);
        }
    }
    SyncSpriteObjectPos(self);
}

extern s32 greyPuff_yVel[];
extern s16 greyPuff_scale[];

void EntityGreyPuff(Entity* self) {
    SpriteObject* sprite;
    s32 params;

    params = self->params & 0xF;
    if (self->step == 0) {
        if (self->unk0 != NULL) {
            sprite = self->unk0;
        } else {
            sprite = CreateSpriteObject(
                g_SaturnSharedSpriteBank5Resource.allocationIndex,
                g_SaturnSharedSpriteBank5Resource.flags,
                g_SaturnSharedSpriteBank5Resource.images, 1);
        }
        self->unk0 = sprite;
        sprite->clutBase =
            g_SaturnSharedSpriteBank5Resource.flags | FLAG_UNK_8000;
        self->animCurFrame = 1;
        func_0600AFA8(sprite, g_SaturnSharedSpriteBank5Frames[1]);
        sprite->flags |= FLAG_UNK_40;
        sprite->scaleX = sprite->scaleY = greyPuff_scale[params];
        self->flags =
            FLAG_POS_CAMERA_LOCKED | FLAG_KEEP_ALIVE_OFFCAMERA | FLAG_UNK_2000;
        self->blendMode = BLEND_TRANSP;
        self->drawFlags = ENTITY_SCALEX | ENTITY_SCALEY;
        self->velocityY = greyPuff_yVel[params];
        self->step++;
    } else {
        self->posY.val -= self->velocityY;
        self->poseTimer++;
        if ((self->poseTimer % 2) == 0) {
            self->animCurFrame++;
            func_0600B004(self->unk0,
                          g_SaturnSharedSpriteBank5Frames[self->animCurFrame]);
        }
        if (self->poseTimer > 0x24) {
            DestroyEntity(self);
        }
    }
    SyncSpriteObjectPos(self);
}

#define E_EXPLOSION_VARIANTS 20

#include "spawn_destruct_anim.h"

void EntityGreyPuffSpawner(
    Entity* self, u8 count, u8 params, s16 x, s16 y, u8 index, s16 xGap) {
    Entity* newEntity;
    SpriteObject* sprite;
    s16 newX, newY;
    s32 i;

    newX = x + self->posX.i.hi;
    newY = y + self->posY.i.hi;

    for (i = 0; i < count; i++) {
        newEntity = AllocEntity(&g_Entities[160], &g_Entities[192]);
        if (newEntity != NULL) {
            newEntity->entityId = 0x15;
            newEntity->pfnUpdate = EntityGreyPuff;
            newEntity->posX.i.hi = newX + i * xGap;
            newEntity->posY.i.hi = newY;
            newEntity->params = i;
            sprite = CreateSpriteObject(
                g_SaturnSharedSpriteBank5Resource.allocationIndex,
                g_SaturnSharedSpriteBank5Resource.flags,
                g_SaturnSharedSpriteBank5Resource.images, 1);
            newEntity->unk0 = sprite;
            if (self->unk0 != NULL) {
                sprite->zPriority = self->unk0->zPriority + 1;
            }
        }
    }
}

extern u8 g_ESoulStealOrbAnim[];
extern s16 g_ESoulStealOrbSprt[];
extern u16 g_ESoulStealOrbAngles[];

void EntitySoulStealOrb(Entity* self) {
    u16 angle;
    Primitive* prim;
    s32 primIndex;
    s16* spr;
    s32 direction;
    Entity* player;

    player = &PLAYER;
    switch (self->step) {
    case 0:
        primIndex = AllocPrimitives(1, 1);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        TekiInit(self, 1);
        self->step++;
        prim = &g_PrimBuf[primIndex];
        prim->drawMode = DRAW_HIDE;
        prim->unk6 = LookupTblNoToVram(g_SaturnSharedSpriteBank6Resource.flags);
        prim->priority = 0x80;
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        self->animSet = 0;
        angle = func_0607B0D0(self, player);
        direction = 0;
        if (self->posY.i.hi > 0x78) {
            direction = 1;
        }
        if (self->posX.i.hi < player->posX.i.hi) {
            direction ^= 1;
        }
        if (direction != 0) {
            angle -= g_ESoulStealOrbAngles[Random() & 7];
        } else {
            angle += g_ESoulStealOrbAngles[Random() & 7];
        }
        self->ext.soulStealOrb.angle = angle;
        self->ext.soulStealOrb.unk80 = 0x400;
        self->ext.soulStealOrb.unk7E = 0;
        self->hitboxState = 0;
        break;

    case 1:
        self->ext.soulStealOrb.unk82++;
        if (self->ext.soulStealOrb.unk82 == 0x10) {
            self->hitboxState = 1;
        }
        if (self->hitFlags != 0) {
            if (g_Player.healKind == 0) {
                g_Player.healKind = 1;
                g_Player.healAmount = 8;
            }
            DestroyEntity(self);
            return;
        }
        if (self->scaleX < 0x100) {
            self->scaleX = self->scaleY += 0x10;
        }
        if (self->ext.soulStealOrb.unk7E < 0x200) {
            self->ext.soulStealOrb.unk7E += 2;
        }
        if (self->ext.soulStealOrb.unk80 < 0x800) {
            self->ext.soulStealOrb.unk80 += 4;
        }
        angle = func_0607B0D0(self, player);
        self->ext.soulStealOrb.angle = angle = func_0607B134(
            self->ext.soulStealOrb.unk7E, self->ext.soulStealOrb.angle, angle);
        UnkEntityFunc0(self, angle, self->ext.soulStealOrb.unk80);
        MoveEntity(self);
        prim = &g_PrimBuf[self->primIndex];
        AnimateEntity(g_ESoulStealOrbAnim, self);
        angle = self->animCurFrame;
        angle--;
        SetUnk(prim,
               DAT_0605AEC0[g_SaturnSharedSpriteBank6Resource.allocationIndex +
                            angle]);
        angle <<= 2;
        spr = &g_ESoulStealOrbSprt[angle];
        prim->x0 = self->posX.i.hi + spr[0];
        prim->y0 = self->posY.i.hi + spr[1];
        prim->x2 = prim->x0 + spr[2];
        prim->y2 = prim->y0 + spr[3];
        prim->drawMode = DRAW_DEFAULT;
        break;
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} FakePrim;

void EntityEnemyBlood(Entity* self) {
    s32 i;
    s32* sp4;
    s32 facingLeft;
    FakePrim* fakePrim;
    Primitive* prim;
    s32 primIndex;
    s16 w, h;
    s16 x;

    switch (self->step) {
    case 0:
        primIndex = AllocPrimitives(3, 0x12);
        if (primIndex == -1) {
            DestroyEntity(self);
            return;
        }
        TekiInit(self, 1);
        self->step++;
        facingLeft = self->params;
        self->flags |= FLAG_HAS_PRIMS;
        self->primIndex = primIndex;
        self->animSet = 0;
        self->hitboxState = 1;
        self->ext.bloodDroplets.timer = 0x30;
        self->hitboxWidth = 0;
        self->hitboxHeight = 8;
        prim = &g_PrimBuf[primIndex];
        sp4 = self->ext.bloodDroplets.unk80;
        for (i = 12; i > 0; i--) {
            s32* gourTbl;
            if (i & 1) {
                fakePrim++;
            } else {
                prim->drawMode = DRAW_HIDE;
                fakePrim = (FakePrim*)prim;
                prim = prim->next;
            }
            gourTbl = (s32*)GetGourTbl(prim->unk1C);
            prim->x0 = prim->x3 = self->posX.i.hi - 5 + (Random() & 7);
            prim->x1 = prim->x2 = prim->x0 + 4;
            prim->y0 = prim->y1 = self->posY.i.hi - 5 + (Random() & 7);
            prim->y2 = prim->y3 = prim->y0 + 4;

            gourTbl[0] = 0;
            gourTbl[1] = 0;
            if (facingLeft != 0) {
                UnkEntityFunc0(self, 0xCC0 + (i * 0x40),
                               ((Random() & 0xF) * 0x10) + 0x180);
            } else {
                UnkEntityFunc0(self, 0xB40 - (i * 0x40),
                               ((Random() & 0xF) * 0x10) + 0x180);
            }
            fakePrim->unk0 = self->velocityX;
            fakePrim->unk4 = self->velocityY;
            fakePrim->unk8 = -(fakePrim->unk0 / 0x40);
            *sp4 = 0xC00 - (fakePrim->unk4 / 0x30);
            prim->unk8 = prim->unkA = (Random() & 7) + 7;
            prim->unk6 = RGB16_COLOR(16, 2, 0);
            prim->priority = 0xC0;
            sp4++;
            prim->drawMode = DRAW_UNK02;
            prim = prim->next;
        }
        if (facingLeft != 0) {
            self->velocityX = FIX(1.25);
            self->ext.bloodDroplets.speed = -0x200;
        } else {
            self->velocityX = FIX(-1.25);
            self->ext.bloodDroplets.speed = 0x200;
        }
        self->velocityY = 0;
        break;

    case 1:
        if (!--self->ext.bloodDroplets.timer) {
            DestroyEntity(self);
            return;
        }
        if (self->hitboxState != 0) {
            if (!(g_Player.status & PLAYER_STATUS_ABSORB_BLOOD)) {
                self->hitboxState = 0;
            } else {
                self->velocityX += self->ext.bloodDroplets.speed;
                x = self->posX.i.hi;
                MoveEntity(self);
                x -= self->posX.i.hi;
                if (x < 0) {
                    x = -x;
                }
                if (self->ext.bloodDroplets.timer > 0x10) {
                    self->ext.bloodDroplets.size += x;
                    self->hitboxWidth = self->ext.bloodDroplets.size / 2;
                    self->hitboxHeight = self->ext.bloodDroplets.size / 4 + 8;
                } else {
                    self->hitboxState = 0;
                }
                if (self->hitFlags != 0) {
                    if (g_Player.healKind == 0) {
                        g_Player.healKind = 1;
                        g_Player.healAmount = 8;
                        if (CheckEquipmentItemCount(0x3D, 4) != 0) {
                            g_Player.healAmount *= 2;
                        }
                    }
                    g_Player.unk3FC++;
                    self->hitboxState = 0;
                }
            }
        }
        prim = &g_PrimBuf[self->primIndex];
        sp4 = self->ext.bloodDroplets.unk80;
        for (i = 12; i > 0; i--) {
            SprGourTbl* gourTbl;
            if (i & 1) {
                fakePrim++;
            } else {
                prim->drawMode = DRAW_HIDE;
                fakePrim = (FakePrim*)prim;
                prim = prim->next;
            }
            gourTbl = GetGourTbl(prim->unk1C);
            w = prim->x1 - prim->x0;
            h = prim->y3 - prim->y0;
            gourTbl->entry[0] = prim->x0;
            gourTbl->entry[2] = prim->y0;
            fakePrim->unk0 += fakePrim->unk8;
            fakePrim->unk4 += *sp4;
            SET_LOW(gourTbl->entry[0], LOW(gourTbl->entry[0]) + fakePrim->unk0);
            SET_LOW(gourTbl->entry[2], LOW(gourTbl->entry[2]) + fakePrim->unk4);
            prim->x0 = gourTbl->entry[0];
            prim->y0 = gourTbl->entry[2];
            prim->unk8--;
            if ((prim->unk8 == 0) && (w != 0)) {
                w--;
                h--;
                if ((w & 1) == 0) {
                    prim->x0++;
                    prim->y0++;
                }
                prim->unk8 = prim->unkA;
            }
            prim->x3 = prim->x0;
            prim->y1 = prim->y0;
            prim->x1 = prim->x2 = prim->x0 + w;
            prim->y2 = prim->y3 = prim->y0 + h;
            prim = prim->next;
            sp4++;
        }
        break;
    }
}

#include "init_solid_prop.h"

void EntityStageNamePopup(Entity* self) { DestroyEntity(self); }

const u8 pad_060E11D4[] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
