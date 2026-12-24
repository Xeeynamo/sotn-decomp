// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef SATURN_TYPES_H
#define SATURN_TYPES_H

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef signed long long s64;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef unsigned long uptr;

#ifdef SATZ
void* sotn_satz_retail_address(u32 address);
#define RETAIL_ADDRESS(address) sotn_satz_retail_address(address)
#else
#define RETAIL_ADDRESS(address) ((void*)(address))
#endif

#define true 1
#define false 0
#define bool s32

#define NULL 0
#define FIX(x) ((s32)((x) * 65536.0))
#define FLT(x) ((s32)((x) * 4096.0))
#define ROT(x) ((s32)(FLT(x) / 360))

#define LEN(x) ((s32)(sizeof(x) / sizeof(*(x))))

typedef struct {
    u8 storedWidth;
    u8 storedHeight;
    u16 characterOffsetUnits;
} SaturnSpriteImage;

typedef enum {
    PAD_NONE = 0x0000,
    PAD_L1 = 0x0008,
    PAD_TRIANGLE = 0x0020,
    PAD_R1 = 0x0080,
    PAD_CROSS = 0x0100,
    PAD_SQUARE = 0x0400,
    PAD_START = 0x0800,
    PAD_UP = 0x1000,
    PAD_DOWN = 0x2000,
    PAD_LEFT = 0x4000,
    PAD_RIGHT = 0x8000,
} PlayerPad;

typedef enum {
    WALL_NONE,
    WALL_TOP,
    WALL_LEFT,
    WALL_BOTTOM,
    WALL_RIGHT,
} WallSide;

#define STAGE_INVERTEDCASTLE_MASK 0x1F
#define STAGE_INVERTEDCASTLE_FLAG 0x20
#define STAGE_ST0 0x1F
#define STAGE_TOP 0x0B
#define STAGE_RTOP (STAGE_TOP | STAGE_INVERTEDCASTLE_FLAG)
#define TOTAL_ENTITY_COUNT 256
#define STAGE_ENTITY_START 64
#define FACTORY(id, param) ((id) + (param << 16))

#define SET_STOP_MUSIC 0xF000000A
#define SET_UNK_0B 0xF000000B
#define SET_PAUSE_SFX_SCRIPTS 0xF000000E
#define SET_UNPAUSE_SFX_SCRIPTS 0xF000000F
#define SET_UNK_10 0xF0000010
#define SET_XA_PLAYBACK 0xF0000011
#define SET_UNK_80 0xF0000080
#define SET_RELEASE_RATE_LOW_20_21 0xF00000A3
#define SET_KEY_ON_20_21 0xF00000A4
#define SET_RELEASE_RATE_LOW_22_23 0xF00000A7
#define SET_KEY_ON_22_23 0xF00000A8
#define SFX_WEAPON_SWISH_B 0x60B
#define SFX_METAL_CLANG_E 0x611
#define SFX_SCRAPE_C 0x617
#define SFX_GLASS_BREAK_E 0x61D
#define SFX_WEAPON_STAB_A 0x62D
#define SFX_WEAPON_STAB_B 0x62E
#define SFX_WEAPON_APPEAR 0x62F
#define SFX_UI_CONFIRM 0x633
#define SFX_TELEPORT_BANG_A 0x635
#define SFX_TELEPORT_BANG_B 0x636
#define SFX_START_SLAM_B 0x63D
#define SFX_ANIME_SWORD_C 0x641
#define SFX_DOOR_OPEN 0x642
#define SFX_WALL_DEBRIS_B 0x644
#define SFX_STOMP_HARD_B 0x647
#define SFX_STOMP_SOFT_A 0x64B
#define SFX_STOMP_SOFT_B 0x64C
#define SFX_SAVE_HEARTBEAT 0x64D
#define SFX_BAT_SCREECH 0x64E
#define SFX_DOOR_CLOSE_A 0x64F
#define SFX_UNK_MARIA_65C 0x65C
#define SFX_TRANSFORM 0x668
#define SFX_WEAPON_HIT_A 0x678
#define SFX_HEART_PICKUP 0x67A
#define SFX_UI_MOVE 0x67B
#define SFX_ITEM_PICKUP 0x67C
#define SFX_UI_MP_FULL 0x67D
#define SFX_LEVEL_UP 0x687
#define SFX_WEAPON_SCRAPE_ECHO 0x689
#define SFX_HEALTH_PICKUP 0x68E
#define SFX_MAGIC_SWITCH 0x69D
#define SFX_TRANSFORM_LOW 0x6A0
#define SFX_RAPID_SCRAPE_3X 0x6A3
#define SFX_UI_SUBWEAPON_TINK 0x6A4
#define SFX_GOLD_PICKUP 0x6A9
#define SFX_UI_ALERT_TINK 0x6AD
#define SFX_TRANSFORM_3X 0x6B1
#define SFX_RIC_FLAME_WHIP 0x6B5
#define SFX_SAVE_COFFIN_SWISH 0x6E0
#define SFX_RIC_SUC_REVIVE 0x6E2
#define SFX_TELEPORT_SYNTH_UP 0x6E9
#define SFX_TELEPORT_SYNTH_DOWN 0x6EA
#define SFX_VO_ALU_PAIN_A 0x701
#define SFX_VO_ALU_PAIN_E 0x705
#define SFX_VO_ALU_ATTACK_B 0x709
#define SFX_VO_ALU_ATTACK_C 0x70A
#define SFX_VO_ALU_ATTACK_D 0x70B
#define SFX_VO_RIC_ATTACK_A 0x710
#define SFX_VO_RIC_ATTACK_B 0x711
#define SFX_VO_RIC_ATTACK_C 0x712
#define SFX_VO_RIC_ATTACK_YELL 0x713
#define SFX_VO_RIC_PAIN_B 0x716
#define SFX_VO_RIC_PAIN_C 0x717
#define SFX_RIC_WHIP_HIT 0x718
#define SFX_RIC_WHIP_ATTACK 0x719
#define SFX_RIC_SLIDE_SKID 0x71A
#define SFX_VO_MAR_ATTACK_C 0x71D
#define SFX_UNK_MARIA_726 0x726
#define SFX_ALU_ZZZ_SNORE 0x803

#define PLAYER g_Entities[PLAYER_CHARACTER]

#ifdef SATZ
#define LOW(x)                                                                 \
    ((s32)((u32)(u16)((const s16*)&(x))[0] << 16 | (u16)((const s16*)&(x))[1]))
#define SET_LOW(x, v)                                                          \
    do {                                                                       \
        s32 low_ = (v);                                                        \
        ((s16*)&(x))[0] = (s16)(low_ >> 16);                                   \
        ((s16*)&(x))[1] = (s16)low_;                                           \
    } while (0)
#else
#define LOW(x) (*(s32*)&(x))
#define SET_LOW(x, v) (LOW(x) = (v))
#endif

#define ABS(x) ((x) < 0 ? -(x) : (x))

typedef union {
    s32 val;
    struct {
#ifdef SATZ
        s16 lo;
        s16 hi;
#else
        s16 hi;
        s16 lo;
#endif
    } i;
} SotnFixed32;

#define POSE(duration, frameNo, hitboxNo)                                      \
    {(duration), (((frameNo) & 0x1FF) | (((hitboxNo) & 0x7F) << 9))}
#define POSE_LOOP(frame) {0, frame}
#define POSE_END {-1, 0}
#define POSE_JUMP(anim) {-2, anim}
typedef struct {
    u16 duration;
    u16 pose;
} AnimationFrame;

typedef struct {
    u8 duration;
    u8 frame;
    u8 hitbox;
} SaturnAnimationFrame;

typedef struct {
    s8 offsetX;
    s8 offsetY;
    s8 hitboxWidth;
    s8 hitboxHeight;
} FrameProperty;

typedef struct {
    s16 attack;
    u8 hitboxWidth;
    u8 hitboxHeight;
    s8 hitboxOffX;
    s8 hitboxOffY;
    u16 attackElement;
    u16 hitboxState;
    u8 unkA;
    u8 unkB;
    u16 unkC;
    u16 entityRoomIndex;
} SaturnEntityCombatConfig;

typedef struct Collider {
    /* 0x00 */ u32 effects;
    /* 0x04 */ s32 unk4; // possibly an x offset
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14; // Left edge of queried tile collision
    /* 0x18 */ s32 unk18; // Top edge of queried tile collision
    /* 0x1C */ s32 unk1C; // Right edge of queried tile collision
    /* 0x20 */ s32 unk20; // Bottom edge of queried tile collision
} Collider;               /* size=0x24 */

typedef struct {
    /* 0x00 */ u16* flags;
    /* 0x04 */ u8 pad04[0x14];
    /* 0x18 */ u16 enabled;
} StatusFlagContext;

struct Entity;

typedef void (*PfnEntityUpdate)(struct Entity*);

