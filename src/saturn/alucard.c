// SPDX-License-Identifier: AGPL-3.0-or-later
#include "inc_asm.h"
#include "sattypes.h"

#include "alucard.h"

// CheckMoveDirection
s32 func_060A5060(void) {
    s32 result = 0;

    if (g_Player.unk44 & 2) {
        return 0;
    }

    if (!PLAYER.facingLeft) {
        if (g_Player.padPressed & PAD_LEFT) {
            PLAYER.facingLeft = 1;
            g_Player.unk4C = 1;
            result = -1;
        } else if (g_Player.padPressed & PAD_RIGHT) {
            result = 1;
        }
    } else {
        if (g_Player.padPressed & PAD_LEFT) {
            result = 1;
        } else if (g_Player.padPressed & PAD_RIGHT) {
            PLAYER.facingLeft = 0;
            g_Player.unk4C = 1;
            result = -1;
        }
    }

    return result;
}
// func_8010FDF8 on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A50E0, func_060A50E0);

// SAT: func_060A5558
void SetPlayerStep(PlayerSteps step) {
    PLAYER.step = step;
    PLAYER.step_s = 0;
}

// SetSpeedX
void func_060A5574(s32 param_1) {
    if (PLAYER.facingLeft == 1) {
        param_1 = -param_1;
    }
    PLAYER.velocityX = param_1;
}
// func_8010E3B8 on PSX
void func_060A5594(s32 param_1) {
    if (PLAYER.entityRoomIndex == 1) {
        param_1 = -param_1;
    }
    PLAYER.velocityX = param_1;
}
// DecelerateX (PLAYER-specialized Saturn version)
void func_060A55B4(s32 arg0) {
    if (PLAYER.velocityX < 0) {
        PLAYER.velocityX += arg0;
        if (PLAYER.velocityX > 0) {
            PLAYER.velocityX = 0;
        }
    } else {
        PLAYER.velocityX -= arg0;
        if (PLAYER.velocityX < 0) {
            PLAYER.velocityX = 0;
        }
    }
}
// DecelerateY (PLAYER-specialized Saturn version)
void func_060A55E4(s32 arg0) {
    if (PLAYER.velocityY < 0) {
        PLAYER.velocityY += arg0;
        if (PLAYER.velocityY > 0) {
            PLAYER.velocityY = 0;
        }
    } else {
        PLAYER.velocityY -= arg0;
        if (PLAYER.velocityY < 0) {
            PLAYER.velocityY = 0;
        }
    }
}
// DecelerateX (g_CurrentEntity version)
void func_060A5614(s32 arg0) {
    if (g_CurrentEntity->velocityX < 0) {
        g_CurrentEntity->velocityX += arg0;
        if (g_CurrentEntity->velocityX > 0) {
            g_CurrentEntity->velocityX = 0;
        }
    } else {
        g_CurrentEntity->velocityX -= arg0;
        if (g_CurrentEntity->velocityX < 0) {
            g_CurrentEntity->velocityX = 0;
        }
    }
}
// DecelerateY (g_CurrentEntity version)
void func_060A5644(s32 arg0) {
    if (g_CurrentEntity->velocityY < 0) {
        g_CurrentEntity->velocityY += arg0;
        if (g_CurrentEntity->velocityY > 0) {
            g_CurrentEntity->velocityY = 0;
        }
    } else {
        g_CurrentEntity->velocityY -= arg0;
        if (g_CurrentEntity->velocityY < 0) {
            g_CurrentEntity->velocityY = 0;
        }
    }
}
// SetPlayerAnim
void func_060A5674(s32 anim) {
    g_Player.unk39D = (g_Player.unk39D & 0x9F) | 0x10;
    g_Player.anim = anim;
    g_Player.poseTimer = 0;
    g_Player.pose = 0;
}
// func_8010DA2C on PSX
void func_060A56AC(AnimationFrame* frames) {
    g_Player.animFrames = frames;
    g_Player.unk394 = g_Player.unk395 = g_Player.unk396 = 0;
}

void func_060A56D8() {}

