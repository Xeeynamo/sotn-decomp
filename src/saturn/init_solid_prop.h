// SPDX-License-Identifier: AGPL-3.0-or-later
void InitSolidProp(Entity* self) {
    s32 spriteFlags;
    s16 params;
    s32 flags;
    s32 frameType;
    s32 spriteSize;
    SpriteObject* sprite;
    SaturnSpriteFrameHeader** frame;
    s32 offset;
    s32 i;
    s32 count;

    if (self->step == 0) {
        params = self->params;
        flags = 3;
        spriteFlags = -0x100 & params;
        flags &= params;
        frameType = 2 & flags;
        spriteSize = 6;
        if (frameType != 0) {
            spriteSize = 18;
        }

        sprite = CreateSpriteObject(
            g_SaturnSharedSpriteBank8Resource.allocationIndex,
            g_SaturnSharedSpriteBank8Resource.flags,
            g_SaturnSharedSpriteBank8Resource.images, spriteSize);
        self->unk0 = sprite;
        TekiInit(self, 3);

        frame = g_SaturnSharedSpriteBank8Frames;
        self->step++;
        if (frameType != 0) {
            frame += 2;
        } else {
            frame += 1;
        }
        func_0600AFA8(sprite, *frame);

        if (spriteFlags != 0) {
            sprite->flags |= FLAG_UNK_20 | FLAG_UNK_10;
        }
        sprite->flags = (sprite->flags & ~7) | 3;
        sprite->posX = self->posX.val;
        offset = 0xB0;
        sprite->posY = self->posY.val;
        if (1 & flags) {
            offset = 0xBD;
        }
        if (flags & 2) {
            count = 6;
        } else {
            count = 2;
        }

        for (i = 0; i < count; i++) {
            DAT_0608FFF8[offset] = 3;
            DAT_0608FFF8[offset + 1] = 3;
            DAT_0608FFF8[offset + 2] = 3;
            offset -= 0x10;
        }
    }
}