typedef enum {
    Player_Stand,
    Player_Walk,
    Player_Crouch,
    Player_Fall,
    Player_Jump,
    Player_MorphBat,
    Player_AlucardStuck,
    Player_MorphMist,
    Player_HighJump,
    Player_UnmorphBat,
    Player_Hit,
    Player_StatusStone,
    Player_BossGrab, // Darkwing Bat and Akmodan II
    Player_KillWater,
    Player_UnmorphMist,
    Player_SwordWarp, // Alucard Sword and Osafune Katana
    Player_Kill,
    Player_Unk17,
    Player_Teleport,  // also Grand Cross and Spiral Axe
    Player_FlameWhip, // also Godspeed Shoes Sprint
    Player_Unk20,
    Player_ThousandBlades,
    Player_RichterFourHolyBeasts,
    Player_Slide,
    Player_Unk24, // MorphWolf and Richter's Tackle
    Player_Unk25, // UnmorphWolf and Sprint
    Player_SlideKick,
    Player_Unk27, // other item crashes
    Player_SpellDarkMetamorphosis = 32,
    Player_SpellSummonSpirit,
    Player_SpellHellfire,
    Player_SpellTetraSpirit,
    Player_Spell36,
    Player_SpellSoulSteal,
    Player_Unk38,
    Player_SpellSwordBrothers,
    Player_AxearmorStand,
    Player_AxearmorWalk,
    Player_AxearmorJump,
    Player_AxearmorHit,
    Player_MariaSpellGuardianKnuckle = 48,
    Player_MariaSpellGenbu,
    Player_MariaSpellByakko,
    Player_MariaSpellSeiryuu,
    Player_MariaSpellSuzaku,
    Player_MariaSpellFourHolyBeasts,
} PlayerSteps;

// Flags for entity->flags
typedef enum {
    FLAG_UNK_10 = 0x10,
    FLAG_UNK_20 = 0x20,
    FLAG_UNK_40 = 0x40,
    FLAG_UNK_80 = 0x80,
    FLAG_DEAD = 0x100, // entity must execute its death routine
    FLAG_UNK_200 = 0x200,
    FLAG_UNK_400 = 0x400,
    FLAG_UNK_800 = 0x800,
    FLAG_UNK_1000 = 0x1000,
    FLAG_UNK_2000 = 0x2000,
    FLAG_UNK_4000 = 0x4000,
    FLAG_UNK_8000 = 0x8000,
    FLAG_UNK_10000 = 0x10000,
    FLAG_UNK_20000 = 0x20000,         // func_8011A9D8 will destroy if not set
    FLAG_POS_PLAYER_LOCKED = 0x40000, // entity follows player position
    FLAG_UNK_80000 = 0x80000,
    FLAG_UNK_100000 = 0x100000,
    FLAG_UNK_00200000 = 0x00200000,
    FLAG_SUPPRESS_STUN = 0x400000, // disable invincibility frames
    FLAG_HAS_PRIMS = 0x800000,     // call FreePrimitives on DestroyEntity
    FLAG_NOT_AN_ENEMY = 0x01000000,
    FLAG_UNK_02000000 = 0x02000000,
    FLAG_KEEP_ALIVE_OFFCAMERA = 0x04000000, // don't destroy entity off-screen
    FLAG_POS_CAMERA_LOCKED = 0x08000000,    // entity follows camera position
    FLAG_UNK_10000000 = 0x10000000,         // CHI func_801A169C: "Is Airborne"?
    FLAG_UNK_20000000 = 0x20000000,
    FLAG_DESTROY_IF_BARELY_OUT_OF_CAMERA = 0x40000000,
    FLAG_DESTROY_IF_OUT_OF_CAMERA = 0x80000000,
} EntityFlag;

typedef struct Primitive {
    u16 type;
    s16 priority;
    u16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    s16 x2;
    s16 y2;
    s16 x3;
    s16 y3;
    u16 unk1C;
    u16 drawMode;
    struct Primitive* next;
} Primitive;

typedef struct {
    u8 disableFlag;
    u8 resetFlag;
    u8 index;
    u8 timer;
} ET_AfterImage;

typedef struct {
    /* 0x78 */ u8 pad78[0x10];
    /* 0x88 */ struct Entity* parent;
    /* 0x8C */ s16 newEntityId;
    /* 0x8E */ s16 unk8E;
    /* 0x90 */ s16 amount;
    /* 0x92 */ s16 nPerCycle;
    /* 0x94 */ s16 tCycle;
    /* 0x96 */ s16 delay;
    /* 0x98 */ s16 kind;
    /* 0x9A */ s16 isNonCritical;
    /* 0x9C */ u16 paramsBase;
    /* 0x9E */ s16 incParamsKind;
    /* 0xA0 */ s16 origin;
    /* 0xA2 */ s16 spawnIndex;
    /* 0xA4 */ s16 entityIdMod;
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ s16 argLow;
    /* 0xAC */ s16 argHigh;
} ET_Factory;

typedef struct {
    s16 buttonsCorrect;
    s16 timer;
} ButtonComboState;

typedef struct {
    /* 0x7C */ u8 pad0[0x4];
    /* 0x80 */ u8* anim;
    /* 0x84 */ s16 angle;
    /* 0x86 */ u8 pad86[2];
    /* 0x88 */ u8 puffStyle;
    /* 0x89 */ u8 speed;
} ET_ExplosionPuffOpaque;

typedef struct {
    /* 0x7C */ s16 timer;
    /* 0x7E */ s16 crashIndex;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ s32 : 32;
    /* 0x8C */ struct Entity* parent;
#ifndef SATZ
    /* 0x90 */ s32 : 32;
#endif
    /* 0x94 */ s32 : 32;
    /* 0x98 */ s32 : 32;
    /* 0x9C */ s32 : 32;
    /* 0xA0 */ s32 : 32;
    /* 0xA4 */ s32 : 32;
    /* 0xA8 */ s32 : 32;
    /* 0xAC */ s32 : 32;
    /* 0xB0 */ s16 subweaponId;
    /* 0xB2 */ s16 unkB2;
} ET_Subweapon;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ struct Entity* parent;
} ET_BatFamBlueTrail;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s16 previouslyInitialized;
    /* 0x7E */ s16 batIndex;
    /* 0x80 */ s16 randomMovementAngle;
    /* 0x82 */ s16 targetAngle;
    /* 0x84 */ s16 randomMovementScaler;
    /* 0x86 */ s16 angleStep;
    /* 0x88 */ s16 frameCounter;
    /* 0x8A */ s16 doUpdateCloseAnimation;
    /* 0x8C */ s32 : 32;
    /* 0x90 */ s32 : 32;
    /* 0x94 */ s32 : 32;
    /* 0x98 */ s32 : 32;
    /* 0x9C */ struct Entity* follow;
    /* 0xA0 */ struct Entity* attackTarget;
    /* 0xA4 */ s16 hasShotFireball;
    /* 0xA6 */ s16 : 16;
    /* 0xA8 */ s16 cameraX;
    /* 0xAA */ s16 cameraY;
    /* 0xAC */ s16 lastPlayerPosX;
    /* 0xAE */ s16 lastPlayerPosY;
    /* 0xB0 */ struct SpriteParts* unkB0;
} ET_Bat;

typedef struct {
    u16 timer;
    s16 : 16;
    u8 aliveTimer;
    s8 : 8;
    s16 : 16;
    s32 fallSpeed;
    s16 gravity;
    s16 sparkleTimer;
    u16 iconSlot;
    s16 : 16;
    s32 : 32;
    s32 castleFlag;
} ET_EquipItemDrop;

typedef union {
    u8 u8[0x3C];
    s8 s8[0x3C];
    u16 u16[0x1E];
    s16 s16[0x1E];
    u32 u32[0xF];
    s32 s32[0xF];
} ET_Placeholder;

typedef struct {
    s32 unk0;
    s32 unk4;
    Primitive* unk8;
    Primitive* unkC;
    Primitive* unk10;
    Primitive* unk14;
    Primitive* unk18;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} ET_SaveRoom;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s16 unk84;
    /* 0x86 */ s16 : 16;
    /* 0x88 */ s32 : 32;
    /* 0x8C */ s32 : 32;
    /* 0x90 */ s32 : 32;
    /* 0x94 */ s32 : 32;
    /* 0x98 */ u8 unk98;
} ET_BloodyZombie;

typedef struct {
    /* 0x78 */ u8 timer;
    /* 0x79 */ u8 : 8;
    /* 0x7A */ u16 : 16;
    /* 0x7C */ struct Entity* parent;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ u16 parentId;
} ET_ExplosionEmitter;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s16 : 16;
    /* 0x86 */ u16 unk86;
} ET_SubweaponCard;

typedef struct {
    /* 0x78 */ s32 timer;
} ET_SpawnerTimer;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ Primitive* prim;
} ET_PrimHolder;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ s32 : 32;
    /* 0x8C */ s32 : 32;
    /* 0x90 */ u8 : 8;
    /* 0x91 */ u8 unk91;
} ET_060ECD4C;