// func_8010E470 on PSX
void func_060A56E4(s32 arg0, s32 arg1) {
    g_Entities->velocityX = arg1;
    g_Entities->velocityY = 0;
    g_Entities->step = 2;
    g_Entities->step_s = g_AlucardStateInitData[arg0].unk0;
    func_060A5674(g_AlucardStateInitData[arg0].unk4);
}
// CheckPlayerStuck
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A5738, func_060A5738);
// func_8010E570 on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A580C, func_060A580C);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A5938, func_060A5938);
// func_8010E6AC on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A59E0, func_060A59E0);
// func_8010E7AC on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A5AF0, func_060A5AF0);
// func_8010E83C on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A5B94, func_060A5B94);
// func_8010E940 on PSX
void func_060A5CD8(void) {
    g_Player.unk44 |= 0x21;
    func_060A5674(0x22);
    g_Entities->step_s = 0;
    g_Entities->velocityY = FIX(-4.25);
    if (g_Player.unk72 != 0) {
        g_Entities->velocityY = 0;
    }
}
// DoGravityJump
void func_060A5D50(void) {
    // SetSpeedX
    if (func_060A5060() != 0) {
        func_060A5574(FIX(3.75));
    } else {
        PLAYER.velocityX = 0;
    }

    if (PLAYER.step == Player_Jump) {
        g_Player.unk44 |= 1;
    } else {
        g_Player.unk44 = 0;
    }

    // creates the gravity boot beam
    func_060BAF44(g_CurrentEntity, 2, 0);

    SetPlayerStep(Player_HighJump);
    PLAYER.velocityY = FIX(-12);

    // SetPlayerAnim
    func_060A5674(17);
    g_Player.unk4A = 0;
}

// func_8010FD88 on PSX
void func_060A5E14(void) {
    s32 velocityX;

    g_Entities->step = 0;
    g_Entities->step_s = 3;

    velocityX = FIX(-4.375);
    if (g_Entities->facingLeft == 1) {
        velocityX = -velocityX;
    }
    g_Entities->velocityX = velocityX;
    g_Entities->velocityY = 0;

    func_060A5674(0xBC);
    func_060BAF44(g_CurrentEntity, 0, 0);
    g_Player.unk46 = 0;
    PlaySfx(SFX_SCRAPE_C);
}
// func_8010E3E0 on PSX
static void DestroyPlayerSpellEntity(void) {
    u16* unk48 = &g_Player.unk48;

    if (*unk48 != 0) {
        register void (*destroyEntity)(Entity*);

        destroyEntity = DestroyEntity;
        destroyEntity(&g_Entities[0x10]);
        *unk48 = 0;
    }
}

// PerformDarkMetamorphosis
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A5EA8, func_060A5EA8);
// PerformSummonSpirit
void func_060A5F9C(void) {
    PLAYER.velocityX = PLAYER.velocityY = 0;
    SetPlayerStep(Player_SpellSummonSpirit);
    DestroyPlayerSpellEntity();
    // FACTORY(BP_SUMMON_SPIRIT, 0)
    func_060BAF44(g_CurrentEntity, 0x75, 0);
    func_060A5674(0xC1);
    PlaySfx(SFX_VO_ALU_ATTACK_D);
    func_060A56AC(NULL);
    g_Player.timers[0xC] = 4;
}
// PerformHellfire
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A605C, func_060A605C);
// PerformTetraSpirit
void func_060A60EC(void) {
    PLAYER.velocityX = PLAYER.velocityY = 0;
    SetPlayerStep(Player_SpellTetraSpirit);
    DestroyPlayerSpellEntity();
    func_060BAF44(g_CurrentEntity, 0x10075U, 0);
    func_060A5674(0xC1);
    PlaySfx(SFX_VO_ALU_ATTACK_D);
    func_060A56AC(NULL);
    g_Player.timers[0xC] = 4;
}
// PerformSoulSteal
void func_060A61B0(void) {
    PLAYER.velocityX = PLAYER.velocityY = 0;
    SetPlayerStep(Player_SpellSoulSteal);
    DestroyPlayerSpellEntity();
    func_060A5674(0xC2);
    PlaySfx(0x5C0);
    func_060B95C8(0xC);
    g_Player.timers[0xC] = 4;
}
// PerformSwordBrothers
void func_060A6248(void) {
    func_060A5574(0);
    SetPlayerStep(Player_SpellSwordBrothers);
    DestroyPlayerSpellEntity();
    func_060A5674(0xC1);
    // FACTORY(BP_RIPPLE_OUTLINE, 23)
    func_060BAF44(g_CurrentEntity, 0x00170028, 0);
    g_Player.timers[0xC] = 4;
}
void func_060A62E4(void) {
    s32 velocityX;

    PLAYER.step_s = 3;
    velocityX = FIX(6);
    if (PLAYER.facingLeft == 1) {
        velocityX = -velocityX;
    }
    PLAYER.velocityX = velocityX;
}
// CheckSubwpnChainLimit
s32 func_060A6314(s16 subwpnId, s16 limit) {
    Entity* entity;
    s32 i;
    s32 nFound;
    s32 nEmpty;

    entity = &g_Entities[32];
    for (i = 0, nFound = 0, nEmpty = 0; i < 16; i++, entity++) {
        if (!entity->entityId) {
            nEmpty++;
        }
        if (entity->ext.subweapon.subweaponId &&
            entity->ext.subweapon.subweaponId == subwpnId) {
            nFound++;
        }
        if (nFound >= limit) {
            return -1;
        }
    }
    if (nEmpty) {
        return 0;
    }
    return -1;
}

