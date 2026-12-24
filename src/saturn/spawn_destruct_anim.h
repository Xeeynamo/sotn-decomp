// SPDX-License-Identifier: AGPL-3.0-or-later
void EntityExplosionVariantsSpawner(
    Entity* self, u8 count, u8 params, s16 x, s16 y, u8 variant, s16 xStep) {
    Entity* newEntity;
    SpriteObject* sprite;
    s16 newX, newY;
    s32 i;

    newX = x + self->posX.i.hi;
    newY = y + self->posY.i.hi;

    for (i = 0; i < count; i++) {
        newEntity = AllocEntity(&g_Entities[0xA0], &g_Entities[0xC0]);
        if (newEntity != NULL) {
            newEntity->entityId = E_EXPLOSION_VARIANTS;
            newEntity->pfnUpdate = EntityExplosionVariants;
            newEntity->params = params;
            newEntity->posX.i.hi = newX + i * xStep;
            newEntity->posY.i.hi = newY;
            newEntity->ext.destructAnim.index = variant + i;
            newEntity->drawFlags = ENTITY_SCALEY | ENTITY_SCALEX;
            newEntity->scaleY = newEntity->scaleX =
                g_ExplosionVariantSizes[variant + i];
            sprite = CreateSpriteObject(
                g_SaturnSharedSpriteBank1Resource.allocationIndex,
                g_SaturnSharedSpriteBank1Resource.flags,
                g_SaturnSharedSpriteBank1Resource.images, 5);
            newEntity->unk0 = sprite;
            if (self->unk0 != NULL) {
                sprite->zPriority = self->unk0->zPriority + 1;
            }
        }
    }
}
#undef E_EXPLOSION_VARIANTS