typedef struct {
    /* 0x78 */ struct Entity* parent;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ u16 savedHitboxState;
} ET_060EEE20;

typedef struct {
    /* 0x78 */ u8 : 8;
    /* 0x79 */ u8 unk79;
} ET_060E7888;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ s32 unk88;
    /* 0x8C */ s32 : 32;
    /* 0x90 */ s32 : 32;
    /* 0x94 */ u16 unk94;
    /* 0x96 */ u16 : 16;
    /* 0x98 */ s32 : 32;
    /* 0x9C */ u8 unk9C;
    /* 0x9D */ u8 : 8;
    /* 0x9E */ u16 : 16;
    /* 0xA0 */ u16 : 16;
    /* 0xA2 */ u8 unkA2;
} ET_060EBB2C;

typedef struct {
    /* 0x78 */ s32 gravity;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ u8 r;
    /* 0x81 */ u8 g;
    /* 0x82 */ u8 b;
    /* 0x83 */ u8 : 8;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ s16 unk88;
} ET_GlowParticle;

typedef struct {
    /* 0x78 */ void* frames;
    /* 0x7C */ u8* animations;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ u8 unk83;
    /* 0x84 */ u8 : 8;
    /* 0x85 */ u8 : 8;
    /* 0x86 */ u8 : 8;
    /* 0x87 */ u8 : 8;
    /* 0x88 */ u8 unk88;
} ET_SpriteAnimEnemy;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ s32 : 32;
    /* 0x8C */ s32 : 32;
    /* 0x90 */ s32 : 32;
    /* 0x94 */ s32 : 32;
    /* 0x98 */ s32 : 32;
    /* 0x9C */ s32 : 32;
    /* 0xA0 */ s32 : 32;
    /* 0xA4 */ s32 : 32;
    /* 0xA8 */ s32 : 32;
    /* 0xAC */ s32 : 32;
    /* 0xB0 */ u16 itemFlagIndex;
} ET_PrizeDrop;

typedef struct {
    /* 0x78 */ s16 variant;
    /* 0x7A */ u8 : 8;
    /* 0x7B */ u8 : 8;
    /* 0x7C */ u8 padding[0x34];
    /* 0xB0 */ u16 clutBase;
} ET_Gargoyle;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s16 unk80;
    /* 0x7E */ s16 : 16;
    /* 0x80 */ u8 unk84;
    /* 0x81 */ u8 unk85;
    /* 0x82 */ u16 : 16;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ s32 : 32;
    /* 0x8C */ s32 : 32;
    /* 0x90 */ u8 index;
} ET_DestructAnimation;

typedef struct {
    /* 0x78 */ u8 digits[4];
    /* 0x7C */ s16 number;
    /* 0x7E */ s16 type;
    /* 0x80 */ s16 nDigits;
    /* 0x82 */ u16 unk86;
    /* 0x84 */ u16 unk88;
    /* 0x86 */ u16 unk8A;
    /* 0x88 */ s16 unk8C;
    /* 0x8A */ s16 unk8E;
    /* 0x8C */ s16 unk90;
    /* 0x8E */ s16 unk92;
    /* 0x90 */ s16 angleToMeter;
    /* 0x92 */ s16 distToMeter;
    /* 0x94 */ s16 unk98;
} ET_HPNumberMove;

typedef struct {
    /* 0x78 */ u8 padding[0x10];
    /* 0x88 */ struct Entity* parent;
    /* 0x8C */ u8 pad8C[0x1C];
    /* 0xA8 */ u8 anim;
    /* 0xA9 */ u8 padA9;
    /* 0xAA */ s16 equipId;
    /* 0xAC */ s16 subweaponId;
    /* 0xAE */ u8 padAE[2];
    /* 0xB0 */ void* frames;
} ET_Weapon;

typedef struct {
    /* 0x78 */ u8 padding[0x38];
    /* 0xB0 */ void* frames;
} ET_SpriteEntity;

typedef struct {
    /* 0x78 */ s16 timer;
} ET_EffectTimer;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s16 timer;
} ET_060BD150;

typedef struct {
    /* 0x78 */ s32 gravity;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ u16 : 16;
    /* 0x82 */ u8 unk82;
} ET_060DDFB0;

typedef struct {
    /* 0x78 */ Primitive* prim;
    /* 0x7C */ u8* path;
    /* 0x80 */ u32 spanX;
    /* 0x84 */ u32 spanY;
} ET_060DE40C;

typedef struct {
    /* 0x78 */ u8 pad78[0xC];
    /* 0x84 */ s16 nextSlot;
    /* 0x86 */ s16 running;
    /* 0x88 */ s16 delay;
} ET_060E9D38;

typedef struct {
    /* 0x78 */ u8 pad78[0xC];
    /* 0x84 */ s16 spawnCount;
    /* 0x86 */ u8 pad86[0x16];
    /* 0x9C */ s16 timer;
} ET_060E7ED0;

typedef struct {
    /* 0x78 */ u8 pad78[0x2A];
    /* 0xA2 */ s16 angleIndex;
} ET_060EB7EC;

typedef struct {
    /* 0x78 */ u8 pad78[0x38];
    /* 0xB0 */ s16 unkB4;
} ET_PersistentDrop;

typedef struct {
    /* 0x78 */ u8 pad78[8];
    /* 0x80 */ s16 angle;
    /* 0x82 */ u16 : 16;
    /* 0x84 */ u8 flags;
    /* 0x85 */ u8 delay;
} ET_060DEC48;

typedef struct {
    /* 0x78 */ u8 fiveFrameCounter;
    /* 0x79 */ u8 : 8;
    /* 0x7A */ u16 : 16;
    /* 0x7C */ struct Entity* parent;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ s32 : 32;
    /* 0x88 */ u16 parentId;
} ET_Entity13;

typedef struct {
    /* 0x78 */ u8 timer;
    /* 0x79 */ u8 : 8;
    /* 0x7A */ u16 : 16;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ u8 stepIndex;
} ET_060E401C;

typedef struct {
    /* 0x78 */ s32 : 32;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ s32 : 32;
    /* 0x84 */ u8 facingLatch;
} ET_060E411C;

typedef struct {
    /* 0x78 */ s16 timer;
    /* 0x7A */ s16 boolDidSound;
} ET_RicMaria;

typedef struct {
    /* 0x78 */ s16 width;
    /* 0x7A */ s16 height;
} ET_ExpandingCircle;

typedef struct {
    /* 0x78 */ s16 size;
    /* 0x7A */ s16 timer;
} ET_RicMariaPower;

typedef struct {
    /* 0x78 */ s16 unk7C;
    /* 0x7A */ s16 unk7E;
    /* 0x7C */ s16 unk80;
    /* 0x7E */ s16 unk82;
} ET_80162870;

typedef struct {
    /* 0x78 */ s16 unk7C;
    /* 0x7A */ u8 pad7A[0xE];
    /* 0x88 */ struct Entity* parent;
    /* 0x8C */ u8 pad8C[0x20];
    /* 0xAC */ s16 subweaponId;
} ET_VibhutiCrashCloud;

typedef struct {
    /* 0x78 */ u8 pad78[0x8];
    /* 0x80 */ s32 x;
    /* 0x84 */ s32 y;
    /* 0x88 */ u16 facing;
} ET_VibhutiCrash;

typedef struct {
    /* 0x78 */ s16 timer;
    /* 0x7A */ s16 size;
} ET_stopwatchCircle;

typedef struct {
    /* 0x78 */ Primitive* primBg;
    /* 0x7C */ s32 : 32;
    /* 0x80 */ Primitive* primFade;
    /* 0x84 */ s32 unk88;
    /* 0x88 */ u16 unk88_2;
    /* 0x8A */ u16 unk8A;
} ET_WarpRoom;

typedef struct {
    /* 0x78 */ u16 angle;
    /* 0x7A */ u16 unk7E;
    /* 0x7C */ u16 unk80;
    /* 0x80 */ s16 unk82;
} ET_SoulStealOrb;

typedef struct {
    /* 0x78 */ s16 : 16;
    /* 0x7A */ s16 : 16;
    /* 0x7C */ s16 : 16;
    /* 0x7E */ s16 : 16;
    /* 0x80 */ s16 angle;
    /* 0x82 */ s16 xOffset;
    /* 0x84 */ Primitive* unk84;
    /* 0x88 */ Primitive* unk88;
} ET_RedDoor;

typedef struct {
    /* 0x78 */ u16 unk7C;
    /* 0x7A */ u16 unk7E;
    /* 0x7C */ u16 sparkleCycle;
    /* 0x7E */ u16 sparkleAnim;
    /* 0x80 */ s16 : 16;
    /* 0x82 */ s16 : 16;
    /* 0x84 */ s16 : 16;
    /* 0x86 */ s16 : 16;
    /* 0x88 */ u16 iconSlot;
    /* 0x8A */ s16 : 16;
    /* 0x8C */ u16 floatTimer;
    /* 0x8E */ s16 : 16;
    /* 0x90 */ u32 yFloatSpeed;
    /* 0x94 */ s32 : 32;
    /* 0x98 */ s32 : 32;
    /* 0x9C */ s32 : 32;
    /* 0xA0 */ s32 : 32;
    /* 0xA4 */ u8 unkA4[4];
    /* 0xA8 */ u8 unkA8[4];
} ET_RelicOrb;