// CheckChainLimit
s32 func_060A637C(s32 itemId, s32 handId) {
    Entity* entity;
    s32 existing_count;
    s32 i;
    s32 chainLimit;
    Equipment* eDef = &g_EquipDefs[itemId];

    chainLimit = eDef->chainLimit;
    if (chainLimit & 0x80) {
        if (!(g_Player.unk46 & 0x8000)) {
            return 0;
        }
        return -1;
    }

    entity = &g_Entities[16];
    for (i = 16, existing_count = 0; i < 64; i++, entity++) {
        if (entity->ext.weapon.equipId != itemId) {
            continue;
        }

        if (handId != 0) {
            if (entity->params & 0x8000) {
                existing_count++;
            }
        } else {
            if (!(entity->params & 0x8000)) {
                existing_count++;
            }
        }

        if (!(existing_count < chainLimit)) {
            return -1;
        }
    }
    return 0;
}

// func_8010EB5C on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A6420, func_060A6420);

// func_8010ED54 on PSX
void func_060A6618(u8 arg0) {
    PLAYER.velocityY = 0;
    PLAYER.velocityX = 0;
    SetPlayerStep(Player_SwordWarp);
    func_060A5674(arg0);
    func_060BAF44(g_CurrentEntity, 0x14003D, 0);
    g_Player.unk48 = 0;
}

INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A6688, func_060A6688);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A66FC, func_060A66FC);
// func_8010EDB8 on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A67B8, func_060A67B8);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A69F4, func_060A69F4);
// func_8010FAF4 on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A7D3C, func_060A7D3C);
// func_8010DFF0 on PSX
void func_060A7D68(s32 resetAnims, s32 arg1) {
    u16 i;

    g_Player.unk39C = -1;
    if (DAT_060CEA80[0].unk8 == AlucardFrames) {
        for (i = 0; i <= 5; i++) {
            *DAT_060CEA80[i].unk4 = 0;
        }
    }
    if (arg1 != 0) {
        if (arg1 <= 7) {
            g_Player.timers[15] = 8;
            return;
        }
        g_Player.timers[15] = (s16)arg1;
    }
}
// EnableAfterImage
void func_060A7DD0() { g_Player.unk39C = 6; }
s8 func_060A7DE8(void) {
    if (PLAYER.step_s != 0) {
        if (g_unkGraphicsStruct.D_8009744C != 0 ||
            (g_Player.padTapped & 0x20) != 0 || func_06070410(0, 1) < 0) {
            ((void (*)())SetPlayerStep)(Player_UnmorphBat);
            g_Player.unk452 = 0;
            g_Player.unk454 = 0;
            func_060BAF44(g_CurrentEntity, 0x0021007B, 0);
            g_Player.unk39D |= 2;
            PLAYER.velocityY >>= 1;
            return 1;
        }
    }
    return 0;
}
s32 func_060A7E90(void) {
    Collider collider;
    s32 x;
    s32 y;
    s32 left;
    s32 right;
    s32 result;
    s32 speed = 0xC000;

    x = PLAYER.posX.val;
    y = PLAYER.posY.val;

    CheckCollision(x - 0x70000, y, &collider, 0);
    left = collider.effects & EFFECT_MIST_ONLY;

    CheckCollision(x + 0x70000, y, &collider, 0);
    right = collider.effects & EFFECT_MIST_ONLY;

    if (right & left) {
        register void (*call_func)();
        call_func = (void (*)())func_060A5574;
        call_func(speed);
        result = 1;
    } else if (right) {
        PLAYER.velocityX = -speed;
        result = 1;
    } else {
        result = 0;
        if (left) {
            PLAYER.velocityX = speed;
            result = 1;
        }
    }

    return result;
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A7F28, func_060A7F28);

