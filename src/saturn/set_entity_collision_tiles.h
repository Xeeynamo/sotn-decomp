// SPDX-License-Identifier: AGPL-3.0-or-later
void SetEntityCollisionTiles(Entity* self) {
    Tilemap* map;
    s32 scrollX, scrollY;
    s32 tileIdx;
    s32 i;
    s32 x, y;

    map = &g_Tilemap;
    for (i = 0; i < 4; i++) {
        x = self->posX.i.hi;
        y = self->posY.i.hi - 0x18 + i * 0x10;
        scrollX = (x + map->scrollX.i.hi) * 4 / 5;
        scrollY = (y + map->scrollY.i.hi);
        tileIdx = (scrollX >> 4) + (scrollY >> 4) * map->hSize * 0x10;
        DAT_0608FFF8[tileIdx] = self->animCurFrame != 0 ? 3 : 0;
    }
}