typedef struct {
    s16 x;
    s16 y;
    u16 w;
    u16 h;
} DamageDisplayRect;

typedef struct {
    /* 0x78 */ u16 nPrims;
    /* 0x7A */ u16 nDigits;
    /* 0x7C */ u8 digits[4];
    /* 0x80 */ u16 timer;
    /* 0x82 */ s16 : 16;
    /* 0x84 */ u16 unk88;
    /* 0x86 */ s16 : 16;
    /* 0x88 */ DamageDisplayRect unk88_2[4];
} ET_NumericDamage;

typedef struct {
    /* 0x78 */ u16 timer;
    /* 0x7A */ u16 size;
    /* 0x7C */ u32 speed;
    /* 0x80 */ s32 unk80[12];
} ET_BloodDroplets;

typedef union { // offset=0x78
    ET_Placeholder ILLEGAL;
    ET_AfterImage afterImage; // g_Entities[1], not entityID 1
    ET_Factory factory;
    ET_ExplosionPuffOpaque opaquePuff;
    ET_Subweapon subweapon;
    ET_EquipItemDrop equipItemDrop;
    ET_BatFamBlueTrail batFamBlueTrail;
    ET_Bat bat;
    ET_BloodyZombie bloodyZombie;
    ET_ExplosionEmitter explosionEmitter;
    ET_SubweaponCard subweaponCard;
    ET_SpriteAnimEnemy spriteAnimEnemy;
    ET_GlowParticle glowParticle;
    ET_SpawnerTimer spawnerTimer;
    ET_PrimHolder primHolder;
    ET_060ECD4C et_060ECD4C;
    ET_060EEE20 et_060EEE20;
    ET_060E7888 et_060E7888;
    ET_060EBB2C et_060EBB2C;
    ET_PrizeDrop prizeDrop;
    ET_Gargoyle gargoyle;
    ET_DestructAnimation destructAnim;
    ET_HPNumberMove hpNumMove;
    ET_Weapon weapon;
    ET_SpriteEntity spriteEntity;
    ET_RicMaria ricMaria;
    ET_ExpandingCircle circleExpand;
    ET_RicMariaPower ricMariaPower;
    ET_80162870 et_80162870;
    ET_VibhutiCrashCloud vibCrashCloud;
    ET_VibhutiCrash vibhutiCrash;
    ET_stopwatchCircle et_stopwatchCircle;
    ET_EffectTimer effectTimer;
    ET_SaveRoom save;
    struct {
        u8 pad[0x28];
        u16 unkA0;
    } whip;
    ET_060BD150 et_060BD150;
    ET_060DDFB0 et_060DDFB0;
    ET_060DE40C et_060DE40C;
    ET_PersistentDrop persistentDrop;
    ET_060DEC48 et_060DEC48;
    ET_060E7ED0 et_060E7ED0;
    ET_060E9D38 et_060E9D38;
    ET_060EB7EC et_060EB7EC;
    ET_Entity13 ent13;
    ET_060E401C et_060E401C;
    ET_060E411C et_060E411C;
    ET_WarpRoom warpRoom;
    ET_SoulStealOrb soulStealOrb;
    ET_RedDoor redDoor;
    ET_RelicOrb relicOrb;
    ET_NumericDamage ndmg;
    ET_BloodDroplets bloodDroplets;
} Ext;

// Flags for entity->drawFlags
typedef enum {
    ENTITY_DEFAULT = 0x00, // use plain rendering, fastest drawing method
    ENTITY_SCALEX = 0x01,  // use entity->scaleX
    ENTITY_SCALEY = 0x02,  // use entity->scaleY
    ENTITY_ROTATE = 0x04,  // use entity->rotate
    ENTITY_OPACITY = 0x08, // use entity->opacity, enable texture shading
    ENTITY_MASK_R = 0x10,  // set red to 128, must set ENTITY_OPACITY
    ENTITY_MASK_G = 0x20,  // set green to 128, must set ENTITY_OPACITY
    ENTITY_MASK_B = 0x40,  // set blue to 128, must set ENTITY_OPACITY
    ENTITY_BLINK = 0x80,   // disable rendering on even/odd g_Timer
} EntityDrawFlags;

typedef struct Entity {
    /* 0x00 */ struct SpriteObject* unk0;
    /* 0x04 */ SotnFixed32 posX;
    /* 0x08 */ SotnFixed32 posY;
    /* 0x0c */ s32 velocityX;
    /* 0x10 */ s32 velocityY;
    /* 0x14 */ s16 hitboxOffX;
    /* 0x16 */ s16 hitboxOffY;
    /* 0x18 */ u16 facingLeft;
    /* 0x1A */ u16 palette;
    /* 0x1C */ u8 blendMode;
    /* 0x1D */ u8 drawFlags; // refer to enum EntityDrawFlags
    /* 0x1E */ s16 rotate;   // 0x1000: 360 degrees, enabled with ENTITY_ROTATE
    /* 0x20 */ s16 scaleX;   // 0x100: 1.0, enabled with ENTITY_SCALEX
    /* 0x22 */ s16 scaleY;   // 0x100: 1.0, enabled with ENTITY_SCALEY
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ PfnEntityUpdate pfnUpdate;
    /* 0x2c */ u16 step;
    /* 0x2e */ u16 step_s;
    /* 0x30 */ u16 params;
    /* 0x32 */ u16 entityRoomIndex;
    /* 0x34 */ u32 flags;
    /* 0x38 */ u16 enemyId;
    /* 0x3A */ u16 hitboxState; // hitbox state
    /* 0x3C */ s16 hitPoints;
    /* 0x3E */ s16 attack;
    /* 0x40 */ s16 attackElement;
    /* 0x42 */ u16 hitParams;
    /* 0x44 */ u8 hitboxWidth;
    /* 0x45 */ u8 hitboxHeight;
    /* 0x46 */ u8 hitFlags; // 1 = took hit
    /* 0x47 */ u8 nFramesInvincibility;
    /* 0x48 */ AnimationFrame* anim;
    /* 0x4c */ u16 pose;
    /* 0x4e */ s16 poseTimer;
    /* 0x50 */ s16 animSet;
    /* 0x52 */ s16 animCurFrame;
    /* 0x54 */ s16 stunFrames;
    /* 0x56 */ s16 unk56;
    /* 0x58 */ struct Entity* parent;
    /* 0x5C */ struct Entity* nextPart;
    /* 0x60 */ s16 primIndex;
    /* 0x62 */ u16 zPriority;
    /* 0x64 */ u16 unk68;
    /* 0x66 */ u16 hitEffect;
    /* 0x68 */ u8 opacity;
    /* 0x69 */ u8 unk6D[11];
    /* 0x74 */ u16 entityId;
    /* 0x76 */ char pad_76[0x2];
    /* 0x78 */ Ext ext;
    // entity that last hit this one
    /* 0xB4 */ struct Entity* unkB4;
} Entity; // size = 0xB8

typedef struct SpritePart {
    /* 0x00 */ u16 attributes;
    /* 0x02 */ s16 offsetX;
    /* 0x04 */ s16 offsetY;
    /* 0x06 */ u16 imageIndex;
    /* 0x08 */ s16 rotate;
    /* 0x0A */ u8 scaleX;
    /* 0x0B */ u8 scaleY;
    /* 0x0C */ struct SpritePart* next;
} SpritePart; /* size = 0x10 */

typedef struct SpriteObject {
    /* 0x00 */ u16 flags;
    /* 0x02 */ u16 slotAndStreamId; /* high byte: permanent pool slot, baked in
                                     * by func_0600B254 as (i << 8) and
                                     * preserved (low byte cleared) on each
                                     * alloc by AllocSpriteObject.
                                     * low 7 bits: streamed-frame id, set by
                                     * func_0600AFA8 from commandFlags & 0x7F */
    /* 0x04 */ u16 charBase;
    /* 0x06 */ u16 clutBase;
    /* 0x08 */ s16 rotate;
    /* 0x0A */ u8 scaleX;
    /* 0x0B */ u8 scaleY;
    /* 0x0C */ u8 unk0C;
    /* 0x0D */ u8 unk0D;
    /* 0x0E */ u16 zPriority;
    /* 0x10 */ u16 subPixelX;
    /* 0x12 */ u16 subPixelY;
    /* 0x14 */ s32 posX;
    /* 0x18 */ s32 posY;
    /* 0x1C */ SaturnSpriteImage* images;
    /* 0x20 */ SpritePart* parts;
    /* 0x24 */ struct SpriteObject* next;
} SpriteObject; /* size = 0x28 */

SpriteObject* CreateSpriteObject(
    u16 charBase, u16 clutBase, SaturnSpriteImage* images, s32 maxParts);