s32 func_060A80E0(void) {
    Collider collider;
    s32 speed = 0xC000;
    s32 x;
    s32 y;
    s32 left;
    s32 right;
    s32 result;

    x = PLAYER.posX.val;
    y = PLAYER.posY.val;

    CheckCollision(x - 0x70000, y, &collider, 0);
    left = collider.effects & EFFECT_MIST_ONLY;

    CheckCollision(x + 0x70000, y, &collider, 0);
    right = collider.effects & EFFECT_MIST_ONLY;

    if (right & left) {
        register void (*call_func)(s32);

        call_func = func_060A5574;
        call_func(speed);
        result = 1;
    } else if (right) {
        PLAYER.velocityX = -speed;
        result = 1;
    } else if (left) {
        PLAYER.velocityX = speed;
        result = 1;
    } else {
        result = 0;
    }

    if (g_Entities[16].step == 5) {
        if (result == 0) {
            DestroyEntity(&g_Entities[16]);
            g_Player.unk39D &= 0xFD;
            return 1;
        }
    } else if (g_Entities[16].step <= 2 && g_Entities[16].step != 0) {
        g_Player.unk46 = 0;
        g_Entities[16].step = 3;
    }

    return 0;
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A81DC, func_060A81DC);

// PlayerStepFall on PSX
void func_060A8D78(void) {
    void (*fn)(s32);
    s32 arg;

    if (g_Player.timers[5] != 0) {
        arg = 1;
        if (g_Player.padTapped & PAD_CROSS) {
            fn = func_060A5B94;
            goto call;
        }
    }
    if (func_060A50E0(0x9029) == 0) {
        arg = FIX(0.078125);
        fn = func_060A55B4;
        fn(arg);
        if (func_060A5060() != 0) {
            arg = FIX(0.9375);
            fn = func_060A5574;
        call:
            fn(arg);
        }
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A8DF4, func_060A8DF4);
void func_060A9658(void) {
    if (func_060A50E0(0x4301C) == 0) {
        SetSpeedXNoInline(FIX(1.875));
        if (func_060A5060() == 0) {
            func_060A580C(0);
        }
    }
}
void func_060A96A0(void) {
    void (*fn)(s32);
    s32 arg;

    if (g_Player.runDisable != 0) {
        fn = func_060A59E0;
        arg = 0;
        goto call;
    }
    g_Player.timers[16] = 8;
    if (func_060A50E0(0x4301C) == 0) {
        arg = FIX(0.15625);
        fn = func_060A55B4;
        fn(arg);
        if (func_060A5060() == 0) {
            arg = 0;
            fn = func_060A580C;
            goto call;
        }
        if (PLAYER.step_s == 0) {
            arg = 0x2D000;
            fn = func_060A5574;
        call:
            fn(arg);
        }
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A972C, func_060A972C);
void func_060A9D90(u16 arg0) {
    s32 xOffset;

    xOffset = 4;
    if (PLAYER.facingLeft) {
        xOffset = -4;
    }
    PLAYER.posY.val -= FIX(22);
    PLAYER.posX.i.hi += xOffset;
    func_060BAF44(g_CurrentEntity, 0x10004U, 0);
    PLAYER.posY.val += FIX(22);
    PLAYER.posX.i.hi -= xOffset;
    if (arg0 & 1) {
        func_0600FB0C(3);
        PlaySfx(SFX_WALL_DEBRIS_B);
    }
    if (arg0 & 2) {
        PLAYER.velocityX = 0;
        PLAYER.velocityY = 0;
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60A9E3C, func_060A9E3C);
void func_060AA0FC(void) {
    if (g_Player.timers[1] != 0) {
        func_060BAF44(g_CurrentEntity, 0x17002CU, 0);
    }
    if (g_Player.timers[0] != 0) {
        func_060BAF44(g_CurrentEntity, 0x16002CU, 0);
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AA150, func_060AA150);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AA23C, func_060AA23C);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AADE4, func_060AADE4);
void func_060AB090(void) {
    if (g_Player.unk39D & 0x20) {
        func_060A580C(0);
    }
}
void func_060AB0BC(void) {
    if (g_Player.unk39D & 0x20) {
        func_060A56E4NoInline(0, 0);
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AB0E8, func_060AB0E8);
void func_060AB308(void) {
    PlayerState* player = &g_Player;

    if (player->poseTimer == 7 && player->pose == 1) {
        func_060BAF44(g_CurrentEntity, 0x160028, 0);
        PlaySfx(SFX_UI_MP_FULL);
        func_060BAF44(g_CurrentEntity, 0x70, 0);
    }
    if (player->unk39D & 0x20) {
        func_060A580C(0);
    }
}
void func_060AB37C(void) {
    if (g_Player.unk39D & 0x20) {
        func_060A56E4NoInline(0, 0);
    }
}
// func_8010E0D0 on PSX
void func_060AB3A8(s32 arg) {
    if (arg == 1) {
        Entity* entities = g_Entities;
        Entity* entity;

        entity = func_060BAF44(entities, 0x47002C, 0);
        if (entity != NULL) {
            entity->flags |= FLAG_UNK_10000;
        }

        entity = func_060BAF44(entities, 0x40002C, 0);
        if (entity != NULL) {
            entity->flags |= FLAG_UNK_10000;
        }
    }

    func_060A7D68(1, 1);
}
// func_8010E168 on PSX
void func_060AB44C(s32 kind, s16 invincibilityFrames) {
    if (kind == 0) {
        func_060BAF44(g_CurrentEntity, 0x15002CU, 0);
        if (g_Player.timers[0xD] <= invincibilityFrames) {
            g_Player.timers[0xD] = invincibilityFrames;
        }
    } else if (g_Player.timers[0xE] <= invincibilityFrames) {
        g_Player.timers[0xE] = invincibilityFrames;
    }
}
void func_060AB4A4(void) {
    switch (PLAYER.step_s) {
    case 0:
        func_060B7A6C();
        g_Player.damagePalette = 0x46;
        g_Player.timers[2] = 6;
        PLAYER.velocityX = 0;
        PLAYER.velocityY = 0;
        func_060A5674NoInline(0x29);
        func_060BAF44(g_CurrentEntity, 0, 0);
        func_060BAF44(g_CurrentEntity, 0x0058002C, 0);
        PLAYER.step_s++;
        break;
    case 1:
        if (g_Player.unk39D & 0x40) {
            PlaySfx(0x5C3);
            func_060A580C(0);
        }
        break;
    }
}
void func_060AB558(void) {
    PLAYER.velocityY = 0;
    PLAYER.velocityX = 0;
    if ((g_Player.padSim >> 16) != 2) {
        func_060A580C(0);
    }
}
void func_060AB590(void) {
    PLAYER.velocityY = 0;
    PLAYER.velocityX = 0;
    if ((g_Player.padSim >> 16) != 2) {
        ((void (*)())SetPlayerStep)(Player_AxearmorStand);
        PLAYER.velocityY = 0;
        PLAYER.velocityX = 0;
        func_060A5674NoInline(0xD2);
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AB5E0, func_060AB5E0);
s32 func_060AB78C(void) {
    register void (*set_player_step)(PlayerSteps);

    if (PLAYER.step_s != 0) {
        if (g_unkGraphicsStruct.D_8009744C == 0 &&
            (g_Player.padTapped & 0x40) == 0 && func_06070410(1, 1) >= 0) {
            if (func_0606FC60(8) != 0) {
                return 0;
            }
            if (DAT_060CE490 != 0) {
                DAT_060CE490--;
            }
            if (DAT_060CE490 != 0) {
                return 0;
            }
        }
        func_060A5060();
        set_player_step = SetPlayerStep;
        set_player_step(Player_UnmorphMist);
        return 1;
    }
    return 0;
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AB814, func_060AB814);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ABCF0, func_060ABCF0);
void func_060ABFA4(void) {
    if (PLAYER.step_s == 0) {
        if (g_Entities[0x10].entityId == 0) {
            DAT_060CE494 = 0x10;
            func_060BAF44(g_CurrentEntity, 0x15003D, 0);
            PLAYER.step_s++;
        }
    } else if (--DAT_060CE494 == 0) {
        PLAYER.palette = 0;
        func_060A580C(0);
    }
}
// Nudges the player towards a fixed X position, one pixel per frame.
void func_060AC018(void) {
    s32 distance;

    if (g_CurrentRoom.stageID == STAGE_TOP) {
        distance = (g_Tilemap.left << 8) + g_PlayerX;
        if (distance < 0) {
            distance = -distance;
        }
        if ((distance - 0x1F8F) > 0) {
            PLAYER.posX.i.hi--;
        }

        distance = (g_Tilemap.left << 8) + g_PlayerX;
        if (distance < 0) {
            distance = -distance;
        }
        if ((distance - 0x1F8F) < 0) {
            PLAYER.posX.i.hi++;
        }
    }

    if (g_CurrentRoom.stageID == STAGE_RTOP) {
        distance = (g_Tilemap.left << 8) + g_PlayerX;
        if (distance < 0) {
            distance = -distance;
        }
        if ((distance - 0x20EE) > 0) {
            PLAYER.posX.i.hi--;
        }

        distance = (g_Tilemap.left << 8) + g_PlayerX;
        if (distance < 0) {
            distance = -distance;
        }
        if ((distance - 0x20EE) < 0) {
            PLAYER.posX.i.hi++;
        }
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AC0C8, func_060AC0C8);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AC20C, func_060AC20C);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AC2F0, func_060AC2F0);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AC574, func_060AC574);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AC8F4, func_060AC8F4);
void func_060ACACC(void* unused, SpriteObject* sprite, s32 count) {
    s32 i;

    sprite->flags &= ~FLAG_UNK_40;
    if (PLAYER.drawFlags & ENTITY_ROTATE) {
        sprite->flags |= FLAG_UNK_40;
        sprite->rotate = PLAYER.rotate;
    } else {
        sprite->rotate = 0;
    }

    sprite->scaleX = sprite->scaleY = 0x40;
    if (PLAYER.drawFlags & ENTITY_SCALEX) {
        sprite->scaleX = (u32)PLAYER.scaleX >> 2;
        sprite->flags |= FLAG_UNK_40;
    }
    if (PLAYER.drawFlags & ENTITY_SCALEY) {
        sprite->scaleY = (u32)PLAYER.scaleY >> 2;
        sprite->flags |= FLAG_UNK_40;
    }

    for (i = 0; i < count; i++) {
        sprite->parts->attributes &= ~0x2000;
        sprite++;
    }
}
// PlayAnimation (Saturn player-specialized version)
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ACB6C, func_060ACB6C);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ACF00, func_060ACF00);

