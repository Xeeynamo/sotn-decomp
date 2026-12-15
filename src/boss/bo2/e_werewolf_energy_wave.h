// SPDX-License-Identifier: AGPL-3.0-or-later

extern EInit D_us_80180578;

/*
 * Suggested name: EntityWerewolfEnergyWave.
 * Controls the energy wave's movement, animation and
 * apparent interaction with the Minotaur.
 */
void func_us_801B503C(Entity* self) {
    Entity* parent;
    s32 temp;
    s16 angle;

    switch (self->step) {
    case 0:
        InitializeEntity(D_us_80180578);
        self->animCurFrame = 0x39;

        if (self->facingLeft) {
            self->velocityX = FIX(4.5);
        } else {
            self->velocityX = FIX(-4.5);
        }

        self->velocityY = 0;
        parent = self->ext.werewolfBoss.parent;

        temp = parent->velocityX;
        if (self->facingLeft) {
            temp = -temp;
        }

        if (temp > 0 || (parent->flags & FLAG_DEAD)) {
            self->ext.werewolfBoss.signal = 0;
            parent->ext.minotaur.signal = 1;
        }
        /* fall through */
    case 1:
        MoveEntity();
        self->velocityY -= FIX(0.078125);

        angle = ratan2(-self->velocityY, abs(self->velocityX));

        if (angle > 0x200) {
            self->animCurFrame = 0x3A;
        }
        if (angle > 0x280) {
            self->animCurFrame = 0x3B;
        }
        if (angle > 0x300) {
            self->animCurFrame = 0x3C;
        }
        if (angle > 0x380) {
            self->animCurFrame = 0x3D;
        }

        if (self->ext.werewolfBoss.signal) {
            PlaySfxPositional(SFX_ANIME_SWORD_B);

            parent = self->ext.werewolfBoss.parent;
            temp = self->posX.i.hi - parent->posX.i.hi;

            if (abs(temp) < 0x10) {
                parent->ext.minotaur.signal = 1;
                self->facingLeft ^= 1;
                self->velocityX = -self->velocityX * 2;
                self->velocityY = FIX(2.0);
                self->animCurFrame = 0x39;
                self->step++;
            }
        }
        break;

    case 2:
        MoveEntity();
        break;
    }
}