#ifdef SATZ
#define BSS
#else
#define BSS __attribute__((section(".bss")))
#endif

#define SPRITE_OBJECT_MAX 256 /* 0x100 */
#define SPRITE_PART_MAX 640   /* 0x280 */

typedef struct {
    /* 060645A8 */ Entity* (*CreateEntFactoryFromEntity)(
        Entity* self, u32 flags, s32 arg2);
} GameApi;

extern void (*func_06064580)();
extern void (*func_06064584)();
extern void (*func_06064588)();
extern void (*func_0606458C)();
extern void (*func_06064590)();
extern void (*func_06064594)();
extern void (*func_06064598)();
extern void (*func_060645A0)();
extern void (*func_060645A4)();
extern void (*func_060645B0)();
extern void (*func_060645B4)();
extern void (*func_060645BC)();
extern void (*func_060645C0)();
extern void (*func_060645C4)();
extern void (*func_060645CC)();
extern void (*func_8010E168)(s32, s32);
extern s32 (*func_060645DC)();
extern void (*func_060645E0)();
extern void (*func_060645E8)();
extern void (*func_060645F0)();
extern void (*func_060645FC)();
extern void (*func_06064600)();
extern void (*func_06064604)();
extern void (*func_06064608)();
extern void (*func_0606460C)();
extern void (*func_06064610)(s32);
extern void (*func_06064614)();
extern void (*func_06064618)();
extern void (*func_0606461C)(s32);
extern void (*func_06064620)();
extern void (*func_06064624)(s32);
extern void (*func_06064628)(s32);
extern void (*func_0606462C)();
extern void (*func_06064630)();
extern void (*GetPlayerSensor)(Collider* col);
extern void (*func_06064638)();
extern void (*func_0606463C)();
extern void (*func_06064640)(s32);
extern void (*func_06064644)();
extern void (*func_0606464C)();
extern void (*func_06064658)(s32);
extern void (*func_0606465C)();
extern void (*func_06064660)();
extern void (*func_06064664)();
extern void (*func_06064674)();
extern void (*func_06064678)();
extern void (*func_0606467C)();
extern void (*func_06064680)();
extern void (*func_06064684)();
extern void (*func_06064688)();
extern void (*func_0606468C)();
extern s32 (*func_06064690)();
extern void (*func_060CF01C)();

typedef struct {
    // Either a legacy SpriteParts table or a Saturn sprite-resource descriptor.
    void* spriteBank;
    PfnEntityUpdate func;
} EntityEntry;

typedef struct {
    s32 level;
    s32 exp;
    s32 unk8; // Possibly the number of times loaded
} FamiliarStats;

// offsets are not the same as psx
typedef struct {
    u8 relics[32];
    char pad[2];
    u8 spells[8];
    u8 equipHandCount[176];
    u8 equipBodyCount[92];
    u8 equipHandOrder[176];
    u8 equipBodyOrder[92];
    u8 saveName[8];
    u32 spellsLearnt;
    s32 hp;
    s32 hpMax;
    s32 hearts;
    s32 heartsMax;
    s32 mp;
    s32 mpMax;
    s32 statsBase[4];
    s32 statsEquip[4];
    s32 statsTotal[4];
    s32 level;
    u32 exp;
    s32 gold;
    s32 killCount;
    u32 D_80097BF8;
    u32 subWeapon;
    u32 equipment[8];
    u32 attackHands[2];
    s32 defenseEquip;
    u16 elementsWeakTo;
    u16 elementsResist;
    u16 elementsImmune;
    u16 elementsAbsorb;
    s32 timerHours;
    s32 timerMinutes;
    s32 timerSeconds;
    s32 timerFrames;
    u32 D_80097C40;
    FamiliarStats statsFamiliars[7];
} PlayerStatus;

typedef struct {
    /* 0x00 */ s16 attack;
    /* 0x02 */ s16 heartCost;
    /* 0x04 */ u16 attackElement;
    /* 0x06 */ u8 chainLimit; // how many instances of subwpn can coexist
    /* 0x07 */ u8 nFramesInvincibility;
    /* 0x08 */ u16 stunFrames;
    /* 0x0A */ u8 anim;
    /* 0x0B */ u8 blueprintNum; // Blueprint for entity factory spawning subwpn
    /* 0x0C */ u16 hitboxState;
    /* 0x0E */ u16 hitEffect;
    /* 0x10 */ u8 crashId; // the ID for the crash version of this subweapon
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u16 entityRoomIndex;
} SubweaponDef; /* size=0x14 */

typedef struct {
    /* 0x00 */ const char* name;
    /* 0x04 */ const char* description;
    /* 0x08 */ s16 attack;
    /* 0x0A */ s16 defense;
    /* 0x0C */ u16 element;
    /* 0x0E */ u8 itemCategory;
    /* 0x0F */ u8 weaponId;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 playerAnim;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 lockDuration;
    /* 0x16 */ u8 chainLimit;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 specialMove;
    /* 0x19 */ u8 isConsumable;
    /* 0x1A */ u8 enemyInvincibilityFrames;
    /* 0x1B */ u8 unk1B;
    /* 0x1C */ u32 comboSub;
    /* 0x20 */ u32 comboMain;
    /* 0x24 */ u16 mpUsage;
    /* 0x26 */ u16 stunFrames;
    /* 0x28 */ u16 hitType;
    /* 0x2A */ u16 hitEffect;
    /* 0x2C */ u16 icon;
    /* 0x2E */ u16 palette;
    /* 0x30 */ u16 criticalRate;
    /* 0x32 */ u16 unk32;
} Equipment; /* size=0x34 */

// Defines armor, cloak and rings
typedef struct {
    /* 0x00 */ const char* name;
    /* 0x04 */ const char* description;
    /* 0x08 */ s16 attBonus;
    /* 0x0A */ s16 defBonus;
    /* 0x0C */ u8 statsBonus[4];
    /* 0x10 */ u16 weakToElements;
    /* 0x12 */ u16 resistElements;
    /* 0x14 */ u16 immuneElements;
    /* 0x16 */ u16 absorbElements;
    /* 0x18 */ u16 icon;
    /* 0x1A */ u16 palette;
    /* 0x1C */ u16 equipType;
    /* 0x1E */ u16 unk1E;
} Accessory; /* size=0x20 */

typedef struct {
    /* 0x00 */ const char* name;
    /* 0x04 */ const char* combo;
    /* 0x08 */ const char* description;
    /* 0x0C */ s8 mpUsage;
    /* 0x0D */ s8 nFramesInvincibility;
    /* 0x0E */ s16 stunFrames;
    /* 0x10 */ s16 hitboxState;
    /* 0x12 */ s16 hitEffect;
    /* 0x14 */ s16 entityRoomIndex;
    /* 0x16 */ u16 attackElement;
    /* 0x18 */ s16 attack;
    /* 0x1A */ u16 unk1A;
} SpellDef; /* size=0x1C */

typedef struct {
    /* 0x00 */ const char* name;
    /* 0x04 */ s16 hitPoints;
    /* 0x06 */ u16 attack;
    /* 0x08 */ u16 attackElement;
    /* 0x0A */ s16 defense;
    /* 0x0C */ u16 hitboxState;
    /* 0x0E */ u16 weaknesses;
    /* 0x10 */ u16 strengths;
    /* 0x12 */ u16 immunes;
    /* 0x14 */ u16 absorbs;
    /* 0x16 */ u16 level;
    /* 0x18 */ u16 exp;
    /* 0x1A */ s16 rareItemId;
    /* 0x1C */ s16 uncommonItemId;
    /* 0x1E */ u16 rareItemDropRate;
    /* 0x20 */ u16 uncommonItemDropRate;
    /* 0x22 */ u8 hitboxWidth;
    /* 0x23 */ u8 hitboxHeight;
    /* 0x24 */ s32 flags;
} EnemyDef; /* size=0x28 */

typedef enum {
    GRAB_REACTION_NORMAL,
    GRAB_REACTION_STONE = 2,
} GrabReactionEffect; // these depend to the playable character

typedef enum {
    GRAB_NONE,
    GRAB_START,   // enemy requests to grab the player
    GRAB_HELD,    // player is held by the enemy
    GRAB_DAMAGE,  // set to deal damage while player is grabbed
    GRAB_RELEASE, // enemy releases the player with optional damage
} GrabState;

typedef enum {
    SUBWPN_NONE,
    SUBWPN_DAGGER,
    SUBWPN_AXE,
    SUBWPN_HOLYWATER,
    SUBWPN_CROSS,
    SUBWPN_BIBLE,
    SUBWPN_STOPWATCH,
    SUBWPN_REBNDSTONE,
    SUBWPN_VIBHUTI,
    SUBWPN_AGUNEA
} SubWpnID;