void func_060AD44C(s32 arg0, s32 arg1) {
    u16 index = 0xFFFF;
    u16 buttons = g_Player.padTapped;
    u16 steps[6] = {7, 5, 24, 14, 9, 25};

    if (buttons & 0x40) {
        index = 0;
    } else if (buttons & 0x20) {
        index = 1;
    } else if (buttons & 0x10) {
        index = 2;
    }

    if (index != 0xFFFF) {
        if (steps[index] == PLAYER.step) {
            index += 3;
        }
        PLAYER.step = steps[index];
        PLAYER.step_s = 0;
        g_Player.unk39C = 0xFF;
        PLAYER.rotate = 0;
    }

    if (PLAYER.step != 0x18 && PLAYER.step != 0x19) {
        func_060B7994();
    }
}

INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AD524, func_060AD524);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AD714, func_060AD714);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ADACC, func_060ADACC);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ADB80, func_060ADB80);

void func_060ADD50() {}

void func_060ADD5C() {}

void func_060ADD68() {}

// func_8010DF70 on PSX
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ADD74, func_060ADD74);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ADDDC, func_060ADDDC);
// AluInit
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60ADF3C, func_060ADF3C);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE048, func_060AE048);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE184, func_060AE184);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE284, func_060AE284);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE36C, func_060AE36C);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE544, func_060AE544);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE6F4, func_060AE6F4);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AE8E4, func_060AE8E4);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AEAE8, func_060AEAE8);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AECC4, func_060AECC4);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AEEE4, func_060AEEE4);
void func_060AEFBC(void) {
    if (DAT_060C84F8 == 0) {
        if (g_Status.mp == g_Status.mpMax &&
            !(g_Player.status & PLAYER_STATUS_UNK100000)) {
            if (g_Player.demo_timer == 0) {
                func_060BAF44(g_CurrentEntity, 0x28U, 0);
                PlaySfx(SFX_UI_MP_FULL);
            }
            DAT_060C84F8++;
        }
    } else if (g_Status.mp != g_Status.mpMax) {
        DAT_060C84F8 = 0;
    }
}
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AF050, func_060AF050);
void func_060AF124(s32 arg0) {
    SotnFixed32 auraColors[2] = {0, 0};

    auraColors[0].val = 0xC210;
    auraColors[1].val = 0x801F;
    if (arg0 != 0) {
        SetPlTransNonSeparateAura();
    } else {
        func_0600A330();
    }
    g_Player.unk39E |= 0x80;
    DAT_060CE4B2 = auraColors[arg0 & 1].i.lo;
    DAT_060CE4B4 = 0x80;
    DAT_060CE972 = 0;
}

