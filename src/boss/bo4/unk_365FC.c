// SPDX-License-Identifier: AGPL-3.0-or-later
#include "bo4.h"

extern EInit EInitUnk17;
extern s32 D_us_801805A0;
static u8 D_us_80180668[] = {
    0x01, 0x72, 0x01, 0x73, 0x01, 0x74, 0xFF, 0x00,
};
static u16 D_us_80180670[][2] = {
    {0x03A1, 0x03A2}, {0x03CA, 0x03BC}, {0x040E, 0x03FC}, {0x0438, 0x0410},
    {0x05AE, 0x05AF}, {0x05B0, 0x05B1}, {0x05B2, 0x05B3}, {0x05B4, 0x05B5},
};

#if TARGET == TARGET_PSP
extern s32 E_ID(ID_1B);
#endif

// 4-segment block doors
// n.b.! the equivalent RBO5 function, `EntityUnkId1B`
//       appears the same as the PSP version of this BO4
//       version.
void EntityUnkId1B(Entity* self) {
    Entity* next;
    s32 i;
    s32 tilemapIndex;
    s32 leftRightOffset;
    s32 rightBlockFlag;
    s32 leftBlockFlag;
    u32 blockIndex;
    s32 offsetX;
    s32 blockYPos;

    switch (self->step) {
    case 0:
        // are you coming from the left door or right door
        if (PLAYER.posX.i.hi < 0x80) {
            g_Player.padSim = PAD_RIGHT;
#if TARGET == TARGET_PSP
            leftBlockFlag = 0;
            rightBlockFlag = 0x100;
#endif
        } else {
            g_Player.padSim = PAD_LEFT;
#if TARGET == TARGET_PSP
            leftBlockFlag = 0x100;
            rightBlockFlag = 0;
#endif
        }

        g_Player.demo_timer = 0x18;
        InitializeEntity(EInitUnk17);
        self->animCurFrame = 0;
        self->ext.dopBGLight.unk84 = 0;

        if (!self->params) {
            self->params += leftBlockFlag;
            next = self + 1;
            for (i = 1; i < 4; i++, next++) {
                // no declaration
                CreateEntityFromCurrentEntity(E_ID(ID_1B), next);
#if TARGET == TARGET_PSP
                next->params = i + leftBlockFlag;
#else
                next->params = i;
#endif
            }

            for (i = 0; i < 4; i++, next++) {
                // no declaration
                CreateEntityFromCurrentEntity(E_ID(ID_1B), next);
#if TARGET == TARGET_PSP
                next->params = i + rightBlockFlag;
#else
                next->params = 0x100 + i;
#endif
            }
        }

        self->posY.i.hi = 0x68 - g_Tilemap.scrollY.i.hi;
        if (self->params & 0x100) {
            self->posX.i.hi = 0x1F0 - g_Tilemap.scrollX.i.hi;
        } else {
            self->posX.i.hi = 0x10 - g_Tilemap.scrollX.i.hi;
        }

        break;

    case 1:
        if ((!self->params) && (g_Player.demo_timer < 9)) {
            g_Player.padSim = PAD_NONE;
            g_Player.demo_timer = 4;
            self->ext.dopBGLight.unk84 = 1;
        }

        if (self->ext.dopBGLight.unk84) {
            self->step = 2;
        }
        break;

    case 2:
#if TARGET == TARGET_PSP
        if (!self->params) {
            g_Player.padSim = PAD_NONE;
            g_Player.demo_timer = 4;
        }
#else
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 4;
#endif
        // undeclared AnimateEntity
        if (!AnimateEntity(D_us_80180668, self)) {
            self->velocityY = FIX(4.0);
            self->step++;
        }
        break;

    case 3:
#if TARGET == TARGET_PSP
        if (!self->params) {
            g_Player.padSim = PAD_NONE;
            g_Player.demo_timer = 0x18;
        }
#else
        g_Player.padSim = PAD_NONE;
        g_Player.demo_timer = 0x18;
#endif
        MoveEntity();
        self->velocityY += FIX(0.125);

        blockIndex = self->params & 0xFF;
        blockYPos = ((3 - blockIndex) * 16) + 96 + g_Tilemap.scrollY.i.hi;

        if (blockYPos < self->posY.i.hi) {
            if (blockIndex != 4) {
                next = self + 1;
                next->ext.dopBGLight.unk84 = 1;
            }
            self->posY.i.hi = blockYPos;
            tilemapIndex = 0xDE;
            if (!(self->params & 0x100)) {
                g_api.PlaySfx(SFX_DOOR_CLOSE_B);
                tilemapIndex = 0xC0;
            }
            tilemapIndex += ((3 - blockIndex) << 5);
            g_Tilemap.fg[tilemapIndex] = D_us_80180670[7 - blockIndex][0];
            (&g_Tilemap.fg[tilemapIndex])[1] = D_us_80180670[7 - blockIndex][1];
            self->velocityY = 0;
            self->step++;
        }
        break;
    case 4:
        if (D_us_801805A0 & 4) {
            self->step++;
        }
        break;

    case 5:
        tilemapIndex = 0xC0;
        blockIndex = self->params & 0xFF;
        if (self->params & 0x100) {
            tilemapIndex = 0xDE;
        }
        tilemapIndex += ((3 - blockIndex) << 5);
        g_Tilemap.fg[tilemapIndex] = D_us_80180670[3 - blockIndex][0];
        (&g_Tilemap.fg[tilemapIndex])[1] = D_us_80180670[3 - blockIndex][1];
        self->step++;
        break;

    case 6:
        if (self->params & 0x100) {
            self->velocityX = FIX(0.5);
        } else {
            self->velocityX = FIX(-0.5);
        }

        MoveEntity();

        offsetX = g_Tilemap.scrollX.i.hi + self->posX.i.hi;
        if (offsetX < -32 || offsetX > 0x220) {
            self->step++;
        }
        break;
    case 7:
        break;
    }
}