// Flags for g_Player.vram_flag
// 0x01: touching the ground
// 0x02: touching the ceiling
// 0x04: touching the right wall
// 0x08: touching the left wall
// 0x20: in-air or near the edge
// 0x0800: touching the ceiling slope
// 0x1000: touching a slightly ascending or descending slope
// 0x4000: touching a raising slope
// 0x8000: touching any slope
typedef enum {
    TOUCHING_GROUND = 1 << 0,
    TOUCHING_CEILING = 1 << 1,
    TOUCHING_R_WALL = 1 << 2,
    TOUCHING_L_WALL = 1 << 3,
    VRAM_FLAG_UNK10 = 1 << 4,
    IN_AIR_OR_EDGE = 1 << 5,
    VRAM_FLAG_UNK40 = 1 << 6,
    VRAM_FLAG_UNK80 = 1 << 7,
    VRAM_FLAG_UNK100 = 1 << 8,
    VRAM_FLAG_UNK200 = 1 << 9,
    VRAM_FLAG_UNK400 = 1 << 10,
    TOUCHING_CEILING_SLOPE = 1 << 11,
    TOUCHING_SLIGHT_SLOPE = 1 << 12,
    VRAM_FLAG_UNK2000 = 1 << 13,
    TOUCHING_RAISING_SLOPE = 1 << 14,
    TOUCHING_ANY_SLOPE = 1 << 15
} PlayerVramFlag;

typedef struct {
    /* 0x000 */ Collider colFloor[4];
    /* 0x090 */ Collider colCeiling[4];
    /* 0x120 */ Collider colWall[14];
    /* 0x318 */ s32 unk318;
    char pad31C[4];
    u16 unk320;
    u16 unk322;
    char pad324[4];
    /* 0x328 */ s32 anim; // index into the character's animation table
    /* 0x32C */ s32 unk32C[12];
    /* 0x35C */ u16 poseTimer;
    /* 0x35E */ u16 pose;
    /* 0x360 */ AnimationFrame* animFrames;
    char pad364[0x30];
    /* 0x394 */ u8 unk394;
    /* 0x395 */ u8 unk395;
    /* 0x396 */ u16 unk396;
    /* 0x398 */ u8 unk398;
    /* 0x399 */ u8 unk399;
    /* 0x39A */ u8 unk39A;
    /* 0x39B */ u8 unk39B;
    /* 0x39C */ u8 unk39C;
    /* 0x39D */ u8 unk39D;
    /* 0x39E */ s8 unk39E;
    char pad39F[9];
    /* 0x3A8 */ u8 unk3A8;
    char pad3A9[7];
    /* 0x3B0 */ u32 padPressed;
    /* 0x3B4 */ u32 padTapped;
    /* 0x3B8 */ u32 padHeld;
    /* 0x3BC */ u32 padSim;
    /* 0x3C0 */ u32 D_80072EF8;
    /* 0x3C4 */ s32 demo_timer;
    /* 0x3C8 */ s16 timers[18]; // the array is bigger than PSX
    /* 0x3EC */ s32 vram_flag;
    /* 0x3F0 */ s32 unk04; // copy of the previous field
    /* 0x3F4 */ s32 unk08;
    /* 0x3F8 */ u32 status;
    /* 0x3FC */ u32 unk3FC;
    /* 0x400 */ u32 unk14;
    /* 0x404 */ s32 unk18;
    /* 0x408 */ s32 warp_flag;
    /* 0x40C */ s32 unk20;
    /* 0x410 */ u32 unk24;
    char pad414[0x18];
    /* 0x42C */ u16 damagePalette;
    /* 0x42E */ u16 high_jump_timer;
    /* 0x430 */ u16 unk44;
    /* 0x432 */ u16 unk46;
    /* 0x434 */ u16 unk48;
    /* 0x436 */ u16 unk4A;
    /* 0x438 */ u16 unk4C;
    /* 0x43A */ u16 unk4E;
    /* 0x43C */ u16 prev_step;
    /* 0x43E */ u16 prev_step_s;
    /* 0x440 */ u16 unk54;
    /* 0x442 */ u16 healKind;   // 0 = none, 1 = potion, 2 = high potion
    /* 0x444 */ u16 healAmount; // hit points restored by func_060B0638
    /* 0x446 */ u16 damageTaken;
    /* 0x448 */ u16 unk5C;
    /* 0x44A */ u16 unk5E;
    /* 0x44C */ u16 grabState;          // see GrabState
    /* 0x44E */ u16 grabReactionEffect; // see GrabReactionEffect
    /* 0x450 */ u16 grabDamage;
    /* 0x452 */ s16 unk452;
    u16 unk454;
    char pad456[2];
    /* 0x458 */ u16 unk6C;
    /* 0x45A */ u16 unk6E;
    /* 0x45C */ u16 unk70;
    /* 0x45E */ u16 unk72;
    /* 0x460 */ u32 unk74;
    /* 0x464 */ u16 unk78;
    /* 0x466 */ u16 runDisable;
    /* 0x468 */ u16 unk7C;
    /* 0x46A */ u16 unk7E;
} PlayerState;

typedef struct {
    s32 primIndex;
    s32 D_800973FC;
    s32 pauseEnemies;
    s32 : 32;
    s32 g_zEntityCenter;
    s32 unk14;
    s32 BottomCornerTextTimer;
    s32 BottomCornerTextPrims;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u32 D_80097428[8];
    s32 D_80097448;
    s32 D_8009744C;
    s32 D_80097450;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    s32 : 32;
    SotnFixed32 shoveX;
    SotnFixed32 shoveY;
} unkGraphicsStruct;

typedef struct {
    const char* name;
    const char* description;
    u16 icon;
    u16 palette;
    s32 unk0C;
} RelicDesc;

typedef struct {
    /* 0x000 */ s32 buttonConfig[8];
    /* 0x020 */ u16 buttonMask[8];
    /* 0x030 */ s32 timeAttackRecords[32];
    /* 0x0B0 */ s32 cloakColors[6];
    /* 0x0C8 */ s32 windowColors[3];
    /* 0x0D4 */ s32 equipOrderTypes[11];
    /* 0x100 */ s32 isCloakLiningReversed;
    /* 0x104 */ s32 isSoundMono;
    /* 0x108 */ s32 D_8003CB00;
    /* 0x10C */ s32 D_8003CB04;
} GameSettings; /* size=0x110 */

typedef struct {
    u16 flags;
    u16 unk2;
    u16 unk4;
    s16 zPriority;
} FgLayer;

typedef struct {
    /* 0x00 */ s32 cursorMain;
    /* 0x04 */ s32 cursorRelic;
    /* 0x08 */ s32 cursorEquip;
    /* 0x0C */ s32 cursorHandEquipType;
    /* 0x10 */ s32 cursorEquipType[4];
    /* 0x20 */ s32 scrollEquipType[5];
    /* 0x34 */ s32 cursorSpells;
    /* 0x38 */ s32 cursorSettings;
    /* 0x3C */ s32 cursorCloak;
    /* 0x40 */ s32 cursorButtons;
    /* 0x44 */ s32 cursorWindowColors;
    /* 0x48 */ s32 cursorTimeAttack;
} MenuNavigation; /* size=0x4C */

typedef struct {
    s32 displayHP;
    s32 primIndex1;
    s32 primIndex2;
    s32 unk0C;
    u32 unk10;
    s32 unk14;
    u32 unk18;
    u32 unk1C;
    u32 unk20;
    u32 unk24;
    s32 unk28;
    s32 g_HealingMailTimer;
} PlayerHud;

typedef struct {
    /* 0x0 */ u16 pressed;
    /* 0x2 */ u16 tapped;
    /* 0x4 */ u16 previous;
    /* 0x6 */ u16 repeat;
} Pad; // size = 0x8

typedef struct {
    /* 0x00 */ SotnFixed32 scrollX;
    /* 0x04 */ SotnFixed32 scrollY;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 hSize;
    /* 0x10 */ s32 vSize;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 left;
    /* 0x1C */ s32 top;
    /* 0x20 */ s32 right;
    /* 0x24 */ s32 bottom;
    /* 0x28 */ s32 x;
    /* 0x2C */ s32 y;
    /* 0x30 */ s32 width;
    /* 0x34 */ s32 height;
} Tilemap;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 g_ScrollDeltaX;
    s32 unk18;
    s32 g_ScrollDeltaY;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
    s32 unk3C;
    s32 unk40;
} UNK_0605c680;

typedef struct {
    /* 0x0 */ u16 posX;
    /* 0x2 */ u16 posY;
    /* 0x4 */ u16 entityId;
    /* 0x6 */ u16 entityRoomIndex;
    /* 0x8 */ u16 params;
} LayoutEntity; // size = 0xA