const u16 DAT_060AF1AC[] = {
    0xC210, 0xA108, 0xFFFF, 0xF39C, 0xA94A, 0x9084, 0xE318, 0xA94A,
};

INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AF1BC, func_060AF1BC);

void func_060AF4A0(void) { func_060AF1BC(1); }

INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AF4B8, func_060AF4B8);
void func_060AF550(void) {
    Entity* entity;
    SpriteObject* sprite;
    u16* addr2;
    u16* addr4;
    u16* addr6;

    g_Player.unk452 = 0;
    if (PLAYER.rotate == 0x800 && PLAYER.step == 8) {
        PLAYER.drawFlags =
            (s8)PLAYER.drawFlags &
            (ENTITY_BLINK | ENTITY_MASK_B | ENTITY_MASK_G | ENTITY_MASK_R |
             ENTITY_OPACITY | ENTITY_SCALEY | ENTITY_SCALEX);
        PLAYER.rotate = 0;
        PLAYER.animCurFrame = 0x9D;
        PLAYER.facingLeft = ((s16)PLAYER.facingLeft + 1) & 1;
    }
    if (g_Player.timers[11] != 0) {
        g_Player.timers[11] = 0;
        {
            volatile SotnFixed32 auraColors[2] = {0, 0};

            auraColors[0].val = 0xC210;
            auraColors[1].val = 0x801F;
            func_0600A330();
            *(u8*)&g_Player.unk39E |= 0x80;
            DAT_060CE4B2 = auraColors[0].i.lo;
            DAT_060CE4B4 = 0x80;
            DAT_060CE972 = 0;
        }
    }
    entity = &PLAYER;
    entity->blendMode = BLEND_NO;
    addr2 = (u16*)&entity->unk24;
    addr4 = (u16*)&entity->unk26;
    *addr4 = 0;
    *addr2 = 0;
    sprite = func_0600BD4C(entity->unk0);
    addr2 = &sprite->slotAndStreamId;
    addr4 = &sprite->charBase;
    addr6 = &sprite->clutBase;
    *addr6 = -0x3DF0;
    *addr4 = -0x3DF0;
    *addr2 = -0x3DF0;
    sprite->flags = -0x3DF0;
}

INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AF654, func_060AF654);
void func_060AF7F0(void) {
    if (g_Status.equipment[0] == 0x8F &&
        g_Status.equipment[1] == g_Status.equipment[0]) {
        Callback callback;
        s32 result;

        callback = DAT_060D6018;
        result = callback();
        if (result == 0x38) {
            callback = DAT_060D9018;
            result = callback();
            if (result == 0x38) {
                if (g_Player.timers[0xB] == 0) {
                    struct {
                        s32 unk0;
                        s32 unk4;
                    } sp = {0, 0};

                    sp.unk0 = 0xC210;
                    sp.unk4 = 0x801F;
                    SetPlTransNonSeparateAura();
                    *(s8*)&g_Player.unk39E |= 0x80;
                    DAT_060CE4B2 = ((s16*)&sp)[3];
                    DAT_060CE4B4 = 0x80;
                    DAT_060CE972 = 0;
                }
                g_Player.timers[0xB] = 0x20;
                if (g_Player.unk3FC != 0 && g_Status.D_80097C40 <= -2U) {
                    g_Status.D_80097C40 += 1;
                }
            }
        }
    }
    g_Player.unk3FC = 0;
}
typedef enum {
    TELEPORT_CHECK_NONE = 0,
    TELEPORT_CHECK_TO_RTOP = 2,
    TELEPORT_CHECK_TO_TOP = 4
} TeleportCheck;