typedef struct ServantEvent {
    /* 0x00 */ struct ServantEvent* next; // next event in the queue
    /* 0x04 */ u32 timer;     // internal timer from 'delay' to the activation 0
    /* 0x08 */ s32 servantId; // the familiar ID that can trigger the event
    /* 0x0C */ s32 roomX;     // only activate in the specified room coords...
    /* 0x10 */ s32 roomY;     // ... where on X negative is the inverted castle
    /* 0x14 */ s32 cameraX;   // only activate on the camera coordinate...
    /* 0x18 */ s32 cameraY;   // ...within the room
    /* 0x1C */ s32 condition; // condition for the event
    /* 0x20 */ u32 delay;     // after how many frames the event is triggered
    /* 0x24 */ s32 entityId;  // ID of the entity to spawn
    /* 0x28 */ s32 params;    // parameters of the entity to spawn
    /* 0x2C */ u32 unk2C;
} ServantEvent;

typedef struct {
    u16 stageID;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    s32 unkC;
    s32 unk10;
} Unk0605D750;

typedef struct {
    u16 unk0;
    u16 unk2;
    s32 : 32;
    u32 unk8;
} Unk0605D770;

typedef struct {
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
} Point16; // size = 0x4

extern u8 DAT_002B2000[];
#define CASTLE_MAP_BITMAP DAT_002B2000
#define CASTLE_MAP_BITMAP_PITCH 0xA0
#define CASTLE_MAP_BITMAP_SIZE 0x9600
#define CASTLE_MAP_CELL_WIDTH 0x0A

typedef struct {
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
} Point32; // size = 0x8

typedef struct {
    /* 0x0 */ u8 tileLayoutId;
    /* 0x1 */ u8 tilesetId;
    /* 0x2 */ u8 objGfxId;
    /* 0x3 */ u8 objLayoutId;
} RoomLoadDef; // size = 0x4

typedef struct {
    RoomLoadDef* def;
    Point32 pos;
} RoomLoadDefHolder;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u32 unk8;
} Unk0605cd70;

typedef struct {
    const char* prg;
    const char* chr;
    const char* map;
    u32 unkC;
    u32 unk10;
    u8 unk14;
} SaturnStageFileRecord;

typedef struct {
    u16 x;
    u16 y;
    u16 roomId;
    u16 reloadStageId;
    u16 stageId;
} RoomTeleport;

typedef struct {
    s32 x;
    s32 y;
    s32 stageId;
    s32 eventId;
    s32 castleFlag;
} RoomBossTeleport;

typedef struct {
    s32 unk0;
    s8 unk4;
    s8 unk5;
    s8 : 8;
    s8 : 8;
    s32 unk8;
    s32 unkC;
    PlayerStatus unk10;
    MenuNavigation unk35C;
    GameSettings unk3A8;
    Unk0605D750 unk4B8;
    Tilemap unk4CC;
    FgLayer unk504;
    u8 unk50C[0x300];
    u8 unk80C[0x800];
    s32 unk100C;
    s32 unk1010;
    s32 unk1014;
    s32 unk1018;
    s32 unk101C;
    s32 unk1020;
    s8 unk1024[0x100];
} UNK_060485C0; // size: 0x1124

typedef enum {
    PLAYER_CHARACTER,
    E_AFTERIMAGE_1,
    E_AFTERIMAGE_2,
    E_AFTERIMAGE_3,
    UNK_ENTITY_4,
    UNK_ENTITY_5,
    UNK_ENTITY_6,
    UNK_ENTITY_7,
    UNK_ENTITY_8,
    E_WEAPON = 0x10,
    UNK_ENTITY_13 = 0x13,
    UNK_ENTITY_17 = 0x17,
    UNK_ENTITY_18 = 0x18,
    UNK_ENTITY_1F = 0x1F,
    UNK_ENTITY_20 = 0x20,
    UNK_ENTITY_29 = 0x29,
    UNK_ENTITY_51 = 0x51,
    UNK_ENTITY_100 = 0x100
} EntityTypes;

typedef enum EquipKind {
    EQUIP_HAND,
    EQUIP_HEAD,
    EQUIP_ARMOR,
    EQUIP_CAPE,
    EQUIP_ACCESSORY,
    NUM_EQUIP_KINDS,
} EquipKind;

typedef enum {
    ITEM_S_SWORD,
    ITEM_SWORD,
    ITEM_THROW_1,
    ITEM_FIST,
    ITEM_CLUB,
    ITEM_TWOHAND,
    ITEM_FOOD,
    ITEM_BOMB,
    ITEM_THROW_2,
    ITEM_SHIELD,
    ITEM_MEDICINE
} ItemCategory;

typedef enum {
    SPELL_DARK_METAMORPHOSIS,
    SPELL_SUMMON_SPIRIT,
    SPELL_HELLFIRE,
    SPELL_TETRA_SPIRIT,
    SPELL_WOLF_CHARGE,
    SPELL_SOUL_STEAL,
    SPELL_WING_SMASH,
    SPELL_SWORD_BROTHERS,
    NUM_SPELLS,
} SpellIds;

typedef enum {
    EFFECT_NONE = 0,
    EFFECT_SOLID = 1 << 0,
    EFFECT_SIDE = 1 << 1,
    EFFECT_SINK = 1 << 2,
    EFFECT_WATER = 1 << 3,
    EFFECT_MIST_ONLY = 1 << 4,
    EFFECT_HURT = 1 << 5,
    // Used when you jump from below to a platform. You can drop below.
    EFFECT_SOLID_FROM_ABOVE = 1 << 6,
    // Doesn't collide when falling on it but you cannot go back up.
    EFFECT_SOLID_FROM_BELOW = 1 << 7,
    EFFECT_UNK_0100 = 1 << 8,
    EFFECT_UNK_0200 = 1 << 9,
    EFFECT_UNK_0400 = 1 << 10,
    EFFECT_UNK_0800 = 1 << 11,
    EFFECT_UNK_1000 = 1 << 12,
    EFFECT_UNK_2000 = 1 << 13,
    EFFECT_UNK_4000 = 1 << 14,
    EFFECT_UNK_8000 = 1 << 15,

    // Aggregate helpers below:
    EFFECT_BLOCK = EFFECT_SOLID | EFFECT_SIDE,
    EFFECT_NOTHROUGH = EFFECT_SOLID | EFFECT_SINK,
    EFFECT_NOTHROUGH_PLUS = EFFECT_BLOCK | EFFECT_SINK,
    // Should be renamed once we know what 8000 and 4000 are
    EFFECT_UNK_C000 = EFFECT_UNK_8000 | EFFECT_UNK_4000
} ColliderEffectFlags;

// document g_Player.status
typedef enum {
    PLAYER_STATUS_BAT_FORM = 0x1,
    PLAYER_STATUS_MIST_FORM = 0x2,
    PLAYER_STATUS_WOLF_FORM = 0x4,
    PLAYER_STATUS_TRANSFORM =
        (PLAYER_STATUS_BAT_FORM | PLAYER_STATUS_MIST_FORM |
         PLAYER_STATUS_WOLF_FORM),
    PLAYER_STATUS_UNK8 = 0x8,
    PLAYER_STATUS_UNK10 = 0x10,
    PLAYER_STATUS_CROUCH = 0x20,
    PLAYER_STATUS_UNK40 = 0x40,
    PLAYER_STATUS_STONE = 0x80,
    PLAYER_STATUS_INVINCIBLE = 0x100,
    PLAYER_STATUS_UNK200 = 0x200,
    PLAYER_STATUS_UNK400 = 0x400,
    PLAYER_STATUS_SUBWPN = 0x800, // possibly thrown subweapon?
    PLAYER_STATUS_SPELLCAST = 0x1000,
    PLAYER_STATUS_UNK2000 = 0x2000,
    PLAYER_STATUS_POISON = 0x4000,
    PLAYER_STATUS_CURSE = 0x8000,
    PLAYER_STATUS_UNK10000 = 0x10000, // possibly freezing?
    PLAYER_STATUS_UNK20000 = 0x20000,
    PLAYER_STATUS_DEAD = 0x40000, // possibly just "dead"
    PLAYER_STATUS_UNK80000 = 0x80000,
    PLAYER_STATUS_UNK100000 = 0x100000,
    PLAYER_STATUS_UNK200000 = 0x200000,
    PLAYER_STATUS_UNK400000 = 0x400000,
    PLAYER_STATUS_UNK800000 = 0x800000,
    PLAYER_STATUS_AXEARMOR = 0x1000000,
    PLAYER_STATUS_ABSORB_BLOOD = 0x2000000,
    PLAYER_STATUS_UNK4000000 = 0x4000000,
    NO_AFTERIMAGE = 0x8000000,
    PLAYER_STATUS_UNK10000000 = 0x10000000,
    PLAYER_STATUS_UNK20000000 = 0x20000000,
    PLAYER_STATUS_UNK40000000 = 0x40000000,
    PLAYER_STATUS_UNK80000000 = 0x80000000, // exclusive to Maria
} PlayerStateStatus;