extern s32 g_PlayerX;
extern s32 g_PlayerY;

// GetTeleportToOtherCastle
TeleportCheck func_060AF8E0(void) {
    if (PLAYER.step != Player_Stand || PLAYER.step_s != 1) {
        return TELEPORT_CHECK_NONE;
    }
    if (g_CurrentRoom.stageID == STAGE_TOP) {
        if (ABS((g_Tilemap.left << 8) + g_PlayerX - 8079) < 4 &&
            ABS((g_Tilemap.top << 8) + g_PlayerY - 2127) < 4) {
            return TELEPORT_CHECK_TO_RTOP;
        }
    }
    if (g_CurrentRoom.stageID == STAGE_RTOP) {
        if (ABS((g_Tilemap.left << 8) + g_PlayerX - 8430) < 4 &&
            ABS((g_Tilemap.top << 8) + g_PlayerY - 14407) < 4) {
            return TELEPORT_CHECK_TO_TOP;
        }
    }
    return TELEPORT_CHECK_NONE;
}
s32 func_060AF9D4(void) {
    u32 pressed;
    s32 result;
    u32 i;

    pressed = g_pads[0].pressed;
    result = pressed & 0x0000F800u;
    for (i = 0; i < 8; i++) {
        if (g_Settings.buttonMask[i] & pressed) {
            result |= g_ButtonMask[i];
        }
    }
    return result;
}
// EntityAlucard
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60AFA20, func_060AFA20);
INCLUDE_ASM("asm/saturn/alucard/f_nonmat", f60B0310, func_060B0310);
s16 func_060B0584(void) {
    Collider collider;
    s32 yvar;
    s32 collisions;
    s32 i;
    s32 xCenter;
    s32 xRight;
    s32 xLeft;
    s32 filter;

    filter = EFFECT_SOLID_FROM_ABOVE | EFFECT_SOLID;
    xCenter = PLAYER.posX.val;
    xRight = PLAYER.posX.val + FIX(4);
    xLeft = PLAYER.posX.val - FIX(4);

    for (i = 0; i < 4; i++) {
        yvar = PLAYER.posY.val + g_AlucardCollisionProbeYOffsets[i];
        collisions = 0;
        CheckCollision(xCenter, yvar, &collider, 0);
        if ((collider.effects & filter) == EFFECT_SOLID) {
            collisions++;
        }
        CheckCollision(xRight, yvar, &collider, 0);
        if ((collider.effects & filter) == EFFECT_SOLID) {
            collisions++;
        }
        CheckCollision(xLeft, yvar, &collider, 0);
        if ((collider.effects & filter) == EFFECT_SOLID) {
            collisions++;
        }
        if (collisions != 0) {
            return i + 1;
        }
    }
    return 0;
}
void func_060B0638(s32 arg0, s32 arg1, s32 arg2) {
    if (g_Player.healKind != 0) {
        g_Status.hp += g_Player.healAmount;
        func_800FE8F0();
        func_060B9610Healing(g_Player.healAmount, 1);

        if (g_Player.healKind == 1) {
            PlaySfx(SFX_HEALTH_PICKUP);
            if (!(g_Player.status & PLAYER_STATUS_STONE)) {
                func_060BAF44(g_CurrentEntity, 0x44002C, 0);
            }
        }

        if (g_Player.healKind == 2 &&
            !(g_Player.status & PLAYER_STATUS_STONE)) {
            func_060BAF44(g_CurrentEntity, 0x48002C, 0);
        }

        if (g_Status.hpMax < g_Status.hp) {
            g_Status.hp = g_Status.hpMax;
        }
        g_Player.healKind = 0;
    }
}
void func_060B071C(void) {
    if (g_pads[0].tapped & PAD_R1) {
        DAT_060CE4B0++;
    } else if (g_pads[0].tapped & PAD_L1) {
        DAT_060CE4B0--;
    }
}