typedef enum Elements {
    ELEMENT_NONE = 0,
    ELEMENT_UNK_1 = 0x1,
    ELEMENT_UNK_2 = 0x2,
    ELEMENT_UNK_4 = 0x4,
    ELEMENT_UNK_8 = 0x8,
    ELEMENT_UNK_10 = 0x10, // Possibly unresistable, used by e_spikes
    ELEMENT_HIT = 0x20,
    ELEMENT_CUT = 0x40,
    ELEMENT_POISON = 0x80,
    ELEMENT_CURSE = 0x100,
    ELEMENT_STONE = 0x200,
    ELEMENT_WATER = 0x400,
    ELEMENT_DARK = 0x800,
    ELEMENT_HOLY = 0x1000,
    ELEMENT_ICE = 0x2000,
    ELEMENT_THUNDER = 0x4000,
    ELEMENT_FIRE = 0x8000,
    ELEMENT_ALL = ELEMENT_FIRE | ELEMENT_THUNDER | ELEMENT_ICE | ELEMENT_HOLY |
                  ELEMENT_DARK | ELEMENT_WATER | ELEMENT_STONE | ELEMENT_CURSE |
                  ELEMENT_POISON | ELEMENT_CUT | ELEMENT_HIT,
    ELEMENT_UNK_10000 = 0x10000,
} Elements;

u32 SquareRoot0(s32);
s32 func_800F4D38(s32, s32);

// Not 100% sure about address, gcc seems to added the offset within
// the struct to the base address

extern Entity g_Entities[TOTAL_ENTITY_COUNT]; // 0x060997F8
// One entry of the VRAM transfer queue at DAT_0605DB60.
typedef struct {
    /* 0x00 */ void* unk0;
    /* 0x04 */ void* unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Unk0605DB60; /* size = 0x10 */

extern u16 DAT_0605AEC0[][2];

#define NUM_HORIZONTAL_SENSORS 4
#define NUM_VERTICAL_SENSORS 7

#define RELIC_CUBE_OF_ZOE 10

enum RicSubweapons {
    PL_W_NONE,
    PL_W_DAGGER,
    PL_W_AXE,
    PL_W_HOLYWATER,
    PL_W_CROSS,
    PL_W_BIBLE,
    PL_W_STOPWATCH,
    PL_W_REBNDSTONE,
    PL_W_VIBHUTI,
    PL_W_AGUNEA,
    PL_W_10,
    PL_W_HOLYWATER_FLAMES,
    PL_W_CRASH_CROSS,
    PL_W_CRASH_CROSS_BEAM,
    PL_W_WHIP,
    PL_W_FLAMEWHIP,
    PL_W_HYDROSTORM,
    PL_W_BIBLE_BEAM,
    PL_W_KICK,
    PL_W_19,
    PL_W_20,
    PL_W_21,
    PL_W_HIGHJUMP,
    PL_W_23,
    PL_W_CRASH_VIBHUTI,
    PL_W_CRASH_REBOUND_STONE,
    PL_W_CRASH_AGUNEA,
    PL_W_27,
    PL_W_28,
    PL_W_CRASH_REBOUND_EXPLOSION,
    PL_W_30,
    NUM_WEAPONS,
};

typedef enum {
    DRAW_DEFAULT = 0x00,
    DRAW_TRANSP = 0x01, // make it semi transparent
    DRAW_UNK02 = 0x02,  // unknown
    DRAW_COLORS = 0x04, // use color blending
    DRAW_HIDE = 0x08,   // do not render the primitive
    DRAW_TPAGE = 0x10,  // use custom tpage
    DRAW_TPAGE2 = 0x20, // use custom tpage
    DRAW_UNK_40 = 0x40,
    DRAW_MENU = 0x80,       // render only if D_800973EC is set
    DRAW_UNK_100 = 0x100,   // unknown
    DRAW_UNK_200 = 0x200,   // unknown
    DRAW_DITHERING = 0x400, // enable PS1 dithering via DTD flag
    DRAW_UNK_800 = 0x800,   // unknown
    DRAW_UNK_1000 = 0x1000, // unknown
    DRAW_ABSPOS = 0x2000,   // use absolute coordinates with DRAW_MENU
    DRAW_INVALID = 0xFFFF,
} DrawMode;

typedef enum {
    BLEND_NO = 0x00,      // full opaque
    BLEND_TRANSP = 0x10,  // 50% opaque, sets setSemiTrans flag to 1
    BLEND_ADD = 0x20,     // additive blending - implies BLEND_TRANSP
    BLEND_SUB = 0x40,     // subtractive blending - implies BLEND_TRANSP
    BLEND_QUARTER = 0x60, // 25% opaque - implies BLEND_TRANSP
} BlendModes;

#define PAL_UNK_FLAG 0x8000
#define PAL_FLAG(x) ((x) | PAL_UNK_FLAG)

typedef enum PaletteIndices {
    PAL_NULL = 0x0, // breakable

    // 0x100-0x1FF
    PAL_ALUCARD = 0x100,
    PAL_ALUCARD_RED_OUTLINE,
    PAL_ALUCARD_BLUE_OUTLINE_MASK, // EntityWingSmashTrail and ELEMENT_THUNDER
    PAL_ALUCARD_GRAY_OUTLINE_MASK,
    PAL_ALUCARD_WOLF,
    PAL_PLAYER_HIDDEN = 0x10D, // used during teleporting and transforming
    PAL_UNK_110 = 0x110,       // weapon
    PAL_UNK_111 = 0x111,
    PAL_UNK_117 = 0x117,
    PAL_RICHTER = 0x120,
    PAL_UNK_128 = 0x128,
    PAL_UNK_12F = 0x12F,
    PAL_UNK_138 = 0x138,
    PAL_UNK_13C = 0x13C,
    PAL_UNK_13D = 0x13D, // richter
    PAL_SERVANT = 0x140,
    PAL_RIC_WHIP = 0x140,
    PAL_UNK_143 = 0x143,
    PAL_UNK_148 = 0x148,
    PAL_UNK_149 = 0x149,
    PAL_UNK_14E = 0x14E, // richter

    // Fill colors (color 0 in palette is still used for transparent bg)
    /* 0x158 */ PAL_FILL_YELLOW = 0x158,
    /* 0x159 */ PAL_FILL_ORANGE,
    /* 0x15A */ PAL_FILL_PURPLE,
    /* 0x15B */ PAL_FILL_BLUE,
    /* 0x15C */ PAL_FILL_GREEN,
    /* 0x15D */ PAL_FILL_RED,
    /* 0x15E */ PAL_FILL_BLACK,
    /* 0x15F */ PAL_FILL_WHITE,

    // Color-cycling effects
    /* 0x160 */ PAL_CC_FIRE_EFFECT,
    /* 0x161 */ PAL_CC_STONE_EFFECT,
    /* 0x162 */ PAL_CC_MAGIC_HUD_EFFECT,
    /* 0x163 */ PAL_CC_CRITICAL_EFFECT,
    /* 0x164 */ PAL_CC_DARK_EFFECT,
    /* 0x165 */ PAL_CC_CURSE_EFFECT,
    /* 0x166 */ PAL_CC_RED_EFFECT_A,
    /* 0x167 */ PAL_CC_YELLOW_EFFECT,
    /* 0x168 */ PAL_CC_GREEN_EFFECT_A,
    /* 0x169 */ PAL_CC_BLUE_EFFECT_A,
    /* 0x16A */ PAL_CC_PURPLE_EFFECT_A,
    /* 0x16B */ PAL_CC_TURQUOISE_EFFECT,
    /* 0x16C */ PAL_CC_PURPLE_EFFECT_B,
    /* 0x16D */ PAL_CC_RED_EFFECT_B,
    /* 0x16E */ PAL_CC_GREEN_EFFECT_B,
    /* 0x16F */ PAL_CC_BLUE_EFFECT_B,
    PAL_UNK_170 = 0x170,
    PAL_UNK_190 = 0x190,
    PAL_UNK_191 = 0x191,
    PAL_UNK_194 = 0x194,
    PAL_UNK_195 = 0x195,
    PAL_UNK_196 = 0x196,
    PAL_UNK_197 = 0x197,
    PAL_UNK_198 = 0x198,
    PAL_UNK_199 = 0x199,
    PAL_UNK_19C = 0x19C,
    PAL_UNK_19D = 0x19D,
    PAL_UNK_19E = 0x19E,
    PAL_UNK_19F = 0x19F,
    PAL_UNK_1B0 = 0x1B0,
    PAL_UNK_1B1 = 0x1B1,
    PAL_UNK_1B2 = 0x1B2,
    PAL_UNK_1B3 = 0x1B3,
    PAL_UNK_1B4 = 0x1B4,
    PAL_UNK_1B5 = 0x1B5,
    PAL_UNK_1B6 = 0x1B6,
    PAL_UNK_1B7 = 0x1B7,
    PAL_UNK_1B8 = 0x1B8,
    PAL_UNK_1BA = 0x1BA,
    PAL_UNK_1A1 = 0x1A1,
    PAL_UNK_1AB = 0x1AB,
    PAL_UNK_1AE = 0x1AE,
    PAL_UNK_1AF = 0x1AF,
    PAL_UNK_1CF = 0x1CF,
    PAL_UNK_1F3 = 0x1F3,
} PaletteIndices;

#endif
