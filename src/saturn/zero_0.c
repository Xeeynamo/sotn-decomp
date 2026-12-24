// SPDX-License-Identifier: AGPL-3.0-or-later
#include "zero.h"
#include "inc_asm.h"
#include "sattypes.h"
#include "lib/sys.h"

#define _SPR2_
#include "lib/spr/spr.h"
#include "game.h"
#include "saturn_hw.h"
#include "zero/overlay.h"

FileLoadEntry DAT_06038A4C = {{"", &g_PlayerOvl, -1, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038A6C = {{"", DAT_00232000, -1, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038A8C = {{"", g_WorkBuffer.load.data, -1, 0, 2, 1}, 1, 0};

FileLoadEntry DAT_06038AAC = {
    {"WEAPON0.PRG", g_Weapon0OvlArea, 0x3000, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038ACC = {
    {"WEAPON0.CHR", g_WorkBuffer.load.data, 0x4000, 0, 2, 1}, 1, 0};

FileLoadEntry DAT_06038AEC = {
    {"WEAPON0.CHR", g_WorkBuffer.load.data, 0x4000, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038B0C = {
    {"DUMMY.DAT", &g_StageOverlayData, -1, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038B2C = {
    {"DUMMY.DAT", g_WorkBuffer.load.data, -1, 0, 2, 1}, 1, 0};

FileLoadEntry DAT_06038B4C = {{"DUMMY.DAT", DAT_00252000, -1, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038B6C = {{NULL, &g_BatServantDesc, -1, 0, -1, 0}, 0, 0};

FileLoadEntry DAT_06038B8C = {
    {NULL, g_WorkBuffer.load.data, -1, 0, 2, 1}, 1, 0};

FileLoadEntry DAT_06038BAC = {
    {NULL, g_WorkBuffer.load.data, -1, 0, -1, 0}, 0, 0};

FileLoadEntry* DAT_06038BCC[] = {
    &DAT_06038A4C, &DAT_06038A6C, &DAT_06038A8C, &DAT_06038AAC, &DAT_06038ACC,
    &DAT_06038B0C, &DAT_06038B2C, &DAT_06038B4C, &DAT_06038B6C, &DAT_06038B8C,
};

void func_06006FA8(void) {
    s32 sp0;

    switch (DAT_06038A44) {
    case -1:
        break;

    case 0:
        break;

    case 1:
        if (func_060071C8() != 0) {
            DAT_06038A44++;
        } else {
            DAT_06038A44 = 0;
        }
        break;

    case 2:
        if (func_06006A7C(&sp0) == 0) {
            DAT_06038A44++;
        }
        if (sp0 != 0) {
            if (DAT_0605AE90.unk8->unk18 == 1) {
                QueueVramTransfer(
                    &DAT_0605AE90.unk8->unk1C[DAT_0605AE90.unk4 / 4],
                    DAT_0605AE90.unk8->req.unk4, sp0);
            }
            DAT_0605AE90.unk4 += sp0;
        }
        break;

    case 3:
        if (func_06007714() == 0) {
            DAT_06038A44 = 0;
        }
        break;
    }
}

char* DAT_06038BF4[][3] = {
    {"ALUCARD.PRG", "ALUCARD.CHR", "ALC_W.CHR"},
    {"RICHTER.PRG", "RICHTER.CHR", "RIC_W.CHR"},
    {"MARIA.PRG", "MARIA.CHR", "MAR_W.CHR"},
    {"RICHTER2.PRG", "RICHTER2.CHR", "RIC_W2.CHR"},
};

char* DAT_06038C24[][2] = {
    {"T_BAT.PRG", "T_BAT.CHR"},       {"T_GHOST.PRG", "T_GHOST.CHR"},
    {"T_FAIRY.PRG", "T_FAIRY.CHR"},   {"T_DEVIL.PRG", "T_DEVIL.CHR"},
    {"T_SWORD.PRG", "T_SWORD.CHR"},   {"T_FAIRY2.PRG", "T_FAIRY2.CHR"},
    {"T_DEVIL2.PRG", "T_DEVIL2.CHR"},
};

extern char* DAT_06048178[];
extern char* DAT_06048180[];
extern char* DAT_06048188[];
extern char* DAT_06048194[];
extern char* DAT_0604819C[];
extern char* DAT_060481A4[];
extern char* DAT_060481AC[];
extern char* DAT_060481B8[];

s32 func_060071C8(void) {
    bool temp_r5;
    u8 id;
    s32 temp_r0;

    temp_r5 = false;
    switch (DAT_0605D770.unk8) {
    case 1:
        DAT_0605AE90.unk8 = DAT_06038BCC[0];
        DAT_0605AE90.unk4 = 0;
        temp_r5 = true;
        if ((DAT_0605CEAC != 0) && (g_PlayableCharacter == 1)) {
            DAT_0605AE90.unk8->req.unk0 = DAT_06038BF4[3][0];
        } else {
            DAT_0605AE90.unk8->req.unk0 = DAT_06038BF4[g_PlayableCharacter][0];
        }
        break;

    case 2:
        DAT_0605AE90.unk8 = DAT_06038BCC[1];
        DAT_0605AE90.unk4 = 0;
        if ((DAT_0605CEAC != 0) && (g_PlayableCharacter == 1)) {
            DAT_0605AE90.unk8->req.unk0 = DAT_06038BF4[3][1];
        } else {
            DAT_0605AE90.unk8->req.unk0 = DAT_06038BF4[g_PlayableCharacter][1];
        }
        DAT_06038FDC = 0;
        break;

    case 3:
        DAT_0605AE90.unk8 = DAT_06038BCC[2];
        DAT_0605AE90.unk4 = 0;
        DAT_0605AE90.unk8->unk1C = (s32*)(VRAM_ADDR + DAT_0605BEC4);
        if ((DAT_0605CEAC != 0) && (g_PlayableCharacter == 1)) {
            DAT_0605AE90.unk8->req.unk0 = DAT_06038BF4[3][2];
        } else {
            DAT_0605AE90.unk8->req.unk0 = DAT_06038BF4[g_PlayableCharacter][2];
        }
        break;

    case 4:
        id = func_060076D0(0)->weaponId;
        if (id == 0xFF) {
            func_0601AE5C(0);
            return 0;
        }
        DAT_06038AAC.req.unk0 = "WEAPON0.PRG";
        DAT_06038AAC.req.unk4 = g_Weapon0OvlArea;
        DAT_06038AAC.req.unkA = id * 6;
        DAT_0605AE90.unk8 = DAT_06038BCC[3];
        DAT_0605AE90.unk4 = 0;
        temp_r5 = true;
        break;

    case 5:
        id = func_060076D0(0)->weaponId;
        if (id == 0xFF) {
            func_0601AE5C(0);
            return 0;
        }
        DAT_06038ACC.req.unk0 = "WEAPON0.CHR";
        DAT_06038ACC.req.unkA = id * 8;
        DAT_0605AE90.unk8 = DAT_06038BCC[4];
        DAT_0605AE90.unk4 = 0;
        DAT_0605AE90.unk8->unk1C = (s32*)(VRAM_ADDR + 0x1D980);
        temp_r5 = true;
        break;

    case 6:
        id = func_060076D0(1)->weaponId;
        if (id == 0xFF) {
            func_0601AE5C(1);
            return 0;
        }
        DAT_06038AAC.req.unk0 = "WEAPON1.PRG";
        DAT_06038AAC.req.unk4 = g_Weapon1OvlArea;
        DAT_06038AAC.req.unkA = id * 6;
        DAT_0605AE90.unk8 = DAT_06038BCC[3];
        DAT_0605AE90.unk4 = 0;
        temp_r5 = true;
        break;

    case 7:
        id = func_060076D0(1)->weaponId;
        if (id == 0xFF) {
            func_0601AE5C(1);
            return 0;
        }
        DAT_06038ACC.req.unk0 = "WEAPON1.CHR";
        DAT_06038ACC.req.unkA = id * 8;
        DAT_0605AE90.unk8 = DAT_06038BCC[4];
        DAT_0605AE90.unk4 = 0;
        DAT_0605AE90.unk8->unk1C = (s32*)(VRAM_ADDR + 0x21980);
        temp_r5 = true;
        break;

    case 8:
        DAT_0605AE90.unk8 = DAT_06038BCC[5];
        DAT_0605AE90.unk8->req.unk0 =
            g_StageFileRecords[g_CurrentRoom.stageID].prg;
        DAT_0605AE90.unk4 = 0;
        temp_r5 = true;
        break;

    case 9:
        DAT_0605AE90.unk8 = DAT_06038BCC[6];
        DAT_0605AE90.unk8->req.unk0 =
            g_StageFileRecords[g_CurrentRoom.stageID].chr;
        DAT_0605AE90.unk4 = 0;
        DAT_0605AE90.unk8->unk1C = (s32*)(VRAM_ADDR + DAT_0605BEC4);
        break;

    case 10:
        DAT_0605AE90.unk8 = DAT_06038BCC[7];
        DAT_0605AE90.unk4 = 0;
        if (D_8003C730 == 0) {
            g_CurrentRoom.unk8 = 0;
            temp_r0 = g_CurrentRoom.stageID & 0xDF;
            if (temp_r0 == 9) {
                if (D_8006C374 > 0xB) {
                    g_CurrentRoom.unk8 = 1;
                }
                if ((g_CurrentRoom.stageID & 0x20) == 0) {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048188[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_060481AC[g_CurrentRoom.unk8];
                }
            } else if (temp_r0 == 6) {
                if (D_8006C374 == 6 || D_8006C374 == 0x29) {
                    g_CurrentRoom.unk8 = 1;
                }
                if (g_CurrentRoom.stageID & 0x20) {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_0604819C[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048178[g_CurrentRoom.unk8];
                }
            } else {
                if (D_8006C374 == 0xA8 || D_8006C374 == 0xA9) {
                    g_CurrentRoom.unk8 = 1;
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048180[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        g_StageFileRecords[g_CurrentRoom.stageID].map;
                }
            }
        } else {
            temp_r0 = g_CurrentRoom.stageID & 0xDF;
            if (temp_r0 == 9) {
                if ((g_CurrentRoom.stageID & 0x20) == 0) {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048188[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_060481AC[g_CurrentRoom.unk8];
                }
            } else if (temp_r0 == 6) {
                if (g_CurrentRoom.stageID & 0x20) {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_0604819C[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048178[g_CurrentRoom.unk8];
                }
            } else if (temp_r0 == 3) {
                if (g_CurrentRoom.stageID & 0x20) {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_060481B8[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048194[g_CurrentRoom.unk8];
                }
            } else {
                if (D_8006C374 == 0xA8 || D_8006C374 == 0xA9) {
                    g_CurrentRoom.unk8 = 1;
                    DAT_0605AE90.unk8->req.unk0 =
                        DAT_06048180[g_CurrentRoom.unk8];
                } else {
                    DAT_0605AE90.unk8->req.unk0 =
                        g_StageFileRecords[g_CurrentRoom.stageID].map;
                }
            }
        }
        DAT_0605AE90.unk8->req.unk4 = DAT_0605D7DC;
        break;

    case 11:
        if (g_Servant <= 0) {
            return 0;
        }
        DAT_06038B6C.req.unk0 = DAT_06038C24[g_Servant - 1][0];
        DAT_0605AE90.unk8 = DAT_06038BCC[8];
        DAT_0605AE90.unk4 = 0;
        temp_r5 = true;
        break;

    case 12:
        if (g_Servant <= 0) {
            return 0;
        }
        DAT_06038B8C.req.unk0 = DAT_06038C24[g_Servant - 1][1];
        DAT_06038B8C.unk1C = (s32*)(VRAM_ADDR + 0x25980);
        DAT_0605AE90.unk8 = DAT_06038BCC[9];
        DAT_0605AE90.unk4 = 0;
        break;

    default:
        return 0;
    }

    if (temp_r5 && (g_FileLoadEnabled == 0)) {
        DAT_06038A44++;
        return 1;
    }
    func_06006720(DAT_0605AE90.unk8, GFS_TMODE_CPU, NULL);
    if (DAT_0605D770.unk8 == 0xA) {
        DAT_0605D7DC += DAT_0605AE8C[2];
        if ((uptr)DAT_0605D7DC & 1) {
            DAT_0605D7DC++;
        }
    }
    return 1;
}

#ifdef SATZ
void sotn_satz_equip(void);
#endif

Equipment* func_060076D0(s32 arg0) {
    Equipment* ret;

#ifdef SATZ
    sotn_satz_equip();
#endif
    if (g_Status.equipment[4] == 0x19) {
        ret = &DAT_060645AC[0xDF];
    } else {
        ret = &DAT_060645AC[g_Status.equipment[arg0]];
    }
    return ret;
}

// original name: CD_READ_OUT
s32 func_06007714(void) {
    s32 ret;

    ret = 0;
    switch (DAT_0605D770.unk8) {
    case 1:
        func_0601AD14();
        break;

    case 2:
        ret = func_0600C3A8(
            (u16*)DAT_00252000, (u16*)(DAT_00252000 + 0xA000),
            (u16*)(DAT_00252000 + 0xC800), (u16*)(DAT_00252000 + 0xED80));
        break;

    case 3:
        func_0600C00C();
        break;

    case 4:
        func_0601AE2C(0);
        break;

    case 6:
        func_0601AE2C(1);
        break;

    case 5:
        if (g_FileLoadEnabled != 0) {
            func_0600C298(0);
            func_0600C0C4(0);
        }
        break;

    case 7:
        if (g_FileLoadEnabled != 0) {
            func_0600C298(1);
            func_0600C0C4(1);
        }
        break;

    case 8:
        SetStageOverlayAddress();
        break;

    case 9:
        func_0600C114();
        break;

    case 10:
        func_0601AC48();
        break;

    case 11:
        SetServantResourceList();
        break;

    case 12:
        func_0600C254();
        func_0600C0FC();
        break;
    }
    return ret;
}

void func_06007824(s32 arg0, s32 arg1) {
    if ((g_FileLoadEnabled == 0) || (arg1 > 0x3F)) {
        func_0601AE5C(arg0);
    } else {
        DAT_06038AAC.req.unkA = arg1 * 6;
        DAT_06038AEC.req.unkA = arg1 * 8;
        if (arg0 == 0) {
            DAT_06038AAC.req.unk0 = "WEAPON0.PRG";
            DAT_06038AAC.req.unk4 = g_Weapon0OvlArea;
            DAT_06038AEC.req.unk0 = "WEAPON0.CHR";
            DAT_06038AEC.req.unk4 = (void*)(VRAM_ADDR + 0x1D980);
        } else {
            DAT_06038AAC.req.unk0 = "WEAPON1.PRG";
            DAT_06038AAC.req.unk4 = g_Weapon1OvlArea;
            DAT_06038AEC.req.unk0 = "WEAPON1.CHR";
            DAT_06038AEC.req.unk4 = (void*)(VRAM_ADDR + 0x21980);
        }
        func_06006574(&DAT_06038AAC.req);
        func_0601AE2C(arg0);
        func_06006574(&DAT_06038AEC.req);
        func_0600C298(arg0);
        func_0600C0C4(arg0);
    }
}

void func_060078EC(s32 arg0) {
    if (g_FileLoadEnabled != 0) {
        DAT_06038B6C.req.unk0 = DAT_06038C24[arg0][0];
        func_06006574(&DAT_06038B6C.req);
        SetServantResourceList();
        DAT_06038BAC.req.unk0 = DAT_06038C24[arg0][1];
        DAT_06038BAC.req.unk4 = (void*)(VRAM_ADDR + 0x25980);
        func_06006574(&DAT_06038BAC.req);
        func_0600C254();
        func_0600C0FC();
    }
}

s32 DAT_06038C5C = 0;

#define COMMAND_MAX 0x280
#define GOUR_TBL_MAX 0x304
#define LOOKUP_TBL_MAX 0x200
#define CHAR_MAX 1
#define DRAW_PRTY_MAX 0x200

SPR_2DefineWork(sp2WorkArea, COMMAND_MAX, GOUR_TBL_MAX, LOOKUP_TBL_MAX,
                CHAR_MAX, DRAW_PRTY_MAX);

static s32 DAT_060576AC;

// original name: InitVdp1
void InitSpriteEngine(s32 arg0) {
    SPR_2Initial(&sp2WorkArea);
    SPR_2SetTvMode(SPR_TV_NORMAL, SPR_TV_320X240, OFF);
    DAT_0605BEC0.x = 320 - 1;
    DAT_0605BEC0.y = 240 - 1;
    DAT_0605AEA0[0].x = 0;
    DAT_0605AEA0[0].y = 12;
    DAT_0605AEA0[1].x = 320 - 1;
    DAT_0605AEA0[1].y = 240 - 1;
    SetSpriteEraseData(RGB16_COLOR(0, 0, 0) & 0x7FFF);
    DAT_0605BECA = 0;
    DAT_0605AEB0 = 0;
    DAT_0605AEA8 = 0;
    DAT_0605BEC8 = GOUR_TBL_MAX;
    DAT_060576AC = 0;
    DAT_0605AEAC = (SprSpCmd*)&sp2MstSpCmd[0];
    DAT_0605BEC4 = 0x11180;
    func_0600E240(&DAT_0605BEC0);
    DAT_06038C5C = 2;
}

u16 AllocSpriteCharVram(u16 arg0, s32 arg1, XyInt* size, void* src) {
    u32 temp_r2;
    s32 dst;
    u32 var_r8;
    u16 temp_r10;

    temp_r10 = DAT_0605BECA;
    var_r8 = size->x * size->y;
    if (arg0 == 0 || arg0 == 8) {
        var_r8 = var_r8 / 2;
    } else if (arg0 == 40) {
        var_r8 = var_r8 * 2;
    }
    var_r8 = (var_r8 + 0x1F) & ~0x1F;
    if (DAT_0605BECA < 0x400) {
        u16* ptr = DAT_0605AEC0[DAT_0605BECA];
        ptr[0] = DAT_0605BEC4 / 8;
        ptr[1] = (((u16)size->x / 8) << 8) | size->y;
        if (src != NULL) {
            dst = VRAM_ADDR + DAT_0605BEC4;
            temp_r2 = (uptr)src & 0x0FF00000;
            if (temp_r2 == 0x00200000) {
                DMA_CpuMemCopy2((void*)(uptr)dst, src, var_r8 / 2);
                while (DMA_CpuResult() == DMA_CPU_BUSY) {
                }
            } else if (temp_r2 == 0x06000000) {
                DMA_ScuMemCopy((void*)(uptr)dst, src, var_r8);
                while (DMA_ScuResult() == DMA_CPU_BUSY) {
                }
            }
        }
        DAT_0605BEC4 += var_r8;
        DAT_0605BECA++;
    }
    return temp_r10;
}

u16 func_06007B34(SprLookupTbl* tbl) {
    u16* entry;
    s32 i;
    u16 tblNo;

    tblNo = DAT_0605AEA8;
    if (tblNo < LOOKUP_TBL_MAX) {
        if (tbl != NULL) {
            entry = tbl->entry;
            for (i = 0; i < 0x10; i++) {
                *entry++ |= 0x8000;
            }
            SPR_2SetLookupTbl(tblNo, tbl);
        }
        DAT_0605AEA8++;
    }
    return tblNo;
}

u16 func_06007B8C(SprLookupTbl* tbl) {
    u16* entry;
    u32 charNo;
    s16* dst;
    s32 i;

    charNo = DAT_0605AEB0;
    if (charNo <= 0x3E) {
        if (tbl != NULL) {
            dst = (s16*)(SCL_COLRAM_ADDR + 0x800 + charNo * 0x20);
            entry = tbl->entry;
            for (i = 0; i < 0x10; i++) {
                HW_STORE(dst++, *entry++ & 0x7FFF);
            }
        }
        DAT_0605AEB0++;
    }
    return charNo | 0x4000;
}

u16 func_06007BE0(SprLookupTbl* tbl) {
    u16* entry;
    u16 tblNo;
    u16 i;
    u16 vram;
    s16* dst;
    SprLookupTbl lookupTbl;

    tblNo = DAT_0605AEA8;
    if (tblNo >= LOOKUP_TBL_MAX) {
        return tblNo;
    }
    if (DAT_0605AEB0 > 0x3E) {
        return DAT_0605AEB0 | 0x4000;
    }
    if (tbl != NULL) {
        dst = (s16*)(SCL_COLRAM_ADDR + 0x800 + DAT_0605AEB0 * 0x20);
        entry = tbl->entry;
        for (i = 0; i < 0x10; i++) {
            HW_STORE(dst++, *entry++ & 0x7FFF);
        }

        vram = LocalLookupTblNoToVram(DAT_0605AEB0);
        for (i = 0; i < 0x10; i++) {
            lookupTbl.entry[i] = vram + i;
        }

        SPR_2SetLookupTbl(DAT_0605AEA8, &lookupTbl);
    }
    DAT_0605AEA8++;
    DAT_0605AEB0++;
    return tblNo;
}

// original name: SprSetGourTbl
u16 SprSetGourTbl(SprGourTbl* gourTbl) {
    u16 prev;

    prev = DAT_0605BEC8;
    if (DAT_0605BEC8 < GOUR_TBL_MAX) {
        SPR_2SetGourTbl(DAT_0605BEC8, gourTbl);
        DAT_0605BEC8++;
    }
    return prev;
}

// func_06007CE0
u16 LocalLookupTblNoToVram(u16 arg0) { return arg0 * 0x10 + 0x400; }

// func_06007CF8
void ResetSpriteVram() {
    SPR_2ClrAllChar();
    DAT_0605BECA = 0;
    DAT_0605AEA8 = 0;
    DAT_0605AEB0 = 0;
    DAT_0605BEC8 = GOUR_TBL_MAX;
    DAT_060576AC = 0;
    DAT_0605BEC4 = 0x11180;
    DAT_06038DBC = 0;
}

extern const XyInt DAT_0600E23C;

void func_06007D54(void) {
    SprSpCmd cmd;

    SPR_2OpenCommand(SPR_2DRAW_PRTY_ON);

    cmd.control = 0x1009;
    SET_LOW(cmd.cx, LOW(DAT_0605BEC0));
    if (SpMstCmdPos < 0x278) {
        SPR_2Cmd(0, &cmd);
        DAT_0605AEAC++;
    }

    cmd.control = 0x1008;
    SET_LOW(cmd.ax, LOW(DAT_0605AEA0[0]));
    SET_LOW(cmd.cx, LOW(DAT_0605AEA0[1]));
    if (SpMstCmdPos < 0x278) {
        SPR_2Cmd(0, &cmd);
        DAT_0605AEAC++;
    }

    cmd.control = 0x100A;
    SET_LOW(cmd.ax, LOW(DAT_0600E23C));
    if (SpMstCmdPos < 0x278) {
        SPR_2Cmd(0, &cmd);
        DAT_0605AEAC++;
    }

    DAT_0605AEAC = (SprSpCmd*)&sp2MstSpCmd[SpMstCmdPos];
}

// func_06007E14
void CloseSpriteList(void) {
    SprSpCmd cmd;

    if (DAT_06038C5C) {
        DAT_06038C5C--;
        cmd.control = JUMP_ASSIGN | FUNC_TEXTURE;
        cmd.drawMode = ECDSPD_DISABLE;
        cmd.color = RGB16_COLOR(0, 0, 0);
        cmd.ax = cmd.dx = 0;
        cmd.bx = cmd.cx = DAT_0605BEC0.x;
        cmd.ay = cmd.by = 0;
        cmd.cy = cmd.dy = DAT_0605AEA0[0].y - 1;
        SPR_2Cmd(0x1FF, &cmd);
        DAT_0605AEAC++;
    }

    SPR_2CloseCommand();
}

// func_06007EB8
void SetSpriteEraseData(u16 arg0) {
    SPR_2FrameEraseData(arg0);
    SPR_SetEraseData(arg0, DAT_0605AEA0[0].x, DAT_0605AEA0[0].y,
                     DAT_0605AEA0[1].x, DAT_0605AEA0[1].y);
}

// func_06007F04
void InitVdp2Display(void) {
    SCL_Vdp2Init();
    SCL_SetDisplayMode(SCL_NON_INTER, SCL_240LINE, SCL_NORMAL_A);
    SPR_2FrameChgIntr(-1);
    SclPriBuffDirty.SclColOffset = 1;
    SclColOffset.ColorOffsetEnable = 0x6F;
    SCL_SetColOffset(SCL_OFFSET_A, 0x6F, -0xFF, -0xFF, -0xFF);
    SetVdp2BackgroundColor();
}

// original name: SET_VDP2_VRAM
void SetVDP2Vram(void) {
    SclVramConfig cfg;
    SCL_InitVramConfigTb(&cfg);
    cfg.vramModeA = 0;
    cfg.vramModeB = 1;
    cfg.vramA0 = cfg.vramB0 = cfg.vramB1 = 0;
    SCL_SetVramConfig(&cfg);
    SCL_SetColRamMode(1);
    SCL_DisplayFrame();
    SCL_SetSpriteMode(5, 1, 0);

    SCL_SetPriority(4, 7);
    SCL_SetPriority(8, 4);
    SCL_SetPriority(0x20, 3);
    SCL_SetPriority(0x10, 2);
    SCL_SetPriority(0x100, 4);
    SCL_SetPriority(0x200, 1);
    SCL_SetPriority(0x400, 2);
    SCL_SetPriority(0x800, 3);
    SCL_SetPriority(0x1000, 4);
    SCL_SetPriority(0x2000, 6);
    SCL_SetPriority(0x4000, 7);
    SCL_SetPriority(0x8000, 0);

    SCL_SetColMixMode(6, 1);
}

// func_06008048
void ResetLayerColorCalc(void) {
    SCL_DisableLineCol(SCL_NBG1);
    SCL_DisableLineCol(SCL_NBG2);
    SCL_DisableLineCol(SCL_NBG3);
    SCL_DisableLineCol(SCL_SPR);
    SCL_SET_EXCCEN(0);
    SCL_SET_N1CCEN(0);
    SCL_SET_N2CCEN(0);
    SCL_SET_N3CCEN(0);
    SCL_SET_CCMD(1);
    SCL_SET_S0CCRT(23);
    SCL_SET_S1CCRT(15);
}

void func_060080EC(s32 arg0) {
    if (arg0 == 1) {
        SCL_SET_CCMD(0);
    } else {
        SCL_SET_CCMD(1);
    }
}

void SetVdp2BackgroundColor(void) {
    u16 color = RGB16_COLOR(0, 0, 0) & 0x7FFF;
    SCL_SetBack(SCL_VDP2_VRAM + 0x80000 - 0x1E0, 1, &color);
}

void SetVdp2BackgroundColorRgb(u8 r, u8 g, u8 b) {
    u16 color = RGB16_COLOR(r, g, b);
    SCL_SetBack(SCL_VDP2_VRAM + 0x80000 - 0x1E0, 1, &color);
}

// func_0600819C
void BlankScreen(void) {
    SCL_SetDisplayMode(SCL_NON_INTER, SCL_240LINE, SCL_NORMAL_A);
    SclPriBuffDirty.SclColOffset = 1;
    SclColOffset.ColorOffsetEnable = 0x6F;
    SCL_SetColOffset(SCL_OFFSET_A, 0x6F, -0xFF, -0xFF, -0xFF);
    SetVdp2BackgroundColor();
    Scl_w_reg.win0_start[0] = 0;
    Scl_w_reg.win0_start[1] = 12;
    Scl_w_reg.win0_end[0] = 640;
    Scl_w_reg.win0_end[1] = 240;
    Scl_w_reg.wincontrl[0] = 0x0383;
    Scl_w_reg.wincontrl[1] = 0x8383;
    Scl_w_reg.wincontrl[2] = 0x0083;
    SclProcess = 1;
}

// func_0600824C
void InitScuDma(void) { DMA_ScuInit(); }

// original name: VDP1_TRANS
void func_06008264(void) {
    FlushVramTransfers();
    func_06008488();
    ClearVramTransfer();
    func_06008464();
}

// func_06008298
void TransferAllBgLayers(void) {
    s32 i;
    // BUG: DAT_0605CD90 has size 4
    for (i = 0; i < 8; i++) {
        TransferBgLayer(i);
    }
}

// original name: INIT_TRANS
void func_060082C8(void) {
    ClearVramTransfer();
    func_0600841C();
}

// func_060082E8
void ClearVramTransfer(void) {
    VramTransfer* ptr;
    s32 i;

    ptr = DAT_060576B0;
    for (i = 0; i < 0x10; i++, ptr++) {
        ptr->size = 0;
        ptr->src = 0;
        ptr->dst = 0;
    }
    DAT_06057770 = 0;
}

s32 QueueVramTransfer(void* dst, void* src, u32 size) {
    VramTransfer* ptr;
    s32 i;

    ptr = DAT_060576B0;
    for (i = DAT_06057770; i > 0; i--) {
        if (ptr->src == src && ptr->dst == dst && ptr->size == size) {
            return 1;
        }
        ptr++;
    }
    if (DAT_06057770 < 0x10) {
        ptr->src = src;
        ptr->dst = dst;
        ptr->size = size;
        DAT_06057770++;
        return 1;
    }
    return 0;
}

void FlushVramTransfers(void) {
    VramTransfer* ptr;
    s32 i;

    ptr = DAT_060576B0;
#ifdef SATZ
    for (i = 0; i < DAT_06057770; i++, ptr++) {
        DMA_ScuMemCopy(
            satz_bus_pointer((u32)(uptr)ptr->dst), ptr->src, ptr->size);
        while (DMA_ScuResult() == 2) {
        }
    }
    return;
#endif
    for (i = 0; i < DAT_06057770; i++, ptr++) {
        s32 temp_r2 = (uptr)ptr->src & 0x0FF00000;
        if (temp_r2 == 0x00200000) {
            DMA_CpuMemCopy2(ptr->dst, ptr->src, ptr->size / 2);
            while (DMA_CpuResult() == DMA_CPU_BUSY) {
            }
        } else if (temp_r2 == 0x06000000) {
            DMA_ScuMemCopy(ptr->dst, ptr->src, ptr->size);
            while (DMA_ScuResult() == DMA_CPU_BUSY) {
            }
        }
    }
}

void func_0600841C(void) {
    s32 i;
    Unk0605DB60* entry;

    entry = DAT_0605DB60;

    for (i = 0; i < 0x20; i++) {
        entry->unk0 = 0;
        entry->unk4 = 0;
        entry->unk8 = -1;
        entry->unkA = -1;
        entry->unkC = -1;
        entry->unkE = -1;
        entry++;
    }
}

void func_06008464(void) {
    Unk0605DB60* entry;
    s32 i;

    entry = DAT_0605DB60;

    for (i = 0; i < 0x20; i++) {
        entry->unk0 = 0;
        entry->unk4 = 0;
        entry++;
    }
}

void func_06008488(void) {
    u16* chars;
    u16* palettes;
    Unk0605DB60* entry;
    s32 i;

    chars = (u16*)(VRAM_ADDR + DAT_0605AEC0[0][0] * 8);
    palettes = (u16*)(VRAM_ADDR + SPR_2LookupTblNoToVram(0x10) * 8);
    entry = DAT_0605DB60;
    for (i = 0; i < 0x20;) {
        if (entry->unk0 != NULL) {
            DMA_CpuMemCopy2(chars, entry->unk0, 0x40);
            while (DMA_CpuResult() == DMA_CPU_BUSY) {
            }
        }
        if (entry->unk4 != NULL) {
            DMA_CpuMemCopy2(palettes, entry->unk4, 0x10);
            while (DMA_CpuResult() == DMA_CPU_BUSY) {
            }
        }
        i++;
        entry++;
        chars += 0x40;
        palettes += 0x10;
    }
}

s32 func_06008524(void* dest, void* src, u32 cnt) {
    u32 first;
    u32 i;
    BgTransfer* transfer;

    first = 0;
    if (DAT_0605cd70.unk0 == 0) {
        first = 4;
    }
    if (DAT_0605cd70.unk0 == 1) {
        first = 3;
    }
    transfer = &DAT_0605D6C0[first];

    for (i = first; i < 8; i++, transfer++) {
        if (transfer->cnt == 0) {
            transfer->src = src;
            transfer->dest = dest;
            transfer->cnt = cnt;
            transfer->tileFlags |= 8;
            return 1;
        }
    }
    return 0;
}

// Handles transfer of background tile graphics
// func_06008588
void TransferBgLayer(s32 arg0) {
    s32 cnt;
    BgTransfer* transfer;
    Unk0605CD90* ptr;

    transfer = &DAT_0605D6C0[arg0];
#ifdef SATZ
    ptr = arg0 < 4 ? &DAT_0605CD90[arg0] : NULL;
#else
    ptr = &DAT_0605CD90[arg0];
#endif
    if (transfer->tileFlags == 0) {
        return;
    }
    if (transfer->tileFlags & 1) {
        cnt = DecompressLZSS(ptr->unkC, g_WorkBuffer.load.data, ptr->unk18);
        DmaScroll((u16*)g_WorkBuffer.load.data, ptr->dst0, cnt);
    }
    if (transfer->tileFlags & 2) {
        cnt = DecompressLZSS(ptr->unk10, g_WorkBuffer.load.data, ptr->unk1C);
        DmaScroll((u16*)g_WorkBuffer.load.data, ptr->dst4, cnt);
    }
    if (transfer->tileFlags & 4) {
        if (DAT_0605cd70.unk2 == 4) {
            BuildSubDispTilemap(ptr);
        } else {
            func_0600871C(ptr, &DAT_0605c680, arg0);
        }
    }
    if (transfer->tileFlags & 8) {
        DmaScroll(transfer->src, transfer->dest, transfer->cnt);
    }
    if (transfer->tileFlags & 0x10) {
        DmaScroll(transfer->src, transfer->dest, transfer->cnt);
    }
    if (transfer->tileFlags & 0x20) {
        DmaScroll(transfer->src, transfer->dest, transfer->cnt);
    }
    if (transfer->tileFlags & 0x40) {
        cnt = DecompressLZSS(ptr->unkC, DMA_SRC_ADDR, ptr->unk18);
        DmaScroll(DMA_SRC_ADDR, ptr->dst0, cnt);
    }
    if (transfer->tileFlags & 0x80) {
        cnt = DecompressLZSS(ptr->unk10, DMA_SRC_ADDR, ptr->unk1C);
        DmaScroll(DMA_SRC_ADDR, ptr->dst4, cnt);
    }
    transfer->tileFlags = 0;
    transfer->cnt = 0;
    transfer->dest = NULL;
    transfer->src = NULL;
}

// original name: DMA_SCROLL
void DmaScroll(u16* src, u16* dest, u32 cnt) {
    if (cnt != 0) {
        DMA_CpuMemCopy2(dest, src, cnt / 2);
        while (DMA_CpuResult() == DMA_CPU_BUSY) {
        }
    }
}

void func_0600871C(Unk0605CD90* arg0, UNK_0605c680* arg1, s32 arg2) {
    s32 scrollX, scrollY;
    s16 x, y;
    u16 cols, rows;
    u16 tileBase;
    s16* dst;
    s16* src;
    u16 i, j;

    if (arg0->unk20 == 0) {
        return;
    }

    if ((g_CurrentRoom.stageID == 0x41) && (g_CurrentRoom.unk4 == 0x12) &&
        (arg2 == 0)) {
        arg0->width = 0x500;
    }

    scrollX = FIXED(0);
    scrollY = FIXED(8);

    if (arg0->divisorX != 0) {
        scrollX = arg1->unk4 / arg0->divisorX;
    }

    if (arg0->divisorY != 0) {
        scrollY = arg1->unkC / arg0->divisorY;
    }

    x = (scrollX >> 19) - 8;
    y = (scrollY >> 19) - 8;

    cols = 0x38;
    rows = 0x2E;

    if (x < 0) {
        cols += x;
        x = 0;
    }

    if (y < 0) {
        rows += y;
        y = 0;
    }

    if ((arg0->flags & 1) == 0) {
        if ((x + cols) > arg0->width) {
            cols = arg0->width - x;
        }
    }
    if ((arg0->flags & 2) == 0) {
        if ((y + rows) > arg0->height) {
            rows = arg0->height - y;
        }
    }

    src = DAT_0605C120[arg2] + 2;
    dst = arg0->unk8;
    tileBase = arg0->unk24 << 0xC;

    src += (x % arg0->width) + (y % arg0->height) * arg0->width;
    dst += (x % 0x40U) + (y % 0x40U) * 0x40;

    for (i = 0; i < rows; i++) {
        for (j = 0; j < cols; j++) {
            HW_STORE(dst, *src + tileBase);

            if (((x + j) % 0x40U) == (0x40 - 1)) {
                dst -= (0x40 - 1);
            } else {
                dst++;
            }

            if ((arg0->flags & 1) &&
                ((x + j) % arg0->width) == (arg0->width - 1)) {
                src -= arg0->width - 1;
            } else {
                src++;
            }
        }
        dst = arg0->unk8 + (x % 0x40U) + ((y + i + 1) % 0x40U) * 0x40;

        src = DAT_0605C120[arg2] + 2;
        src += (x % arg0->width) + ((y + i + 1) % arg0->height) * arg0->width;
    }
    if ((g_CurrentRoom.stageID == 0x41) && (g_CurrentRoom.unk4 == 0x12) &&
        (arg2 == 0)) {
        arg0->width = 0x2D0;
    }
}

// func_060089F0
void BuildSubDispTilemap(Unk0605CD90* arg0) {
    u16 tileBase;
    s16* dst;
    s16* src;
    u16 i, j;

    src = DAT_0605C120[3] + 2;
    dst = arg0->unk8;
    tileBase = arg0->unk24 << 0xC;

    j = 0;
    dst += j * 0x20;
    for (j = 0; j < 32; j++) {
        for (i = 0; i < 32; i++) {
            HW_STORE(dst, *src + tileBase);
            dst++;
            src++;
        }
        dst = 0x400 + arg0->unk8 + j * 0x20;

        for (i = 0; i < 10; i++) {
            HW_STORE(dst, *src + tileBase);
            dst++;
            src++;
        }
        dst = arg0->unk8 + (j + 1) * 0x20;
    }
}

void UpdateScrollForRoom(void) {
    func_06008AB4();
    if (g_CurrentRoom.stageID == 0x41 && g_CurrentRoom.unk4 == 0x12) {
        func_06008C2C();
    } else {
        func_06008B20();
    }
}

void func_06008AB4(void) {
    if (DAT_0605cd70.unk2 != 4 &&
        (DAT_0605cd70.unk0 != 0x91 || DAT_0605cd70.unk2 != 1) &&
        DAT_0605D770.unk2 != 4) {
        if (DAT_0605cd70.unk2 != 5 || DAT_0605cd70.unk0 < 3) {
            func_0600BD68();
        }
        func_0600DE38();
        func_0600E164();
    }
}

// original name: SCROLL_DSP
void func_06008B20(void) {
    Unk0605CD90* ptr;
    s32 x, y;
    u32 i;

    ptr = &DAT_0605CD90[0];
    for (i = 0; i < 3; i++, ptr++) {
        if (ptr->unk18 != 0) {
            SCL_Open(SCL_NBG1 << i);
            x = FIXED(0);
            y = FIXED(10);
            if (ptr->divisorX != 0) {
                x = DAT_0605c680.unk3C / ptr->divisorX;
            }
            if (ptr->divisorY != 0) {
                y = DAT_0605c680.unk40 / ptr->divisorY;
            }
            SCL_MoveTo(x, y, 0);
            SCL_Close();
        }
    }
    if (DAT_0605cd70.unk2 == 5) {
        SCL_Open(SCL_NBG0);
        SCL_MoveTo(FIXED(0), FIXED(8), FIXED(0));
        SCL_Close();
    }
    if (DAT_0605cd70.unk2 == 4) {
        SCL_Open(SCL_NBG0);
        SCL_MoveTo(FIXED(15), FIXED(13), FIXED(0));
        SCL_Close();
    }
}

void func_06008C2C(void) {
    Unk0605CD90* ptr;
    s32 x, y;
    u32 i;

    ptr = &DAT_0605CD90[0];
    for (i = 0; i < 3; i++, ptr++) {
        if (i == 0) {
            SCL_Open(SCL_NBG1);
            x = (DAT_0605c680.unk3C / 4) * 7;
            y = DAT_0605c680.unk40;
            SCL_MoveTo(x, y, FIXED(0));
            SCL_Close();
        } else {
            SCL_Open(SCL_NBG1 << i);
            x = FIXED(0);
            y = FIXED(10);
            if (ptr->divisorX != 0) {
                x = DAT_0605c680.unk3C / ptr->divisorX;
            }
            if (ptr->divisorY != 0) {
                y = DAT_0605c680.unk40 / ptr->divisorY;
            }
            SCL_MoveTo(x, y, FIXED(0));
            SCL_Close();
        }
    }
}

void StartColorOffsetFade(s32 type, u16 nFrames) {
    DAT_06057786 = type;
    DAT_0605BECC = 1;
    switch (type) {
    case 0:
        DAT_06057774[0] = DAT_06057774[1] = DAT_06057774[2] = 0;
        DAT_06057774[3] = DAT_06057774[4] = DAT_06057774[5] = -0xFF;
        break;

    case 1:
        DAT_06057774[0] = DAT_06057774[1] = DAT_06057774[2] = -0xFF;
        DAT_06057774[3] = DAT_06057774[4] = DAT_06057774[5] = 0;
        break;

    case 2:
        DAT_06057774[0] = DAT_06057774[1] = DAT_06057774[2] = 0;
        DAT_06057774[3] = DAT_06057774[4] = DAT_06057774[5] = 0xFF;
        break;

    case 3:
        DAT_06057774[0] = DAT_06057774[1] = DAT_06057774[2] = 0xFF;
        DAT_06057774[3] = DAT_06057774[4] = DAT_06057774[5] = 0;
        break;

    case 6:
        DAT_06057774[0] = DAT_06057774[1] = DAT_06057774[2] = 0;
        DAT_06057774[3] = 0xFF;
        DAT_06057774[4] = DAT_06057774[5] = 0;
        break;

    case 7:
        DAT_06057774[0] = 0xFF;
        DAT_06057774[1] = DAT_06057774[2] = 0;
        DAT_06057774[3] = DAT_06057774[4] = DAT_06057774[5] = 0;
        break;

    case 4:
        DAT_06057788 = DAT_0605778C = DAT_0605778A = 0;
        goto skip;

    case 5:
        DAT_06057788 = DAT_0605778C = DAT_0605778A = -0xFF;
    skip:
        SCL_SetColOffset(0, 0x6F, DAT_06057788, DAT_0605778A, DAT_0605778C);
        DAT_0605BECC = 0;
        return;
    }
    DAT_06057780[0] = (DAT_06057774[3] - DAT_06057774[0]) / nFrames;
    DAT_06057780[1] = (DAT_06057774[4] - DAT_06057774[1]) / nFrames;
    DAT_06057780[2] = (DAT_06057774[5] - DAT_06057774[2]) / nFrames;
    DAT_06057788 = DAT_06057774[0];
    DAT_0605778A = DAT_06057774[1];
    DAT_0605778C = DAT_06057774[2];
}

void UpdateColorOffsetFade(void) {
    if (DAT_0605BECC == 0) {
        return;
    }
    DAT_06057788 += DAT_06057780[0];
    DAT_0605778A += DAT_06057780[1];
    DAT_0605778C += DAT_06057780[2];
    switch (DAT_06057786) {
    case 0:
        if (DAT_06057788 < -0xFF) {
            DAT_06057788 = DAT_0605778A = DAT_0605778C = -0xFF;
        } else {
            goto skip;
        }
        break;

    case 1:
        if (DAT_06057788 > 0) {
            DAT_06057788 = DAT_0605778A = DAT_0605778C = 0;
        } else {
            goto skip;
        }
        break;

    case 2:
        if (DAT_06057788 > 0xFF) {
            DAT_06057788 = DAT_0605778A = DAT_0605778C = 0xFF;
        } else {
            goto skip;
        }
        break;

    case 3:
        if (DAT_06057788 < 0) {
            DAT_06057788 = DAT_0605778A = DAT_0605778C = 0;
        } else {
            goto skip;
        }
        break;

    case 6:
        if (DAT_06057788 > 0xFF) {
            DAT_06057788 = 0xFF;
            DAT_0605778A = DAT_0605778C = 0;
        } else {
            goto skip;
        }
        break;

    case 7:
        if (DAT_06057788 < 0) {
            DAT_06057788 = DAT_0605778A = DAT_0605778C = 0;
        } else {
            goto skip;
        }
        break;
    }
    DAT_0605BECC = 0;
skip:
    SCL_SetColOffset(
        SCL_OFFSET_A, 0x6F, DAT_06057788, DAT_0605778A, DAT_0605778C);
}

void func_800EA5AC(u16 a, u8 r, u8 g, u8 b) {
    DAT_0605C6D8.a = a;
    DAT_0605C6D8.r = r;
    DAT_0605C6D8.g = g;
    DAT_0605C6D8.b = b;
}

void func_06009010(u8* rgb) {
    if (DAT_0605C6D8.a != 0) {
        SCL_SetColOffset(SCL_OFFSET_A, 0x6F, rgb[0], rgb[1], rgb[2]);
    } else {
        SCL_SetColOffset(SCL_OFFSET_A, 0x6F, 0, 0, 0);
    }
}

// split here ?

extern u8 DAT_06038C84[3];
extern s32 DAT_06038C88[6];
extern s32 DAT_06038CA0[][6];
extern u16 DAT_06038D30[];
extern u16 DAT_06038D40[];
extern u16 DAT_06038D50[];
extern u16 DAT_06038D60[];
extern u16 DAT_06038D70[];
extern u16 DAT_06038D80[];
extern u16 DAT_06038D90[];
extern u16 DAT_06038DA0[];

void func_06009058(u16 arg0) {
    SclConfig* scfg;
    Unk0605CD90* ptr;
    s32 i;

    DAT_0605c680.unk0 = 0;
    ptr = &DAT_0605CD90[0];
    scfg = &DAT_0605BED0[0];
    switch (arg0) {
    case 6:
        ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A0);
        ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0);
        ptr->dst4 = (u16*)(SCL_COLRAM_ADDR);
        ptr->unk24 = 0;
        SCL_InitConfigTb(scfg);
        scfg->charsize = SCL_CHAR_SIZE_1X1;
        scfg->pnamesize = SCL_PN1WORD;
        scfg->platesize = SCL_PL_SIZE_1X1;
        scfg->coltype = SCL_COL_TYPE_256;
        scfg->datatype = SCL_CELL;
        scfg->mapover = SCL_OVER_0;
        scfg->flip = SCL_PN_12BIT;
        scfg->plate_addr[0] = scfg->plate_addr[1] = scfg->plate_addr[2] =
            scfg->plate_addr[3] = (uptr)ptr->unk8;
        scfg->patnamecontrl = 0;
        SCL_SetConfig(SCL_NBG0, scfg);
        SCL_SetCycleTable(DAT_06038D30);
        break;

    case 4:
    case 8:
        for (i = 0; i < 2; i++, ptr++, scfg++) {
            ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A0 + i * 0x8000);
            ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + i * 0x8000);
            ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + i * 0x200);
            ptr->unk24 = i;
            SCL_InitConfigTb(scfg);
            scfg->charsize = SCL_CHAR_SIZE_1X1;
            scfg->pnamesize = SCL_PN1WORD;
            scfg->platesize = SCL_PL_SIZE_1X1;
            scfg->coltype = SCL_COL_TYPE_16;
            scfg->datatype = SCL_CELL;
            scfg->mapover = SCL_OVER_0;
            scfg->flip = SCL_PN_10BIT;
            scfg->plate_addr[0] = scfg->plate_addr[1] = scfg->plate_addr[2] =
                scfg->plate_addr[3] = (uptr)ptr->unk8;
            scfg->patnamecontrl = 0;
            if (i != 0) {
                scfg->patnamecontrl = 0x21;
            }
            SCL_SetConfig(SCL_NBG1 << i, scfg);
        }
        SCL_SetCycleTable(DAT_06038D50);
        break;

    case 2:
        for (i = 0; i < 2; i++, ptr++, scfg++) {
            ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A0 + (1 - i) * 0x18000);
            ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + i * 0x8000);
            ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + i * 0x200);
            ptr->unk24 = i;
            SCL_InitConfigTb(scfg);
            scfg->charsize = SCL_CHAR_SIZE_1X1;
            scfg->pnamesize = SCL_PN1WORD;
            scfg->platesize = SCL_PL_SIZE_1X1;
            scfg->coltype = SCL_COL_TYPE_256;
            scfg->datatype = SCL_CELL;
            scfg->mapover = SCL_OVER_0;
            scfg->flip = SCL_PN_10BIT;
            scfg->plate_addr[0] = scfg->plate_addr[1] = scfg->plate_addr[2] =
                scfg->plate_addr[3] = (uptr)ptr->unk8;
            scfg->patnamecontrl = 0x43;
            if (i != 0) {
                scfg->flip = SCL_PN_12BIT;
                scfg->patnamecontrl = 0;
            }
            SCL_SetConfig(SCL_NBG1 << i, scfg);
        }
        SCL_SetCycleTable(DAT_06038D40);
        break;

    case 3:
    case 7:
        for (i = 0; i < 2; i++, ptr++, scfg++) {
            ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A0 + i * 0x20000);
            ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + i * 0x8000);
            ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + i * 0x200);
            ptr->unk24 = i;
            SCL_InitConfigTb(scfg);
            scfg->charsize = SCL_CHAR_SIZE_1X1;
            scfg->pnamesize = SCL_PN1WORD;
            scfg->platesize = SCL_PL_SIZE_1X1;
            scfg->coltype = SCL_COL_TYPE_256;
            scfg->datatype = SCL_CELL;
            scfg->mapover = SCL_OVER_0;
            scfg->flip = SCL_PN_12BIT;
            scfg->plate_addr[0] = scfg->plate_addr[1] = scfg->plate_addr[2] =
                scfg->plate_addr[3] = (uptr)ptr->unk8;
            scfg->patnamecontrl = i * 4;
            SCL_SetConfig(SCL_NBG1 << i, scfg);
        }
        ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A0 + 0x10000);
        ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + 0x10000);
        ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + 0x400);
        ptr->unk24 = 0x20;
        SCL_InitConfigTb(scfg);
        scfg->charsize = SCL_CHAR_SIZE_1X1;
        scfg->pnamesize = SCL_PN1WORD;
        scfg->platesize = SCL_PL_SIZE_2X2;
        scfg->coltype = SCL_COL_TYPE_16;
        scfg->datatype = SCL_CELL;
        scfg->mapover = SCL_OVER_0;
        scfg->flip = SCL_PN_10BIT;
        scfg->plate_addr[0] = (uptr)ptr->unk8;
        scfg->plate_addr[1] = (uptr)(ptr->unk8 + 0x1000);
        scfg->plate_addr[2] = (uptr)(ptr->unk8 + 0x2000);
        scfg->plate_addr[3] = (uptr)(ptr->unk8 + 0x3000);
        scfg->patnamecontrl = 0x42;
        SCL_SetConfig(SCL_NBG3, scfg);
        SCL_SetCycleTable(DAT_06038D60);
        break;

    case 5:
    case 16:
    case 17:
        for (i = 0; i < 3; i++, ptr++, scfg++) {
            ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A0 + i * 0x8000);
            ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + i * 0x8000);
            ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + i * 0x200);
            ptr->unk24 = i * 0x10;
            SCL_InitConfigTb(scfg);
            scfg->charsize = SCL_CHAR_SIZE_1X1;
            scfg->pnamesize = SCL_PN1WORD;
            scfg->platesize = SCL_PL_SIZE_1X1;
            scfg->coltype = SCL_COL_TYPE_16;
            scfg->datatype = SCL_CELL;
            scfg->mapover = SCL_OVER_0;
            scfg->flip = SCL_PN_10BIT;
            scfg->plate_addr[0] = scfg->plate_addr[1] = scfg->plate_addr[2] =
                scfg->plate_addr[3] = (uptr)ptr->unk8;
            scfg->patnamecontrl = DAT_06038C84[i];
            SCL_SetConfig(SCL_NBG1 << i, scfg);
        }
        SCL_SetCycleTable(DAT_06038D70);
        break;
    }
}

// original name: GAME_SCROLL_SET
void func_06009510(u16 scrollId) {
    s32 i;
    Unk0605CD90* ptr;

    i = 0;
    ptr = &DAT_0605CD90[0];

    for (; i < 4; i++, ptr++) {
        ptr->unk18 = 0;
    }

    switch (scrollId) {
    case 0x50:
        func_06064624(0);
        break;
    case 0x60:
    case 0x61:
    case 0x62:
    case 0x63:
        func_06064624(1);
        break;
    default:
        func_0606461C(scrollId);
        break;
    }
}

void func_06009570(s32 arg0) {
    SclConfig scfg;
    s32* temp_r1;
    Unk0605CD90* ptr;
    s16* src;

    SCL_InitConfigTb(&scfg);
    scfg.charsize = SCL_CHAR_SIZE_2X2;
    scfg.pnamesize = SCL_PN1WORD;
    scfg.platesize = SCL_PL_SIZE_2X1;
    scfg.coltype = SCL_COL_TYPE_16;
    scfg.datatype = SCL_CELL;
    scfg.mapover = SCL_OVER_0;
    scfg.flip = SCL_PN_10BIT;
    scfg.patnamecontrl = 0x64;
    scfg.plate_addr[0] = scfg.plate_addr[1] = scfg.plate_addr[2] =
        scfg.plate_addr[3] = SCL_VDP2_VRAM_B0 + 0x18000;
    SCL_SetConfig(SCL_NBG0, &scfg);
    ptr = &DAT_0605CD90[3];
    temp_r1 = DAT_06038CA0[arg0];
    ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A1);
    ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + 0x18000);
    ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + 0x600);
    ptr->unk24 = 0x30;
    ptr->unkC = *temp_r1++ + DAT_00252000;
    ptr->unk18 = *temp_r1++;
    ptr->unk10 = *temp_r1++ + DAT_00252000;
    ptr->unk1C = *temp_r1++;
    ptr->unk14 = *temp_r1++ + DAT_00252000;
    ptr->unk20 = *temp_r1++;
    ptr->divisorX = ptr->divisorY = 1;
    ptr->flags = 0;
    SCL_Open(SCL_NBG0);
    SCL_MoveTo(FIXED(8), FIXED(8), FIXED(0));
    SCL_Close();
    DAT_0605C120[3] = DAT_002C7000;
    src = DAT_0605C120[3];
#ifdef SATZ
    {
        s32 k, size = DecompressLZSS(ptr->unk14, (u8*)src, ptr->unk20);

        for (k = 0; k < size / 2; k++) {
            src[k] = (s16)(((u16)src[k] >> 8) | ((u16)src[k] << 8));
        }
    }
#else
    DecompressLZSS(ptr->unk14, src, ptr->unk20);
#endif
    ptr->width = src[0];
    ptr->height = src[1];
    DAT_0605D6C0[3].tileFlags = 7;
    SCL_SetDisplayMode(SCL_DOUBLE_INTER, SCL_240LINE, SCL_HIRESO_A);
    Scl_w_reg.win0_start[0] = 0;
    Scl_w_reg.win0_start[1] = 12;
    Scl_w_reg.win0_end[0] = 640;
    Scl_w_reg.win0_end[1] = 480;
    Scl_w_reg.wincontrl[0] = 0x8383;
    Scl_w_reg.wincontrl[1] = 0x8383;
    Scl_w_reg.wincontrl[2] = 0x0083;
    SclProcess = 1;
    SCL_SetCycleTable(DAT_06038DA0);
}

void func_0600971C(void) {
    if (g_PlayableCharacter == 0) {
        SCL_SetDisplayMode(SCL_NON_INTER, SCL_240LINE, SCL_NORMAL_A);
        SCL_SetCycleTable(DAT_06038D70);
    }

    Scl_w_reg.win0_start[0] = 0;
    Scl_w_reg.win0_start[1] = 12;
    Scl_w_reg.win0_end[0] = 640;
    Scl_w_reg.win0_end[1] = 240;
    Scl_w_reg.wincontrl[0] = 0x0383;
    Scl_w_reg.wincontrl[1] = 0x8383;
    Scl_w_reg.wincontrl[2] = 0x0083;

    SclProcess = 1;
    Scl_s_reg.dispenbl &= ~0x0001;
    SclProcess = 1;
}

void func_060097B4(Unk0605CD90* arg0, s32 arg1) {
    s32 x, y;

    SCL_Open(SCL_NBG1 << arg1);
    x = FIXED(0);
    y = FIXED(10);
    if (arg0->divisorX != 0) {
        x = DAT_0605c680.unk34 / arg0->divisorX;
    }
    if (arg0->divisorY != 0) {
        y = DAT_0605c680.unk38 / arg0->divisorY;
    }
    SCL_MoveTo(x, y, 0);
    SCL_Close();
}

void func_06009838(void) {
    Unk0605CD90* ptr;
    u16 i;

    ptr = &DAT_0605CD90[0];
    for (i = 0; i < 3; i++, ptr++) {
        if (ptr->unk18 != 0) {
            if ((g_CurrentRoom.stageID == 0x41) &&
                (g_CurrentRoom.unk4 == 0x12)) {
                if (i == 0) {
                    func_06009F84(ptr);
                } else {
                    func_060098F0(i, ptr, &DAT_0605c680);
                }
            } else {
                if (DAT_0605c680.unk34 != DAT_0605c680.unk3C) {
                    func_060098F0(i, ptr, &DAT_0605c680);
                }
                if (DAT_0605c680.unk38 != DAT_0605c680.unk40) {
                    func_06009AE8(i, ptr, &DAT_0605c680);
                }
            }
        }
    }
}

void func_060098F0(u16 arg0, Unk0605CD90* arg1, UNK_0605c680* arg2) {
    u16 i, j;
    u16 w, h;
    u16 tileBase;
    s32 x, y;
    u16* dst;
    u16* src;
    s32 scrollX, scrollY;
    s32 dy;

    scrollX = arg2->unk3C / arg1->divisorX;
    scrollY = arg2->unk40 / arg1->divisorY;

    x = scrollX >> 0x13;
    y = scrollY >> 0x13;

    if (arg2->g_ScrollDeltaX >= 0) {
        x += 0x2A;
    }

    if (arg2->g_ScrollDeltaX < 0) {
        x -= 4;
    }

    for (dy = 4; dy > 0; dy--) {
        if ((y - dy) >= 0) {
            break;
        }
    }
    y -= dy;

    dst = arg1->unk8;
    src = DAT_0605C120[arg0] + 2;
    tileBase = arg1->unk24 << 0xC;

    w = arg1->width;
    h = arg1->height;

    dst += (x % 0x40U) + (y % 0x40U) * 0x40;
    src += (x % w) + (y % h) * w;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < (dy + 0x22); j++) {
            *dst = *src + tileBase;
            if (((y + j) % 0x40U) == (0x40 - 1)) {
                dst -= 0x40 * (0x40 - 1);
            } else {
                dst += 0x40;
            }
            src += w;
            if (arg1->flags & 2) {
                if (((y + j) % h) == (h - 1)) {
                    src -= w * h;
                }
            }
        }
        dst = arg1->unk8 + ((x + 1) % 0x40U) + (y % 0x40U) * 0x40;
        src = DAT_0605C120[arg0] + 2;
        src += ((x + 1) % w) + (y % h) * w;
    }
}

void func_06009AE8(u16 arg0, Unk0605CD90* arg1, UNK_0605c680* arg2) {
    u16 i, j;
    u16 w, h;
    u16 tileBase;
    s32 x, y;
    s16* dst;
    s16* src;
    s32 scrollX, scrollY;
    s32 dx;

    scrollX = arg2->unk3C / arg1->divisorX;
    scrollY = arg2->unk40 / arg1->divisorY;

    x = scrollX >> 0x13;
    y = scrollY >> 0x13;

    if (arg2->g_ScrollDeltaY > 0) {
        y += 0x20;
    }

    if (arg2->g_ScrollDeltaY < 0) {
        y -= 4;
    }

    for (dx = 4; dx > 0; dx--) {
        if ((x - dx) >= 0) {
            break;
        }
    }
    x -= dx;

    dst = arg1->unk8;
    src = DAT_0605C120[arg0] + 2;
    tileBase = arg1->unk24 << 0xC;

    w = arg1->width;
    h = arg1->height;

    dst += (x % 0x40U) + (y % 0x40U) * 0x40;
    src += (x % w) + (y % h) * w;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < (dx + 0x2C); j++) {
            *dst = *src + tileBase;
            if (((x + j) % 0x40U) == (0x40 - 1)) {
                dst -= (0x40 - 1);
            } else {
                dst += 1;
            }
            src += 1;
            if (arg1->flags & 1) {
                if (((x + j) % w) == (w - 1)) {
                    src -= w;
                }
            }
        }
        dst = arg1->unk8 + (x % 0x40U) + ((y + 1) % 0x40U) * 0x40;
        src = DAT_0605C120[arg0] + 2;
        src += (x % w) + ((y + 1) % h) * w;
    }
}

// original name: UPDATE_BG
void func_06009CCC(void) {
    DAT_0605c680.unk8 = DAT_0605c680.unk4;
    DAT_0605c680.unk10 = DAT_0605c680.unkC;
    DAT_0605c680.unk4 = g_Tilemap.scrollX.i.hi * 0x10000;
    DAT_0605c680.unkC = g_Tilemap.scrollY.i.hi * 0x10000;
    DAT_0605c680.unk3C = DAT_0605c680.unk34;
    DAT_0605c680.unk40 = DAT_0605c680.unk38;
    DAT_0605c680.unk34 = DAT_0605c680.unk4 + DAT_0605C100 * 0x10000;
    DAT_0605c680.unk38 = DAT_0605c680.unkC + DAT_0605CD80 * 0x10000;
    DAT_0605c680.unk18 = DAT_0605c680.g_ScrollDeltaX;
    DAT_0605c680.unk20 = DAT_0605c680.g_ScrollDeltaY;
    DAT_0605c680.g_ScrollDeltaX = DAT_0605c680.unk4 - DAT_0605c680.unk8;
    DAT_0605c680.g_ScrollDeltaY = DAT_0605c680.unkC - DAT_0605c680.unk10;
}

void func_06009D30(void) {
    u32 i;

    for (i = 0; i < 4; i++) {
        func_06009D60(i);
    }
}

void func_06009D60(u32 bank) {
    u32* dst;
    u32 i;

    if (bank < 2) {
        dst = &(((u32*)SCL_VDP2_VRAM_A0)[bank * 0x8000]);
        for (i = 0; i < 0x8000; i++) {
            HW_STORE(dst++, 0);
        }
    } else {
        dst = &(((u32*)SCL_VDP2_VRAM_B0)[(bank - 2) * 0x8000]);
        for (i = 0; i < 0x8000; i++) {
            HW_STORE(dst++, 0);
        }
    }
}

void func_06009DB0(void) {
    SclConfig scfg;
    Unk0605CD90* ptr;
    s32* temp_r1;
    s16* src;

    SCL_InitConfigTb(&scfg);
    scfg.charsize = SCL_CHAR_SIZE_1X1;
    scfg.pnamesize = SCL_PN1WORD;
    scfg.platesize = SCL_PL_SIZE_1X1;
    scfg.coltype = SCL_COL_TYPE_256;
    scfg.datatype = SCL_CELL;
    scfg.mapover = SCL_OVER_0;
    scfg.flip = SCL_PN_12BIT;
    scfg.patnamecontrl = 0x64;
    scfg.plate_addr[0] = scfg.plate_addr[1] = scfg.plate_addr[2] =
        scfg.plate_addr[3] = SCL_VDP2_VRAM_B0 + 0x18000;
    SCL_SetConfig(SCL_NBG0, &scfg);
    ptr = &DAT_0605CD90[3];
    temp_r1 = DAT_06038C88;
    ptr->dst0 = (u16*)(SCL_VDP2_VRAM_A1);
    ptr->unk8 = (u16*)(SCL_VDP2_VRAM_B0 + 0x18000);
    ptr->dst4 = (u16*)(SCL_COLRAM_ADDR + 0x600);
    ptr->unk24 = 3;
    ptr->unkC = *temp_r1++ + DAT_00252000;
    ptr->unk18 = *temp_r1++;
    ptr->unk10 = *temp_r1++ + DAT_00252000;
    ptr->unk1C = *temp_r1++;
    ptr->unk14 = *temp_r1++ + DAT_00252000;
    ptr->unk20 = *temp_r1++;
    ptr->divisorX = ptr->divisorY = 1;
    ptr->flags = 0;
    SCL_Open(SCL_NBG0);
    SCL_MoveTo(FIXED(0), FIXED(8), FIXED(0));
    SCL_Close();
    DAT_0605C120[3] = &g_PlayerOvl;
    src = DAT_0605C120[3];
    DecompressLZSS(ptr->unk14, src, ptr->unk20);
    ptr->width = src[0];
    ptr->height = src[1];
    DAT_0605D6C0[3].tileFlags = 0xC4;
    if (g_CurrentRoom.stageID != 0x38) {
        SCL_SetCycleTable(DAT_06038D80);
    } else {
        SCL_SetCycleTable(DAT_06038D90);
    }
}

void func_06009F10(void) {
    SclConfig scfg;

    SCL_InitConfigTb(&scfg);
    scfg.charsize = SCL_CHAR_SIZE_1X1;
    scfg.pnamesize = SCL_PN1WORD;
    scfg.platesize = SCL_PL_SIZE_1X1;
    scfg.coltype = SCL_COL_TYPE_16;
    scfg.datatype = SCL_CELL;
    scfg.mapover = SCL_OVER_0;
    scfg.flip = SCL_PN_10BIT;
    scfg.plate_addr[0] = scfg.plate_addr[1] = scfg.plate_addr[2] =
        scfg.plate_addr[3] = SCL_VDP2_VRAM_B0 + 0x8000;
    scfg.patnamecontrl = 0x21;
    SCL_SetConfig(SCL_NBG2, &scfg);
}

// original name: X_SCROLL_TRANS
void func_06009F84(Unk0605CD90* arg0) {
    u16 i, j;
    u16 x;
    s16* dst;
    s16* src;
    s32 scrollX;

    scrollX = (DAT_0605c680.unk3C / 4) * 7;

    x = scrollX >> 0x13;
    x += 0x2A;

    dst = arg0->unk8;
    dst += x % 0x40U;
    src = DAT_0605C120[0] + 2;
    src += x;
    for (i = 0; i < 0x20; i++) {
        for (j = 0; j < 4; j++) {
            *dst++ = *src++;

            if (((u16)(x + j) % 0x40) == (0x40 - 1)) {
                dst -= 0x40;
            }
        }
        dst = arg0->unk8 + (x % 0x40U) + i * 0x40;
        src = DAT_0605C120[0] + 2;
        src += x;
        src += i * 0x500;
    }
}

void func_0600A030(void) {
    Unk0605CD90* ptr;
    s32 i;

    ptr = &DAT_0605CD90[0];
    for (i = 0; i < 3; i++) {
        if (ptr->unk18 != 0) {
            Scl_s_reg.dispenbl |= 2 << i;
            SclProcess = 1;
        }
        ptr++;
    }
}

void func_0600A088(void) {
    u16* ptr;
    s32 i, j;
    u8 flag;
    s32 dst;
    u16 save;

    ptr = DAT_06038DD0;
    for (i = 0; i < 0x10; i++, ptr += 0x10) {
        flag = DAT_06038DC0[i];
        if (flag & 0x40) {
            if (g_Timer % 4) {
                continue;
            }
        }
        if (flag & 0x80) {
            continue;
        }
        flag %= 0x40;
        if (flag == 1) {
            save = ptr[14];
            for (j = 14; j > 1; j--) {
                ptr[j] = ptr[j - 1];
            }
            ptr[1] = save;
        } else if (flag == 2) {
            if (g_Timer % 8) {
                continue;
            }
            if (DAT_06038FD0 > 2) {
                for (j = 0; j < 8; j++) {
                    ptr[8 + j] = ptr[j];
                }
            } else {
                for (j = 15; j > 8; j--) {
                    ptr[j] = ptr[j - 1];
                }
            }
            DAT_06038FD0++;
            if (DAT_06038FD0 > 4) {
                DAT_06038FD0 = 0;
            }
        } else if (flag & 0x10) {
            if (flag & 0x20) {
                j = 1;
                save = ptr[1];
            } else {
                j = 0;
                save = ptr[0];
            }

            for (; j < 15; j++) {
                ptr[j] = ptr[j + 1];
            }
            ptr[15] = save;
        } else {
            save = ptr[15];
            for (j = 15; j > 0; j--) {
                ptr[j] = ptr[j - 1];
            }
            if (flag & 0x20) {
                ptr[1] = save;
            } else {
                ptr[0] = save;
            }
        }
    }
    dst = VRAM_ADDR + SPR_2LookupTblNoToVram(0) * 8;
    ((s32(*)())QueueVramTransfer)(
        dst, HOST_TO_BUS16(DAT_06038DD0[0], 0x200), 0x200);
    if (DAT_06038DBC != 0) {
        ((s32(*)())QueueVramTransfer)(
            DAT_06038DBC, HOST_TO_BUS16(DAT_06038DD0[3], 0x20), 0x20);
    }
}

void func_0600A240(s32 arg0) {
    if (arg0 != 0) {
        DAT_0605D910[1].unk10 = 1;
    } else {
        DAT_0605D910[0].unk10 = 1;
    }
}

// original name: SetCharTrans
void SetCharTrans(u16 arg0, s32 arg1, s32 arg2) {
    ((s32(*)())QueueVramTransfer)(
        VRAM_ADDR + DAT_0605AEC0[arg0][0] * 8, arg2, arg1);
}

void LookupTblNoToVramAddr(u16 tableNo, u8* src) {
    u32 dst;

    if (tableNo & 0x4000) {
        dst = SCL_COLRAM_ADDR + 0x800 + (tableNo & ~0x4000) * 0x20;
    } else {
        dst = VRAM_ADDR + SPR_2LookupTblNoToVram(tableNo & 0xFFF) * 8;
    }
    ((s32(*)())QueueVramTransfer)(dst, HOST_TO_BUS16(src, 0x20), 0x20);
}

void func_0600A304(s32 gourTblNo, SprGourTbl* gourTbl) {
    SPR_2SetGourTbl(gourTblNo, gourTbl);
}

// original name: SetPlTransNonSeparateAura
void SetPlTransNonSeparateAura(void) { DAT_0605D910[0].unkC = 1; }

void func_0600A330(void) {
    if (g_PlayableCharacter == 0) {
        DAT_0605D910[0].unkC = 0;
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600A350, func_0600A350);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600A490, func_0600A490);

// func_0600A5FC
void MapBytesThroughLutPair(u8* src, u8* dst0, u8* dst1, s32 count) {
    u8 value;

    while (count > 0) {
        value = *src++;
        *dst0++ = DAT_060577A0[value];
        *dst1++ = DAT_060578A0[value];
        count--;
    }
}

// func_0600A62C
void MapBytesThroughLut(u8* src, u8* dst, s32 count) {
    while (count > 0) {
        *dst++ = DAT_060578A0[*src++];
        count--;
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600A650, func_0600A650);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600A77C, func_0600A77C);

// original name: UpdateMirage
void func_0600AA18(s32 arg0) {
    s32 i, j, k;
    s32 var_r2;
    UNK0605D910* var_r7;
    unkStruct2* temp_r4;
    unkStruct* var_r3;
    unkStruct* var_r5;
    unkStruct* var_r6;

    if (arg0 == 0 || arg0 == 2) {
        if (arg0 == 2) {
            var_r3 = DAT_0605D910[1].unk14;
        } else {
            var_r3 = DAT_0605D910[0].unk14;
        }
        for (i = 0; i < 6; i++) {
            for (j = 0; j < 5; j++) {
                var_r3->unk0[j] = -1;
                var_r3->unkA[j] = 0;
            }
            var_r3++;
        }
    } else {
        if (arg0 == 3) {
            var_r7 = &DAT_0605D910[1];
        } else {
            var_r7 = &DAT_0605D910[0];
        }
        temp_r4 = &var_r7->unkA8[0];
        var_r5 = &var_r7->unk14[5];
        var_r6 = &var_r7->unk14[4];
        for (k = 5; k > 0; k--) {
            *var_r5-- = *var_r6--;
        }
        var_r7->unk14[0] = temp_r4->unk10;
        var_r2 = var_r7->unk8 + 1;
        if (var_r2 > 6) {
            var_r2 = 0;
        }
        var_r7->unk4 = var_r2;
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600AB60, func_0600AB60);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600AC30, func_0600AC30);

// func_0600AD80
s32 GetEnemyPlayerCharaAddr(void) {
#ifdef SATZ
    return 0x00258000 - 0x00252000;
#else
    return -(uptr)DAT_00252000 + (uptr)&DAT_00258000;
#endif
}

void InitPaletteRemapLuts(void) {
    s32 i;

    memset(DAT_0605D910, 0, sizeof(DAT_0605D910));
    func_0600AA18(0);
    func_0600AA18(2);
    for (i = 0; i < 0x100; i++) {
        DAT_060577A0[i] = i;
        DAT_060578A0[i] = 0;
    }
    for (i = 10; i < 0x100; i += 0x10) {
        DAT_060577A0[i] = i & 0xF0U;
        DAT_060578A0[i] = 10;
    }
    for (i = 0; i < 0x10; i++) {
        DAT_060577A0[0xA0 + i] = i;
        DAT_060578A0[0xA0 + i] = 0xA0;
    }
    DAT_060577A0[0xAA] = 0;
    DAT_060578A0[0xAA] = 0xAA;
}

u16 func_0600AE30(void* src, SaturnSpriteImage* arg1, u16 colorMode) {
    XyInt size;
    u16 ret;

    size.x = arg1->storedWidth * 2;
    size.y = arg1->storedHeight * 2;
    ret = AllocSpriteCharVram(colorMode, 0, &size, src);
    arg1++;
    while (arg1->storedWidth != 0) {
        size.x = arg1->storedWidth * 2;
        size.y = arg1->storedHeight * 2;
        if (src != NULL) {
            AllocSpriteCharVram(
                colorMode, 0, &size,
                (void*)((uptr)src + arg1->characterOffsetUnits * 8));
        } else {
            AllocSpriteCharVram(colorMode, 0, &size, NULL);
        }
        arg1++;
    }
    return ret;
}

u16 func_0600AEE4(u16* arg0) {
    s32 count;
    s16 temp_r1;
    s32 i;
    u16 var_r12;

    temp_r1 = *arg0 & 0xF000;
    count = *arg0 & 0xFFF;

    if (temp_r1 == 0x4000) {
        var_r12 = ((u16(*)())func_06007B8C)(&(((SprLookupTbl*)(arg0 + 1))[0]));
        for (i = 1; i < count; i++) {
            ((u16(*)())func_06007B8C)(&(((SprLookupTbl*)(arg0 + 1))[i]));
        }
    } else if (temp_r1 == 0x2000) {
        var_r12 = ((u16(*)())func_06007BE0)(&(((SprLookupTbl*)(arg0 + 1))[0]));
        for (i = 1; i < count; i++) {
            ((u16(*)())func_06007BE0)(&(((SprLookupTbl*)(arg0 + 1))[i]));
        }
    } else {
        count = *arg0;
        var_r12 = ((u16(*)())func_06007B34)(&(((SprLookupTbl*)(arg0 + 1))[0]));
        for (i = 1; i < count; i++) {
            ((u16(*)())func_06007B34)(&(((SprLookupTbl*)(arg0 + 1))[i]));
        }
    }
    return var_r12;
}

void func_0600AFA8(SpriteObject* sprite, SaturnSpriteFrameHeader* frame) {
    SpritePart* part;
    SaturnSpritePart* src;
    s32 i;
    s32 count;

    sprite->flags = frame->header;
    sprite->slotAndStreamId =
        (sprite->slotAndStreamId & ~0x7F) | (frame->commandFlags & 0x7F);

    count = (frame->header & 0x3F00) >> 8;
    part = sprite->parts;
    src = (SaturnSpritePart*)(frame + 1);

    for (i = 0; i < count; i++, src++) {
        *((SaturnSpritePart*)part) = *src;
        part = part->next;
    }
}

void func_0600B004(SpriteObject* sprite, SaturnSpriteFrameHeader* frame) {
    SpritePart* part;
    SaturnSpritePart* src;
    s32 i;
    s32 count;

    sprite->flags = (sprite->flags & ~0x3F08) | (frame->header & 0x3F08);
    sprite->slotAndStreamId =
        (sprite->slotAndStreamId & ~0x7F) | (frame->commandFlags & 0x7F);

    count = (frame->header & 0x3F00) >> 8;
    part = sprite->parts;
    src = (SaturnSpritePart*)(frame + 1);

    for (i = 0; i < count; i++, src++) {
        u16 attributes =
            (part->attributes & 0xE080) | (src->attributes & ~0xE080);
        *((SaturnSpritePart*)part) = *src;
        part->attributes = attributes;
        part = part->next;
    }
}

// original name: SetParts
void SetParts(SpritePart* part, SaturnSpritePart* src, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, src++) {
        *((SaturnSpritePart*)part) = *src;
        part = part->next;
    }
}

void func_0600B0B8(SpritePart* part, SaturnSpritePart* src, s32 count) {
    s32 i;

    for (i = 0; i < count; i++, src++) {
        u16 attributes =
            (part->attributes & 0xE080) | (src->attributes & ~0xE080);
        *((SaturnSpritePart*)part) = *src;
        part->attributes = attributes;
        part = part->next;
    }
}

void func_0600B104(SpritePart* part, s32 arg1, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        part->attributes = part->attributes & 0xE0FF | (arg1 << 8);
        part = part->next;
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600B12C, func_0600B12C);

SpriteObject* AllocSpriteObject(void) {
    SpriteObject* obj;

    if (g_SpriteObjectsInUse >= SPRITE_OBJECT_MAX) {
        return NULL;
    }
    obj = g_SpriteObjectFreeList;
    g_SpriteObjectFreeList = obj->next;
    g_SpriteObjectsInUse++;
    obj->flags = 0;
    obj->slotAndStreamId &= 0xFF00;
    obj->rotate = 0;
    obj->scaleX = 0x40;
    obj->scaleY = 0x40;
    obj->unk0C = 0;
    obj->unk0D = 0x80;
    obj->zPriority = 0x80;
    obj->subPixelX = 0;
    obj->subPixelY = 0;
    obj->posX = 0x02000000;
    obj->posY = 0x01000000;
    return obj;
}

void func_0600B234(void) {
    InitPaletteRemapLuts();
    func_0600B254();
}

// _ClearOdma
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600B254, func_0600B254);

#ifdef SATZ
#define RESET_PART_TRANSFORM(node)                                             \
    ((node)->rotate = 0, (node)->scaleX = 0x40, (node)->scaleY = 0x40)
#else
#define RESET_PART_TRANSFORM(node) (*(s32*)&(node)->rotate = 0x00004040)
#endif

static SpritePart* AllocSpriteParts(s32 maxParts) {
    SpritePart* head;
    SpritePart* node;

    if (g_SpritePartsInUse + maxParts > SPRITE_PART_MAX) {
        return NULL;
    }

    head = node = g_SpritePartFreeList;
    g_SpritePartsInUse += maxParts;
    for (; maxParts > 1; maxParts--) {
        node->attributes = 0;
        RESET_PART_TRANSFORM(node);
        node = node->next;
    }
    g_SpritePartFreeList = node->next;
    node->attributes = 0;
    RESET_PART_TRANSFORM(node);
    node->next = NULL;
    return head;
}

// func_0600B344
SpriteObject* CreateSpriteObject(
    u16 charBase, u16 clutBase, SaturnSpriteImage* images, s32 maxParts) {
    SpriteObject* obj;
    SpritePart* head;

    obj = AllocSpriteObject();
    if (obj == NULL) {
        return NULL;
    }

    head = AllocSpriteParts(maxParts);
    if (head == NULL) {
        obj->next = g_SpriteObjectFreeList;
        g_SpriteObjectFreeList = obj;
        g_SpriteObjectsInUse--;
        return NULL;
    }

    obj->charBase = charBase;
    obj->clutBase = clutBase;
    obj->images = images;
    obj->parts = head;
    obj->next = NULL;

    if (g_SpriteListTail == NULL) {
        g_SpriteListTail = obj;
        g_SpriteListHead = obj;
    } else {
        g_SpriteListTail->next = obj;
        g_SpriteListTail = obj;
    }
    g_SpriteListCount++;
    return obj;
}

void DestroySpriteObject(SpriteObject* obj) {
    SpriteObject* prev;
    SpritePart* firstPart;
    SpritePart* lastPart;
    SpritePart* next;

    if (g_SpriteListCount > 0) {
        if (g_SpriteListHead == obj) {
            g_SpriteListHead = obj->next;
            prev = NULL;
        } else {
            prev = g_SpriteListHead;
            for (; prev->next != obj; prev = prev->next) {
            }
            prev->next = obj->next;
        }
        if (g_SpriteListTail == obj) {
            g_SpriteListTail = prev;
        }
        firstPart = obj->parts;
        next = firstPart->next;
        lastPart = firstPart;
        while (next != NULL) {
            lastPart = lastPart->next;
            g_SpritePartsInUse--;
            next = lastPart->next;
        }
        g_SpritePartsInUse--;
        lastPart->next = g_SpritePartFreeList;
        g_SpritePartFreeList = firstPart;
        obj->next = g_SpriteObjectFreeList;
        g_SpriteObjectFreeList = obj;
        g_SpriteObjectsInUse--;
        g_SpriteListCount--;
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600B4C4, func_0600B4C4);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600B954, func_0600B954);

void func_0600E5A4(MthXy* arg0, s16 angle);
void func_0600BCE0(s32* mtx, s16 angle);

s32 func_0600BA24(
    SprSpCmd* cmd, SpriteObject* obj, SpritePart* part, MthXy* arg3) {
    s32 m[4];
    SaturnSpriteImage sp10;
    MthXy offset;
    MthXy pos;
    s32 attributes;
    s16 angle;
    u16 flags;
    s16 min;
    s16 max;
    s16 rotate;
    u32 base;
    u8 scale;
    s32 ret;

    flags = obj->flags;
    pos = *arg3;

    attributes = part->attributes;
    sp10 = obj->images[part->imageIndex];
    m[1] = m[2] = 0;
    ret = 1;

    if (flags & 0x40) {
        scale = obj->scaleX;
    } else {
        scale = 0x40;
    }
    if (scale == 0x40) {
        m[0] = (sp10.storedWidth * scale) * 0x400;
        offset.x = (part->offsetX * scale) * 0x400;
    } else {
        m[0] = (sp10.storedWidth * scale) * 0x400;
        offset.x = (part->offsetX * scale) * 0x400;
    }

    if (flags & 0x40) {
        scale = obj->scaleY;
    } else {
        scale = 0x40;
    }
    if (scale == 0x40) {
        m[3] = (sp10.storedHeight * scale) * 0x400;
        offset.y = (part->offsetY * scale) * 0x400;
    } else {
        m[3] = (sp10.storedHeight * scale) * 0x400;
        offset.y = (part->offsetY * scale) * 0x400;
    }

    if (flags & 0x40) {
        rotate = obj->rotate;
    } else {
        rotate = 0;
    }
    angle = part->rotate + rotate;
    if (rotate != 0) {
        func_0600E5A4(&offset, rotate);
    }
    if (angle != 0) {
        func_0600BCE0(m, angle);
    }

    if (flags & 0x10) {
        m[0] = -m[0];
        m[2] = -m[2];
        pos.x -= offset.x;
    } else {
        pos.x += offset.x;
    }

    if (flags & 0x20) {
        m[1] = -m[1];
        m[3] = -m[3];
        pos.y -= offset.y;
    } else {
        pos.y += offset.y;
    }

    base = pos.x - m[2] + 0x8000;
    cmd->ax = (base - m[0]) / 0x10000;
    cmd->bx = (base + m[0]) / 0x10000;

    base = pos.x + m[2] + 0x8000;
    cmd->cx = (base + m[0]) / 0x10000;
    cmd->dx = (base - m[0]) / 0x10000;

    if (m[2] > 0) {
        min = (cmd->ax > cmd->bx) ? cmd->bx : cmd->ax;
        max = (cmd->cx < cmd->dx) ? cmd->dx : cmd->cx;
    } else {
        min = (cmd->cx > cmd->dx) ? cmd->dx : cmd->cx;
        max = (cmd->ax < cmd->bx) ? cmd->bx : cmd->ax;
    }

    if (max < 0 || min >= 0x140) {
        ret = 0;
    } else {
        base = pos.y - m[3] + 0x8000;
        cmd->ay = (base - m[1]) / 0x10000;
        cmd->by = (base + m[1]) / 0x10000;

        base = pos.y + m[3] + 0x8000;
        cmd->cy = (base + m[1]) / 0x10000;
        cmd->dy = (base - m[1]) / 0x10000;

        if (m[3] > 0) {
            min = (cmd->ay > cmd->by) ? cmd->by : cmd->ay;
            max = (cmd->cy < cmd->dy) ? cmd->dy : cmd->cy;
        } else {
            min = (cmd->cy > cmd->dy) ? cmd->dy : cmd->cy;
            max = (cmd->ay < cmd->by) ? cmd->by : cmd->ay;
        }

        if (max < 0 || min >= 0xF0) {
            ret = 0;
        } else {
            cmd->control = (attributes & 0x30) | 0x1002;
        }
    }

    return ret;
}

void func_0600BCE0(s32* mtx, s16 angle) {
    Fixed32 s, c;
    s32 cosv;
    s32 sinv;
    s32 axis;

    rsincos(angle, &s, &c);
    cosv = c;
    sinv = s;
    axis = mtx[0];
    c = cosv * 0x10;
    s = sinv * 0x10;
    mtx[0] = MTH_Mul(c, axis);
    mtx[1] = MTH_Mul(s, axis);
    axis = mtx[3];
    mtx[2] = -MTH_Mul(s, axis);
    mtx[3] = MTH_Mul(c, axis);
}

extern SprGourTbl* SpGourTbl;

// func_0600BD4C
SprGourTbl* GetSpriteObjectGourTbl(SpriteObject* obj) {
    return &SpGourTbl[obj->slotAndStreamId >> 8];
}

// original name: Odma
void func_0600BD68(void) {
    UNK0605D910* var_r9;
    u8 var_r11;
    s32 i;
    SpriteObject* node;

    node = g_SpriteListHead;
    func_0600A088();
    func_0600A77C(0, 0, NULL);
    var_r9 = &DAT_0605D910[0];
    var_r11 = 4;
    for (i = 0; i < 2; i++) {
        if (var_r9->unk10 != 0) {
            var_r9->unk10 = 0;
            func_0600A77C(0, var_r11, DAT_06064650[0]->images);
        }
        if (DAT_060579A4 == 0) {
            break;
        }
        var_r9++;
        var_r11 |= 0x10;
    }
    while (node != NULL) {
        if (!(node->flags & 8) &&
            (node->flags & (FLAG_UNK_2000 | FLAG_UNK_1000 | FLAG_UNK_800 |
                            FLAG_UNK_400 | FLAG_UNK_200 | FLAG_DEAD))) {
            func_0600B4C4(node);
        }
        node = node->next;
    }
}

// original name: AllocGameSprite
void AllocGameSprite(s32 arg0) {
    if (arg0 == 1 || arg0 == 2) {
        func_0600BEA8();
        func_0600BF08();
        func_0600BF38();
    } else {
        func_0600BEA8();
        func_0600BF08();
        func_0600BF38();
        func_0600BF8C();
        func_0600BFD8();
    }
    func_0600C18C();
}

void func_0600BE7C(void) {
    func_0600BEA8();
    func_0600BF08();
    func_0600C18C();
}

void func_0600BEA8(void) {
    XyInt size;
    Unk0605DB60* entry;
    s32 i;

    size.x = 0x80;
    size.y = 0x40;
    AllocSpriteCharVram(8, 0, &size, NULL);

    entry = DAT_0605DB60;

    for (i = 0; i < 0x20; i++) {
        entry->unk8 = -1;
        entry->unkA = -1;
        entry->unkC = -1;
        entry->unkE = -1;
        entry++;
    }
}

void func_0600BF08(void) {
    XyInt size;

    size.x = 0x60;
    size.y = 0x80;
    AllocSpriteCharVram(8, 0, &size, NULL);
}

void func_0600BF38(void) {
    XyInt size;
    s32 i;

    size.x = 0x80;
    size.y = 0x50;
    for (i = 0; i < 8; i++) {
        AllocSpriteCharVram(8, 0, &size, NULL);
    }
    func_0600AB60();
}

void func_0600BF8C(void) {
    XyInt size;
    s32 i;

    size.x = 0x100;
    size.y = 0x80;
    for (i = 0; i < 2; i++) {
        AllocSpriteCharVram(8, 0, &size, NULL);
    }
}

void func_0600BFD8(void) {
    XyInt size;

    size.x = 0x100;
    size.y = 0xA0;
    AllocSpriteCharVram(8, 0, &size, NULL);
}

void func_0600C00C(void) {
    SaturnSpriteResource* bank;
    s32 i;

    DAT_06064650[0]->allocationIndex = 3;
    if (g_PlayableCharacter == 0) {
        DAT_06064650[3]->allocationIndex = 3;
        DAT_06064650[2]->allocationIndex = 3;
        DAT_06064650[4]->allocationIndex = 3;
    }
    if (g_PlayableCharacter == 1 || g_PlayableCharacter == 2) {
        DAT_0605BECA = 10;
    } else {
        DAT_0605BECA = 13;
    }
    for (i = 5; (bank = DAT_06064650[i]) != NULL; i++) {
        if (bank->palettes == NULL) {
            continue;
        }
        if (bank->images == NULL) {
            continue;
        }
        if (bank->flags & FLAG_UNK_4000) {
            bank->allocationIndex =
                ((u16(*)())func_0600AE30)(NULL, bank->images, 0);
        } else {
            bank->allocationIndex =
                ((u16(*)())func_0600AE30)(NULL, bank->images, 8);
        }
    }
    DAT_06038FD4 = DAT_0605BECA;
}

void func_0600C0C4(s32 arg0) {
    if (arg0 == 0) {
        DAT_0605BECA = 10;
        DAT_060645D4[0]->allocationIndex = 10;
    } else {
        DAT_0605BECA = 11;
        DAT_06064670[0]->allocationIndex = 11;
    }
}

void func_0600C0FC(void) { DAT_060645D0[0]->allocationIndex = 12; }

void func_0600C114(void) {
    SaturnSpriteResource* bank;
    s32 i;

    DAT_0605BECA = DAT_06038FD4;
    for (i = 0; (bank = DAT_060645EC[i]) != NULL; i++) {
        if (bank->palettes == NULL) {
            continue;
        }
        if (bank->images == NULL) {
            continue;
        }
        if (bank->flags & FLAG_UNK_4000) {
            bank->allocationIndex =
                ((u16(*)())func_0600AE30)(NULL, bank->images, 0);
        } else {
            bank->allocationIndex =
                ((u16(*)())func_0600AE30)(NULL, bank->images, 8);
        }
    }
}

void func_0600C18C(void) { DAT_0605AEA8 = 0x10; }

void func_0600C1A0(void) {
    SaturnSpriteResource* entry;
    s32 i, j;

    if (g_PlayableCharacter == 1 || g_PlayableCharacter == 2) {
        DAT_0605AEA8 = 0x30;
    } else {
        DAT_0605AEA8 = 0xA0;
    }
    DAT_0605AEB0 = 0;

    for (i = 0; i < 5; i++) {
        entry = DAT_06064650[i];
        if (entry->palettes != NULL) {
            entry->flags = func_0600AEE4(entry->palettes);
        }
    }

    for (j = 5; (entry = DAT_06064650[j]) != NULL; j++) {
        if (entry->palettes != NULL) {
            entry->flags = func_0600AEE4(entry->palettes);
        }
    }

    DAT_06038FD6 = DAT_0605AEA8;
    DAT_06038FD8 = DAT_0605AEB0;
}

void func_0600C254(void) {
    u16 prev;
    SaturnSpriteResource* bank;

    prev = DAT_0605AEA8;
    DAT_0605AEA8 = 0x90;
    bank = DAT_060645D0[0];
    bank->flags = func_0600AEE4(bank->palettes);
    DAT_0605AEA8 = prev;
}

void func_0600C298(s32 arg0) {
    u16 prev;
    SaturnSpriteResource* bank;

    prev = DAT_0605AEA8;
    if (arg0 == 0) {
        DAT_0605AEA8 = 0x30;
        bank = DAT_060645D4[0];
    } else {
        DAT_0605AEA8 = 0x60;
        bank = DAT_06064670[0];
    }
    bank->flags = func_0600AEE4(bank->palettes);
    DAT_0605AEA8 = prev;
}

static u16 LookupTblNoToVram(u16 arg0) {
    if (arg0 & 0x4000) {
        return ((u16(*)())LocalLookupTblNoToVram)(arg0 & 0xFFF);
    } else {
        return SPR_2LookupTblNoToVram(arg0 & 0xFFF);
    }
}

// original name: SetLocalPalData
void SetLocalPalData(void) {
    SaturnSpriteResource* bank;
    s32 i;

    DAT_0605AEA8 = DAT_06038FD6;
    DAT_0605AEB0 = DAT_06038FD8;
    for (i = 0; (bank = DAT_060645EC[i]) != NULL; i++) {
        if (bank->palettes == NULL) {
            continue;
        }
        bank->flags = func_0600AEE4(bank->palettes);
    }
    DAT_06038DBC =
        VRAM_ADDR +
        LookupTblNoToVram(g_SaturnSharedSpriteBank0Resource.flags + 15) * 8;
}

s32 func_0600C3A8(u16* arg0, u16* arg1, u16* arg2, u16* arg3) {
    s32 ret;

    ret = 1;
    switch (DAT_06038FDC) {
    case 0:
        func_0600C518(arg0, arg1, 0x140, 0x140);
        func_0600C628(arg2, 0x12C);
        func_0600C880(0xF000, arg3, 0x4600);
        DAT_06038FDC++;
        break;

    case 1:
        func_0600C518(arg0, arg1, 0x140, 0x140);
        func_0600C628(arg2, 0x12C);
        func_0600C880(0xF000, arg3, 0x4600);
        DAT_06038FDC++;
        ret = 0;
        break;
    }
    return ret;
}

// original name: RequestItemTrans
s32 LoadEquipIcon(s32 index, s32 equipIcon, s32 palette) {
    s32 col, row;
    Unk0605DB60* entry;

    if (index >= 0x20U) {
        return 0;
    }
    entry = &DAT_0605DB60[index];
    if (entry->unkC != equipIcon) {
        col = ((equipIcon % 3) * 0x40) + 0x140;
        row = equipIcon / 3;
        entry->unk0 = func_0600CB04(col, row);
    }
    if (entry->unkE != palette) {
        col = ((palette % 12) * 0x10) + 0x140;
        row = (palette / 12) + 0x6C;
        entry->unk4 = func_0600CB04(col, row);
    }
    if (DAT_0605C6E4 == 0) {
        entry->unk8 = equipIcon;
        entry->unkA = palette;
    }
    entry->unkC = equipIcon;
    entry->unkE = palette;
    return 1;
}

void func_0600C518(u16* charSrc, u16* palSrc, s32 charRows, s32 palRows) {
    u16* dst;
    s32 chunks;
    s32 i;

    chunks = charRows / 3;
    dst = func_0600CB04(0x140, 0);

    for (i = 0; i < chunks; i++) {
        DmaScroll(charSrc, dst, 0x180);
        dst += 0x200;
        charSrc += 0xC0;
        charRows -= 3;
    }

    if (charRows > 0) {
        DMA_CpuMemCopy2(dst, charSrc, charRows * 0x40);
        while (DMA_CpuResult() == DMA_CPU_BUSY) {
        }
    }

    chunks = palRows / 12;
    dst = func_0600CB04(0x140, 0x6C);

    for (i = 0; i < chunks; i++) {
        DmaScroll(palSrc, dst, 0x180);
        dst += 0x200;
        palSrc += 0xC0;
        palRows -= 12;
    }

    if (palRows > 0) {
        DMA_CpuMemCopy2(dst, palSrc, palRows * 0x10);
        while (DMA_CpuResult() == DMA_CPU_BUSY) {
        }
    }
}

void func_0600C628(u16* src, s32 count) {
    s32 i;
    u16* dst;

    count = (count + 11) / 12;
    dst = func_0600CB04(0x140, 0x87);
    for (i = 0; i < count; i++) {
        DmaScroll(src, dst, 0x180);
        dst += 0x200;
        src += 0xC0;
    }
}

void func_0600C6AC(u16* arg0, u16* arg1) {
    func_0600C880(0x9D * 0x200 + 0x100, arg1, 0x240);
    func_0600C880(0x9F * 0x200 + 0x0, arg0, 0x2980);
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600C6E4, func_0600C6E4);

// original name: SetGameoverToFrameBuffer
void SetGameoverToFrameBuffer(u16* arg0, u16* arg1) {
    s32 offset;

    offset = 0xB4 * 0x200 + 0x0;
    offset = func_0600C880(offset, arg1, 0x20);
    func_0600C880(offset, arg0, 0x1400);
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600C818, func_0600C818);

s32 func_0600C880(s32 offset, u16* src, u32 len) {
    s32 col0, row0;
    s32 col1, row1;
    u16* dst;
    s32 rows;
    s32 cnt;

    if ((offset + len) > (0xC0 * 0x200)) {
        return -1;
    }
    offset >>= 1;
    len >>= 1;

    row0 = offset / 0xC0;
    col0 = 0x140 + offset % 0xC0;

    dst = func_0600CB04(col0, row0);

    cnt = 0x200 - col0;

    offset += len;

    row1 = offset / 0xC0;
    col1 = 0x140 + offset % 0xC0;

    rows = row1 - row0;
    while (rows > 0) {
        if (cnt != 0) {
            DMA_CpuMemCopy2(dst, src, cnt);
            while (DMA_CpuResult() == DMA_CPU_BUSY) {
            }
        }
        src += cnt;
        dst += 0x140 + cnt;
        cnt = 0xC0;
        rows--;
    }
    cnt += col1 - 0x200;
    if (cnt > 0) {
        DMA_CpuMemCopy2(dst, src, cnt);
        while (DMA_CpuResult() == DMA_CPU_BUSY) {
        }
    }
    return offset * 2;
}

s32 func_0600C99C(u16* dst, s32 offset, u32 len) {
    s32 col0, row0;
    s32 col1, row1;
    u16* src;
    s32 rows;
    s32 cnt;

    if ((offset + len) > (0xC0 * 0x200)) {
        return -1;
    }
    offset >>= 1;
    len >>= 1;

    row0 = offset / 0xC0;
    col0 = 0x140 + offset % 0xC0;

    src = func_0600CB04(col0, row0);

    cnt = 0x200 - col0;

    offset += len;

    row1 = offset / 0xC0;
    col1 = 0x140 + offset % 0xC0;

    rows = row1 - row0;
    while (rows > 0) {
        if (cnt != 0) {
            DMA_CpuMemCopy2(dst, src, cnt);
            while (DMA_CpuResult() == DMA_CPU_BUSY) {
            }
        }
        src += 0x140 + cnt;
        dst += cnt;
        cnt = 0xC0;
        rows--;
    }
    cnt += col1 - 0x200;
    if (cnt > 0) {
        DMA_CpuMemCopy2(dst, src, cnt);
        while (DMA_CpuResult() == DMA_CPU_BUSY) {
        }
    }
    return offset * 2;
}

// original name: ClearFrameBuffer
void ClearFrameBuffer(u16 clearColor) {
    u16* ptr;
    s32 col, row;

    for (row = 0; row < 0xF0; row++) {
        ptr = func_0600CB04(0, row);
        for (col = 0; col < 0x140; col++) {
            HW_STORE(ptr++, clearColor);
        }
    }
}

u16* func_0600CB04(s32 col, s32 row) {
    u16* base = (u16*)FBUF_ADDR;

    return &base[0x200 * row + col];
}

u16* func_0600CB20(s32 offset) {
    s32 row;
    s32 col;

    offset >>= 1;
    row = offset / 0xC0;
    col = 0x140 + offset % 0xC0;
    return func_0600CB04(col, row);
}

// SPLIT HERE

const char DAT_0600CB68[] = "DRACULAX_";

s32 Crc32(s32 len, u8* data) {
    u16 i;
    u16 bit;
    u32 crc;

    crc = -1;
    for (i = 0; i < len; i++) {
        crc ^= data[i];
        for (bit = 0; bit < 8; bit++) {
            if (crc & 1) {
                crc = (crc >> 1) ^ 0xEDB88320;
            } else {
                crc = crc >> 1;
            }
        }
    }
    return ~crc;
}

// original name: ASYS_RESET_ENA
void func_0600CBCC(void) {
    DAT_0605DD61 = 0;
    PER_SMPC_RES_ENA();
}

// original name: ASYS_RESET_DIS
void func_0600CC14(void) {
    DAT_0605DD61 = 1;
    PER_SMPC_RES_DIS();
}

void InitBackupRam(void) {
    s8 i;
    s8 device;

    g_WorkBuffer.save.unk5 = -1;
    g_WorkBuffer.save.unk4 = 0;
    DAT_0605DD60 = 0;

    func_0600CC14();

    BUP_Init(DAT_0605DDD0, DAT_06002000, DAT_0605DD90);

    func_0600CBCC();

    g_GameClearFlag = 0;

    for (device = 0; device < 2; device++) {
        for (i = 1; i < 6; i++) {
            if (func_0600D028(device, i) == 0) {
                if (g_WorkBuffer.save.unk100C != 0) {
                    g_GameClearFlag = g_WorkBuffer.save.unk100C;
                }
            }
        }
    }
}

// original name: ABup_CheckRam
s32 func_0600CD70(void) {
    BupStat sttb;
    s32 status;
    s32 result;

    InitBackupRam();
    func_0600CC14();

    if (DAT_0605DD90[0].unit_id == 1) {
        status = BUP_Stat(0, 0, &sttb);
        result = 0;
        if (status == BUP_UNFORMAT) {
            result = BUP_UNFORMAT;
        }
    } else {
        result = 1;
    }

    func_0600CBCC();
    return result;
}

s32 func_0600CE1C(void) {
    BupStat sttb;
    s32 status;
    s32 result;

    InitBackupRam();
    func_0600CC14();

    if (DAT_0605DD90[1].unit_id == 2) {
        status = BUP_Stat(1, 0, &sttb);
        result = 0;
        if (status == BUP_UNFORMAT) {
            result = BUP_UNFORMAT;
        }
    } else {
        result = 1;
    }

    func_0600CBCC();
    return result;
}

s32 func_0600CED0(u32 device, s8 arg1) {
    char filename[12];
    s32 status;

    sprintf(filename, "%s%02d", DAT_06038FE0, arg1);
    status = BUP_Dir(device, filename, 1, &DAT_0605DDA0);
    if (status == BUP_NON) {
        return DAT_0605DDA0.date;
    }
    return 0;
}

extern char DAT_06038FE4[][4];

char* func_0600CF40(u32 device, s8 arg1) {
    char filename[12];
    BupDate date;
    u32 pdate;

    sprintf(filename, "%s%02d", DAT_06038FE0, arg1);
    pdate = func_0600CED0(device, arg1);
    if (pdate != 0) {
        BUP_GetDate(pdate, &date);
        sprintf(DAT_0605DD70, "%4d-%2d-%2d %s %2d:%02d", date.year + 1980,
                date.month, date.day, DAT_06038FE4[date.week], date.time,
                date.min);
    } else {
        DAT_0605DD70[0] = '\0';
    }
    return DAT_0605DD70;
}

s32 func_0600D028(u32 device, s8 arg1) {
    char filename[12];
    s32 status;

    sprintf(filename, "%s%02d", DAT_06038FE0, arg1);
    func_0600CC14();
    status = BUP_Read(device, filename, &g_WorkBuffer.save);
    func_0600CBCC();
    return status;
}

s32 func_0600D0DC(void) {
    BupDate date;

    date.year = (u8)((u16)(DAT_06057F60[6] >> 4) * 1000 +
                     (u16)(DAT_06057F60[6] & 0x0F) * 100 +
                     (u16)(DAT_06057F60[5] >> 4) * 10 +
                     (u16)(DAT_06057F60[5] & 0x0F) - 1980);
    date.month = DAT_06057F60[4] & 0x0F;
    date.day = (DAT_06057F60[3] >> 4) * 10 + (DAT_06057F60[3] & 0x0F);
    date.time = (DAT_06057F60[2] >> 4) * 10 + (DAT_06057F60[2] & 0x0F);
    date.min = (DAT_06057F60[1] >> 4) * 10 + (DAT_06057F60[1] & 0x0F);

    return BUP_SetDate(&date);
}

s8 func_0600D1A0(u32 device, s8 arg1) {
    char filename[12];
    s32 status;

    sprintf(filename, "%s%02d", DAT_06038FE0, arg1);
    func_0600CC14();
    status = BUP_Read(device, filename, &g_WorkBuffer.save);
    func_0600CBCC();
    if (status == 0) {
        status = LoadGameState();
    }
    return status;
}

extern char DAT_06039000[];

void SaveGameState(void);

s8 func_0600D264(u32 device, s8 arg1) {
    s32 date;
    s32 status;

    if (arg1 != 0) {
        SaveGameState();
        g_WorkBuffer.save.unk4 = device;
        g_WorkBuffer.save.unk5 = arg1;
        sprintf(DAT_0605DDA0.filename, "%s%02d", DAT_06038FE0, arg1);
        sprintf(DAT_0605DDA0.comment, DAT_06039000);
        DAT_0605DDA0.language = 0;
        date = func_0600D0DC();
        DAT_0605DDA0.date = date;
        g_WorkBuffer.save.unk8 = date;
        DAT_0605DDA0.datasize = 0x1124;
        func_0600CC14();
        status = BUP_Write(device, &DAT_0605DDA0, &g_WorkBuffer.save, 0);
        func_0600CBCC();
        return status;
    }
    return 3;
}

void func_0600D6C0(void);

s8 func_0600D370(u32 device, s8 arg1) {
    s32 date;
    s32 status;

    if (arg1 != 0) {
        func_0600D6C0();
        g_WorkBuffer.save.unk4 = device;
        g_WorkBuffer.save.unk5 = arg1;
        sprintf(DAT_0605DDA0.filename, "%s%02d", DAT_06038FE0, arg1);
        sprintf(DAT_0605DDA0.comment, DAT_06039000);
        DAT_0605DDA0.language = 0;
        date = func_0600D0DC();
        DAT_0605DDA0.date = date;
        g_WorkBuffer.save.unk8 = date;
        DAT_0605DDA0.datasize = 0x1124;
        func_0600CC14();
        status = BUP_Write(device, &DAT_0605DDA0, &g_WorkBuffer.save, 0);
        func_0600CBCC();
        return status;
    }
    return 3;
}

s8 func_0600D47C(u32 device, s8 arg1) {
    char filename[12];

    sprintf(filename, "%s%02d", DAT_06038FE0, arg1);
    return BUP_Verify(device, filename, &g_WorkBuffer.save);
}

s8 func_0600D4C4(u32 device, s8 arg1) {
    char filename[12];

    sprintf(filename, "%s%02d", DAT_06038FE0, arg1);
    return BUP_Delete(device, filename);
}

// 0x0600D508
void SaveGameState(void) {
    u16 i;

    g_WorkBuffer.save.unk10 = g_Status;
    g_WorkBuffer.save.unk35C = g_MenuNavigation;
    g_WorkBuffer.save.unk3A8 = g_Settings;
    g_WorkBuffer.save.unk4B8 = g_CurrentRoom;
    g_WorkBuffer.save.unk4CC = g_Tilemap;
    g_WorkBuffer.save.unk504 = D_8003C708;
    for (i = 0; i < 0x300; i++) {
        g_WorkBuffer.save.unk50C[i] = g_CastleFlags[i];
    }
    for (i = 0; i < 0x800; i++) {
        g_WorkBuffer.save.unk80C[i] = g_CastleMap[i];
    }
    g_WorkBuffer.save.unk100C = g_GameClearFlag;
    g_WorkBuffer.save.unk1010 = g_Servant;
    g_WorkBuffer.save.unk1014 = g_PlayableCharacter;
    g_WorkBuffer.save.unk1018 = DAT_0605CEAC;
    g_WorkBuffer.save.unk101C = g_RoomCount;
    g_WorkBuffer.save.unk1020 = g_randomNext;
    g_WorkBuffer.save.unk0 = ((s32(*)())Crc32)(0x1120, &g_WorkBuffer.save.unk4);
}

// original name: ABup_ChechsumSet
void func_0600D6C0(void) {
    g_WorkBuffer.save.unk0 = ((s32(*)())Crc32)(0x1120, &g_WorkBuffer.save.unk4);
}

// 0x0600D6EC
s32 LoadGameState(void) {
    u16 i;

    if (g_WorkBuffer.save.unk0 ==
        ((s32(*)())Crc32)(0x1120, &g_WorkBuffer.save.unk4)) {
        g_Status = g_WorkBuffer.save.unk10;
        g_MenuNavigation = g_WorkBuffer.save.unk35C;
        g_Settings = g_WorkBuffer.save.unk3A8;
        g_CurrentRoom = g_WorkBuffer.save.unk4B8;
        g_Tilemap = g_WorkBuffer.save.unk4CC;
        D_8003C708 = g_WorkBuffer.save.unk504;
        for (i = 0; i < 0x300; i++) {
            g_CastleFlags[i] = g_WorkBuffer.save.unk50C[i];
        }
        for (i = 0; i < 0x800; i++) {
            g_CastleMap[i] = g_WorkBuffer.save.unk80C[i];
        }
        g_GameClearFlag = g_WorkBuffer.save.unk100C;
        g_Servant = g_WorkBuffer.save.unk1010;
        g_PlayableCharacter = g_WorkBuffer.save.unk1014;
        DAT_0605CEAC = g_WorkBuffer.save.unk1018;
        g_RoomCount = g_WorkBuffer.save.unk101C;
        g_randomNext = g_WorkBuffer.save.unk1020;
        return 0;
    } else {
        return 8;
    }
}

#ifdef SATZ
void sotn_satz_boot_override(void);
#endif

void func_0600D8BC(void) {
    switch (DAT_0605cea0.unk0) {
    case 0:
        func_0600460C();
        func_06011CE4();
        DAT_0605cea0.unk0++;
        break;

    case 1:
        MoviePRGClear();
        ReadFileToAddr("GAME.PRG", &g_GameOvl);
        func_0601B1CC();
        DAT_0605cea0.unk0++;
        /* fallthrough */
    case 2:
        DAT_0605cea0.unk0++;
        break;

    case 3:
        PlaySfx(0xB00);
        DAT_0605cea0.unk0++;
        break;

    case 4:
        if ((u8)func_06012D88() == 0) {
            DAT_0605cea0.unk0++;
        }
        break;

    case 5:
        DAT_0605cea0.unk0++;
        if (DAT_0605D764 != 0) {
            PlaySfx(0xF0000006);
        } else {
            PlaySfx(0xF0000005);
        }
        break;

    case 6:
    case 7:
        if (DAT_06057F34 == 2) {
            func_06004F50(0x30);
            break;
        }
        switch (DAT_0605D7F8) {
        case 0:
            func_06004F50(6);
            break;

        case 1:
            DAT_06061dd0 = 0;
            g_CurrentRoom.stageID = 0x1F;
            D_8006C374 = 0x3F;
            g_PlayableCharacter = 1;
#ifdef SATZ
            sotn_satz_boot_override();
#endif
            func_06004F50(0x11);
            DAT_0605C104 = g_Servant;
            break;

        case 2:
            D_8006C374 = 0xA9;
            g_CurrentRoom.stageID = 0xB;
            g_CurrentRoom.unk4 = 1;
            g_CurrentRoom.unk8 = 1;
            D_8003C730 = 1;
            DAT_06061dd0 = 1;
            g_Tilemap.left = 0x20;
            g_Tilemap.top = 8;
            g_Tilemap.right = 0x24;
            g_Tilemap.bottom = 8;
            g_Tilemap.hSize = 5;
            g_Tilemap.vSize = 1;
            g_Tilemap.y = 0;
            g_Tilemap.x = 0;
            g_Tilemap.width = 0x640;
            g_Tilemap.height = 0x100;
            func_06004F50(0x11);
            DAT_0605C104 = g_Servant;
            break;

        case 3:
            func_06004F50(5);
            break;
        }
        DAT_0605D7F0 = false;
        break;
    }
}

// original name: MOVIE_PRG_CLEAR
#ifdef SATZ
void sotn_satz_clear_range(u32 start, u32 size);
void MoviePRGClear(void) { sotn_satz_clear_range(0x06066000, 0x9A000); }
#else
void MoviePRGClear(void) { memset(0x06066000, 0, 0x9A000); }
#endif

void func_0600DAB4(void) { InitPrimBuf(); }

// 0x0600DACC
void InitPrimBuf(void) {
    Primitive* prim;
    s32 i;

    memset(g_PrimBuf, 0, sizeof(Primitive) * 0x200);
    prim = &g_PrimBuf[0];
    for (i = 0; i < 0x200; i++, prim++) {
        prim->drawMode = -1;
        prim->unk1C = 0x100 + i;
    }
    DAT_06061DD4 = 0;
    g_unkGraphicsStruct.BottomCornerTextTimer = 0;
    g_unkGraphicsStruct.BottomCornerTextPrims = 0;
    HW_WRITE16(SCL_COLRAM_ADDR + 0xFE0, 0);
}

// 0x0600DB38
s32 AllocPrimitives(s32 type, s32 count) {
    s32 freeIndex;
    s32 var_r8;
    Primitive* sp10;
    Primitive* prim;
    s32 i, j;
    u16 var_r1;

    if ((DAT_06061DD4 + count) > 0x200) {
        return -1;
    }

    var_r1 = type & 0x8000 ? 4 : 0;

    switch (type & ~0x8000) {
    case 0:
        var_r8 = 0x1000;
        var_r1 |= 0x488;
        break;
    case 1:
        var_r8 = 0x1001;
        var_r1 |= 0x1488;
        break;
    case 2:
        var_r8 = 0x1002;
        var_r1 |= 0x1488;
        break;
    case 3:
        var_r8 = 0x1004;
        var_r1 |= 0x4C0;
        break;
    case 4:
        var_r8 = 0x1005;
        var_r1 |= 0x4C0;
        break;
    case 5:
        var_r8 = 0x1006;
        var_r1 |= 0x4C0;
        break;
    case 6:
        var_r8 = 0xF;
        var_r1 = 0;
        break;
    case 7:
        var_r8 = 0x1008;
        var_r1 = 0;
        break;
    case 8:
        var_r8 = 0x1009;
        var_r1 = 0;
        break;
    case 9:
        var_r8 = 0x100A;
        var_r1 = 0;
        break;
    }
    prim = &g_PrimBuf[0];
    sp10 = prim;
    j = 0;
    for (i = 0; i < count; i++) {
        for (; j < 0x200; j++, prim++) {
            // TODO: Cast is required here otherwise the compiler segfaults
            //
            // ~DRAW_DEFAULT evaluates to int -1, so comparing it with a u16
            // field is always false which crashes cc1
            if (prim->drawMode == (u16)~DRAW_DEFAULT) {
                memset(prim, 0, 0x1C);
                prim->drawMode = DRAW_DEFAULT;
                prim->type = var_r8;
                prim->unk4 = var_r1;
                if (i == 0) {
                    freeIndex = j;
                } else {
                    sp10->next = prim;
                }
                sp10 = prim;
                break;
            }
        }
    }
    DAT_06061DD4 += count;
    prim->next = NULL;
    return freeIndex;
}

// original name: free_effect
void FreePrimitives(s32 primIndex) {
    Primitive* prim;

    prim = &g_PrimBuf[primIndex];
    while (prim->next != NULL) {
        prim->drawMode = ~DRAW_DEFAULT;
        prim = prim->next;
        DAT_06061DD4--;
    }
    prim->drawMode = ~DRAW_DEFAULT;
    DAT_06061DD4--;
}

s32 func_0600DCF0(Primitive* prim) {
    Point16* pos;
    s32 visible;
    s32 i;

    visible = 0;
    pos = &prim->x0;

    for (i = 0; i < 4; i++) {
        s16 x = pos->x;
        s16 y = pos->y;
        if (x >= -0x20 && x < 0x160) {
            if (y >= -0x20 && y < 0x110) {
                visible = 1;
                break;
            }
        }
        pos++;
    }

    return visible;
}

s32 func_0600DD38(Primitive* prim) {
    Point16* pos;
    s32 visible;
    s32 i;

    visible = 0;
    pos = &prim->x0;

    for (i = 0; i < 2; i++) {
        s16 x = pos->x;
        s16 y = pos->y;
        if (x >= -0x20 && x < 0x160) {
            if (y >= -0x20 && y < 0x110) {
                visible = 1;
                break;
            }
        }
        pos += 2;
    }

    return visible;
}

s32 func_0600DD84(Primitive* prim) {
    u16 temp_r2;
    s16 x, y;
    s16 x2, y2;
    s32 visible;

    visible = 0;

    temp_r2 = prim->unkA;
    x = prim->x0;
    y = prim->y0;

    x2 = ((temp_r2 >> 8) << 3) + x;
    y2 = (temp_r2 & 0xFF) + y;

    if (x2 >= -0x20 && x < 0x160) {
        if (y2 >= -0x20 && y < 0x110) {
            visible = 1;
        }
    }
    return visible;
}

s32 func_0600DDD4(Primitive* prim) {
    Point16* pos;
    s32 visible;
    s32 i;

    visible = 0;
    pos = &prim->x0;

    for (i = 0; i < 2; i++) {
        s16 x = pos->x;
        s16 y = pos->y;
        if (x >= -0x20 && x < 0x160) {
            if (y >= -0x20 && y < 0x110) {
                visible = 1;
                break;
            }
        }
        pos++;
    }

    return visible;
}

s32 func_0600DE20(Primitive* prim) { return 0; }

s32 func_0600DE2C(Primitive* prim) { return 1; }

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f600DE38, func_0600DE38);

void func_0600DFC0(Primitive* prim, s16 x, s16 y) {
    prim->x0 += x;
    prim->x1 += x;
    prim->x2 += x;
    prim->x3 += x;
    prim->y0 += y;
    prim->y1 += y;
    prim->y2 += y;
    prim->y3 += y;
}

void func_0600E01C(Primitive* prim, s16 x, s16 y) {
    prim->x0 += x;
    prim->x2 += x;
    prim->y0 += y;
    prim->y2 += y;
}

void func_0600E050(Primitive* prim, s16 x, s16 y) {
    prim->x0 += x;
    prim->y0 += y;
}

void func_0600E070(Primitive* prim, s16 x, s16 y) {
    prim->x0 += x;
    prim->x1 += x;
    prim->y0 += y;
    prim->y1 += y;
}

void func_0600E0A4(Primitive* prim, s16 x, s16 y) {
    prim->unk4 += x;
    prim->unk8 += y;
}

void func_0600E0C4(Primitive* prim, s16 x, s16 y) {}

void func_0600E0D0(s16 x, s16 y, s16 x2, s16 y2) {
    Primitive* prim;
    s32 i;
    u16 mode;

    prim = &g_PrimBuf[0];

    for (i = 0; i < 0x200; i++) {
        mode = prim->drawMode;
        if (mode != 0xFFFF) {
            if (mode & 2) {
                DAT_0603908C[prim->type & 0xF](prim, x, y);
            } else if (mode & 0x200) {
                DAT_0603908C[prim->type & 0xF](prim, -x2, -y2);
            }
        }
        prim++;
    }
}

void func_0600E164(void) {
    SprSpCmd cmd;
    s32 count;

    count = DAT_0605CD5C;
    if (count != 0) {
        if (count > 0) {
            cmd.ax = cmd.dx = DAT_0605BEC0.x - (--count);
            cmd.bx = cmd.cx = DAT_0605BEC0.x;
        } else {
            cmd.ax = cmd.dx = 0;
            cmd.bx = cmd.cx = -count - 1;
        }
        cmd.control = 0x1004;
        cmd.drawMode = DRAW_MENU | DRAW_UNK_40;
        cmd.color = 0x67F0;
        cmd.ay = cmd.by = DAT_0605AEA0[0].y;
        cmd.cy = cmd.dy = DAT_0605BEC0.y;
        SPR_2Cmd(0x1FF, &cmd);
        DAT_0605AEAC++;
    }
}

const Uint16 DAT_0600E228[10] = {0};

const XyInt DAT_0600E23C = {0, 0};

void func_0600E240(XyInt* arg0) {
    MTH_InitialMatrix(&DAT_06061DF0, 2, DAT_060579A8);
    DAT_06061DE8.x = DAT_0600E23C.x;
    DAT_06061DE8.y = DAT_0600E23C.y;
    DAT_06057A08.x = -(arg0->x / 2);
    DAT_06057A08.y = -(arg0->y / 2);
    DAT_06057A0C.x = arg0->x + arg0->x / 2;
    DAT_06057A0C.y = arg0->y + arg0->y / 2;
}

// original name: RotTransCurMatrix_ps
void SetCurrentMatrixBinAngle(MthXyz* rot, MthXyz* pos) {
    s32 angle;

    MTH_ClearMatrix(&DAT_06061DF0);
    DAT_06061DF0.current->val[0][3] = pos->x;
    DAT_06061DF0.current->val[1][3] = pos->y;
    DAT_06061DF0.current->val[2][3] = pos->z;
    angle = rot->z & 0xFFF;
    if (angle != 0) {
        angle *= 360 * 16;
        if (angle >= MTH_FIXED(180)) {
            angle -= MTH_FIXED(360);
        }
        MTH_RotateMatrixZ(&DAT_06061DF0, angle);
    }
    angle = rot->y & 0xFFF;
    if (angle != 0) {
        angle *= 360 * 16;
        if (angle >= MTH_FIXED(180)) {
            angle -= MTH_FIXED(360);
        }
        MTH_RotateMatrixY(&DAT_06061DF0, angle);
    }
    angle = rot->x & 0xFFF;
    if (angle != 0) {
        angle *= 360 * 16;
        if (angle >= MTH_FIXED(180)) {
            angle -= MTH_FIXED(360);
        }
        MTH_RotateMatrixX(&DAT_06061DF0, angle);
    }
}

void func_0600E390(MthXyz* rot, MthXyz* pos) {
    MTH_ClearMatrix(&DAT_06061DF0);
    DAT_06061DF0.current->val[0][3] = pos->x;
    DAT_06061DF0.current->val[1][3] = pos->y;
    DAT_06061DF0.current->val[2][3] = pos->z;
    if (rot->z != 0) {
        MTH_RotateMatrixZ(&DAT_06061DF0, rot->z);
    }
    if (rot->y != 0) {
        MTH_RotateMatrixY(&DAT_06061DF0, rot->y);
    }
    if (rot->x != 0) {
        MTH_RotateMatrixX(&DAT_06061DF0, rot->x);
    }
}

void TransformNormals(MthXyz* src, MthXyz* dst, s32 count) {
    MthXyz unused;

    while (count > 0) {
        MTH_NormalTrans(DAT_06061DF0.current, src, dst);
        src++;
        dst++;
        count--;
    }
}

// 0x0600E450
void TransformAndProjectPoints(MthXyz* src, XyInt* dst, s32 count) {
    MthXyz point;

    while (count > 0) {
        MTH_CoordTrans(DAT_06061DF0.current, src, &point);
        point.z >>= 8;
        MTH_Pers2D(&point, &DAT_06061DE0, dst);
        dst->x += DAT_06061DE8.x;
        dst->y += DAT_06061DE8.y;
        src++;
        dst++;
        count--;
    }
}

// original name: CheckClipScreenArea
bool CheckClipScreenArea(XyInt* arg0) {
    if (arg0->x < DAT_06057A08.x || DAT_06057A0C.x < arg0->x ||
        arg0->y < DAT_06057A08.y || DAT_06057A0C.y < arg0->y) {
        return false;
    }
    return true;
}

void func_0600E51C(MthXy* arg0, s16 angle) {
    Fixed32 a;
    Fixed32 s, c;
    MthXy pos;

    a = MTH_IntToFixed(angle);
    c = MTH_Cos(a);
    s = MTH_Sin(a);

    pos = *arg0;
    arg0->x = MTH_Mul(c, pos.x) - MTH_Mul(s, pos.y);
    arg0->y = MTH_Mul(s, pos.x) + MTH_Mul(c, pos.y);
}

void func_0600E5A4(MthXy* arg0, s16 angle) {
    Fixed32 s, c;
    MthXy pos;

    rsincos(angle, &s, &c);
    c *= 0x10;
    s *= 0x10;

    pos = *arg0;
    arg0->x = MTH_Mul(c, pos.x) - MTH_Mul(s, pos.y);
    arg0->y = MTH_Mul(s, pos.x) + MTH_Mul(c, pos.y);
}

bool func_0600E61C(XyInt* p0, XyInt* p1, XyInt* p2) {
    s32 dx1 = p1->x - p0->x;
    s32 dx2 = p2->x - p0->x;
    s32 dy1 = p1->y - p0->y;
    s32 dy2 = p2->y - p0->y;

    return (dx1 * dy2) > (dy1 * dx2);
}

const s16 ratan_tbl[] = {
    0x000, 0x000, 0x001, 0x001, 0x002, 0x003, 0x003, 0x004, 0x005, 0x005, 0x006,
    0x007, 0x007, 0x008, 0x008, 0x009, 0x00A, 0x00A, 0x00B, 0x00C, 0x00C, 0x00D,
    0x00E, 0x00E, 0x00F, 0x00F, 0x010, 0x011, 0x011, 0x012, 0x013, 0x013, 0x014,
    0x015, 0x015, 0x016, 0x016, 0x017, 0x018, 0x018, 0x019, 0x01A, 0x01A, 0x01B,
    0x01B, 0x01C, 0x01D, 0x01D, 0x01E, 0x01F, 0x01F, 0x020, 0x021, 0x021, 0x022,
    0x022, 0x023, 0x024, 0x024, 0x025, 0x026, 0x026, 0x027, 0x028, 0x028, 0x029,
    0x029, 0x02A, 0x02B, 0x02B, 0x02C, 0x02D, 0x02D, 0x02E, 0x02F, 0x02F, 0x030,
    0x030, 0x031, 0x032, 0x032, 0x033, 0x034, 0x034, 0x035, 0x035, 0x036, 0x037,
    0x037, 0x038, 0x039, 0x039, 0x03A, 0x03B, 0x03B, 0x03C, 0x03C, 0x03D, 0x03E,
    0x03E, 0x03F, 0x040, 0x040, 0x041, 0x041, 0x042, 0x043, 0x043, 0x044, 0x045,
    0x045, 0x046, 0x047, 0x047, 0x048, 0x048, 0x049, 0x04A, 0x04A, 0x04B, 0x04C,
    0x04C, 0x04D, 0x04D, 0x04E, 0x04F, 0x04F, 0x050, 0x051, 0x051, 0x052, 0x052,
    0x053, 0x054, 0x054, 0x055, 0x056, 0x056, 0x057, 0x057, 0x058, 0x059, 0x059,
    0x05A, 0x05B, 0x05B, 0x05C, 0x05C, 0x05D, 0x05E, 0x05E, 0x05F, 0x060, 0x060,
    0x061, 0x061, 0x062, 0x063, 0x063, 0x064, 0x065, 0x065, 0x066, 0x066, 0x067,
    0x068, 0x068, 0x069, 0x06A, 0x06A, 0x06B, 0x06B, 0x06C, 0x06D, 0x06D, 0x06E,
    0x06E, 0x06F, 0x070, 0x070, 0x071, 0x072, 0x072, 0x073, 0x073, 0x074, 0x075,
    0x075, 0x076, 0x076, 0x077, 0x078, 0x078, 0x079, 0x07A, 0x07A, 0x07B, 0x07B,
    0x07C, 0x07D, 0x07D, 0x07E, 0x07E, 0x07F, 0x080, 0x080, 0x081, 0x082, 0x082,
    0x083, 0x083, 0x084, 0x085, 0x085, 0x086, 0x086, 0x087, 0x088, 0x088, 0x089,
    0x089, 0x08A, 0x08B, 0x08B, 0x08C, 0x08C, 0x08D, 0x08E, 0x08E, 0x08F, 0x090,
    0x090, 0x091, 0x091, 0x092, 0x093, 0x093, 0x094, 0x094, 0x095, 0x096, 0x096,
    0x097, 0x097, 0x098, 0x099, 0x099, 0x09A, 0x09A, 0x09B, 0x09C, 0x09C, 0x09D,
    0x09D, 0x09E, 0x09F, 0x09F, 0x0A0, 0x0A0, 0x0A1, 0x0A2, 0x0A2, 0x0A3, 0x0A3,
    0x0A4, 0x0A5, 0x0A5, 0x0A6, 0x0A6, 0x0A7, 0x0A8, 0x0A8, 0x0A9, 0x0A9, 0x0AA,
    0x0AB, 0x0AB, 0x0AC, 0x0AC, 0x0AD, 0x0AE, 0x0AE, 0x0AF, 0x0AF, 0x0B0, 0x0B0,
    0x0B1, 0x0B2, 0x0B2, 0x0B3, 0x0B3, 0x0B4, 0x0B5, 0x0B5, 0x0B6, 0x0B6, 0x0B7,
    0x0B8, 0x0B8, 0x0B9, 0x0B9, 0x0BA, 0x0BA, 0x0BB, 0x0BC, 0x0BC, 0x0BD, 0x0BD,
    0x0BE, 0x0BF, 0x0BF, 0x0C0, 0x0C0, 0x0C1, 0x0C1, 0x0C2, 0x0C3, 0x0C3, 0x0C4,
    0x0C4, 0x0C5, 0x0C6, 0x0C6, 0x0C7, 0x0C7, 0x0C8, 0x0C8, 0x0C9, 0x0CA, 0x0CA,
    0x0CB, 0x0CB, 0x0CC, 0x0CC, 0x0CD, 0x0CE, 0x0CE, 0x0CF, 0x0CF, 0x0D0, 0x0D0,
    0x0D1, 0x0D2, 0x0D2, 0x0D3, 0x0D3, 0x0D4, 0x0D4, 0x0D5, 0x0D6, 0x0D6, 0x0D7,
    0x0D7, 0x0D8, 0x0D8, 0x0D9, 0x0DA, 0x0DA, 0x0DB, 0x0DB, 0x0DC, 0x0DC, 0x0DD,
    0x0DE, 0x0DE, 0x0DF, 0x0DF, 0x0E0, 0x0E0, 0x0E1, 0x0E2, 0x0E2, 0x0E3, 0x0E3,
    0x0E4, 0x0E4, 0x0E5, 0x0E5, 0x0E6, 0x0E7, 0x0E7, 0x0E8, 0x0E8, 0x0E9, 0x0E9,
    0x0EA, 0x0EA, 0x0EB, 0x0EC, 0x0EC, 0x0ED, 0x0ED, 0x0EE, 0x0EE, 0x0EF, 0x0EF,
    0x0F0, 0x0F1, 0x0F1, 0x0F2, 0x0F2, 0x0F3, 0x0F3, 0x0F4, 0x0F4, 0x0F5, 0x0F6,
    0x0F6, 0x0F7, 0x0F7, 0x0F8, 0x0F8, 0x0F9, 0x0F9, 0x0FA, 0x0FB, 0x0FB, 0x0FC,
    0x0FC, 0x0FD, 0x0FD, 0x0FE, 0x0FE, 0x0FF, 0x0FF, 0x100, 0x101, 0x101, 0x102,
    0x102, 0x103, 0x103, 0x104, 0x104, 0x105, 0x105, 0x106, 0x106, 0x107, 0x108,
    0x108, 0x109, 0x109, 0x10A, 0x10A, 0x10B, 0x10B, 0x10C, 0x10C, 0x10D, 0x10D,
    0x10E, 0x10E, 0x10F, 0x110, 0x110, 0x111, 0x111, 0x112, 0x112, 0x113, 0x113,
    0x114, 0x114, 0x115, 0x115, 0x116, 0x116, 0x117, 0x117, 0x118, 0x119, 0x119,
    0x11A, 0x11A, 0x11B, 0x11B, 0x11C, 0x11C, 0x11D, 0x11D, 0x11E, 0x11E, 0x11F,
    0x11F, 0x120, 0x120, 0x121, 0x121, 0x122, 0x122, 0x123, 0x123, 0x124, 0x125,
    0x125, 0x126, 0x126, 0x127, 0x127, 0x128, 0x128, 0x129, 0x129, 0x12A, 0x12A,
    0x12B, 0x12B, 0x12C, 0x12C, 0x12D, 0x12D, 0x12E, 0x12E, 0x12F, 0x12F, 0x130,
    0x130, 0x131, 0x131, 0x132, 0x132, 0x133, 0x133, 0x134, 0x134, 0x135, 0x135,
    0x136, 0x136, 0x137, 0x137, 0x138, 0x138, 0x139, 0x139, 0x13A, 0x13A, 0x13B,
    0x13B, 0x13C, 0x13C, 0x13D, 0x13D, 0x13E, 0x13E, 0x13F, 0x13F, 0x140, 0x140,
    0x141, 0x141, 0x142, 0x142, 0x143, 0x143, 0x144, 0x144, 0x145, 0x145, 0x146,
    0x146, 0x147, 0x147, 0x148, 0x148, 0x149, 0x149, 0x14A, 0x14A, 0x14B, 0x14B,
    0x14C, 0x14C, 0x14D, 0x14D, 0x14E, 0x14E, 0x14E, 0x14F, 0x14F, 0x150, 0x150,
    0x151, 0x151, 0x152, 0x152, 0x153, 0x153, 0x154, 0x154, 0x155, 0x155, 0x156,
    0x156, 0x157, 0x157, 0x158, 0x158, 0x159, 0x159, 0x159, 0x15A, 0x15A, 0x15B,
    0x15B, 0x15C, 0x15C, 0x15D, 0x15D, 0x15E, 0x15E, 0x15F, 0x15F, 0x160, 0x160,
    0x161, 0x161, 0x161, 0x162, 0x162, 0x163, 0x163, 0x164, 0x164, 0x165, 0x165,
    0x166, 0x166, 0x167, 0x167, 0x168, 0x168, 0x168, 0x169, 0x169, 0x16A, 0x16A,
    0x16B, 0x16B, 0x16C, 0x16C, 0x16D, 0x16D, 0x16D, 0x16E, 0x16E, 0x16F, 0x16F,
    0x170, 0x170, 0x171, 0x171, 0x172, 0x172, 0x172, 0x173, 0x173, 0x174, 0x174,
    0x175, 0x175, 0x176, 0x176, 0x177, 0x177, 0x177, 0x178, 0x178, 0x179, 0x179,
    0x17A, 0x17A, 0x17B, 0x17B, 0x17B, 0x17C, 0x17C, 0x17D, 0x17D, 0x17E, 0x17E,
    0x17F, 0x17F, 0x17F, 0x180, 0x180, 0x181, 0x181, 0x182, 0x182, 0x182, 0x183,
    0x183, 0x184, 0x184, 0x185, 0x185, 0x186, 0x186, 0x186, 0x187, 0x187, 0x188,
    0x188, 0x189, 0x189, 0x189, 0x18A, 0x18A, 0x18B, 0x18B, 0x18C, 0x18C, 0x18C,
    0x18D, 0x18D, 0x18E, 0x18E, 0x18F, 0x18F, 0x18F, 0x190, 0x190, 0x191, 0x191,
    0x192, 0x192, 0x192, 0x193, 0x193, 0x194, 0x194, 0x195, 0x195, 0x195, 0x196,
    0x196, 0x197, 0x197, 0x197, 0x198, 0x198, 0x199, 0x199, 0x19A, 0x19A, 0x19A,
    0x19B, 0x19B, 0x19C, 0x19C, 0x19C, 0x19D, 0x19D, 0x19E, 0x19E, 0x19E, 0x19F,
    0x19F, 0x1A0, 0x1A0, 0x1A1, 0x1A1, 0x1A1, 0x1A2, 0x1A2, 0x1A3, 0x1A3, 0x1A3,
    0x1A4, 0x1A4, 0x1A5, 0x1A5, 0x1A5, 0x1A6, 0x1A6, 0x1A7, 0x1A7, 0x1A7, 0x1A8,
    0x1A8, 0x1A9, 0x1A9, 0x1A9, 0x1AA, 0x1AA, 0x1AB, 0x1AB, 0x1AB, 0x1AC, 0x1AC,
    0x1AD, 0x1AD, 0x1AD, 0x1AE, 0x1AE, 0x1AF, 0x1AF, 0x1AF, 0x1B0, 0x1B0, 0x1B1,
    0x1B1, 0x1B1, 0x1B2, 0x1B2, 0x1B3, 0x1B3, 0x1B3, 0x1B4, 0x1B4, 0x1B5, 0x1B5,
    0x1B5, 0x1B6, 0x1B6, 0x1B7, 0x1B7, 0x1B7, 0x1B8, 0x1B8, 0x1B8, 0x1B9, 0x1B9,
    0x1BA, 0x1BA, 0x1BA, 0x1BB, 0x1BB, 0x1BC, 0x1BC, 0x1BC, 0x1BD, 0x1BD, 0x1BD,
    0x1BE, 0x1BE, 0x1BF, 0x1BF, 0x1BF, 0x1C0, 0x1C0, 0x1C0, 0x1C1, 0x1C1, 0x1C2,
    0x1C2, 0x1C2, 0x1C3, 0x1C3, 0x1C4, 0x1C4, 0x1C4, 0x1C5, 0x1C5, 0x1C5, 0x1C6,
    0x1C6, 0x1C7, 0x1C7, 0x1C7, 0x1C8, 0x1C8, 0x1C8, 0x1C9, 0x1C9, 0x1CA, 0x1CA,
    0x1CA, 0x1CB, 0x1CB, 0x1CB, 0x1CC, 0x1CC, 0x1CC, 0x1CD, 0x1CD, 0x1CE, 0x1CE,
    0x1CE, 0x1CF, 0x1CF, 0x1CF, 0x1D0, 0x1D0, 0x1D0, 0x1D1, 0x1D1, 0x1D2, 0x1D2,
    0x1D2, 0x1D3, 0x1D3, 0x1D3, 0x1D4, 0x1D4, 0x1D4, 0x1D5, 0x1D5, 0x1D6, 0x1D6,
    0x1D6, 0x1D7, 0x1D7, 0x1D7, 0x1D8, 0x1D8, 0x1D8, 0x1D9, 0x1D9, 0x1D9, 0x1DA,
    0x1DA, 0x1DB, 0x1DB, 0x1DB, 0x1DC, 0x1DC, 0x1DC, 0x1DD, 0x1DD, 0x1DD, 0x1DE,
    0x1DE, 0x1DE, 0x1DF, 0x1DF, 0x1DF, 0x1E0, 0x1E0, 0x1E1, 0x1E1, 0x1E1, 0x1E2,
    0x1E2, 0x1E2, 0x1E3, 0x1E3, 0x1E3, 0x1E4, 0x1E4, 0x1E4, 0x1E5, 0x1E5, 0x1E5,
    0x1E6, 0x1E6, 0x1E6, 0x1E7, 0x1E7, 0x1E7, 0x1E8, 0x1E8, 0x1E8, 0x1E9, 0x1E9,
    0x1E9, 0x1EA, 0x1EA, 0x1EA, 0x1EB, 0x1EB, 0x1EB, 0x1EC, 0x1EC, 0x1ED, 0x1ED,
    0x1ED, 0x1EE, 0x1EE, 0x1EE, 0x1EF, 0x1EF, 0x1EF, 0x1F0, 0x1F0, 0x1F0, 0x1F1,
    0x1F1, 0x1F1, 0x1F2, 0x1F2, 0x1F2, 0x1F3, 0x1F3, 0x1F3, 0x1F4, 0x1F4, 0x1F4,
    0x1F4, 0x1F5, 0x1F5, 0x1F5, 0x1F6, 0x1F6, 0x1F6, 0x1F7, 0x1F7, 0x1F7, 0x1F8,
    0x1F8, 0x1F8, 0x1F9, 0x1F9, 0x1F9, 0x1FA, 0x1FA, 0x1FA, 0x1FB, 0x1FB, 0x1FB,
    0x1FC, 0x1FC, 0x1FC, 0x1FD, 0x1FD, 0x1FD, 0x1FE, 0x1FE, 0x1FE, 0x1FF, 0x1FF,
    0x1FF, 0x200, 0x200, 0x200, 0x200, 0x201, 0x201, 0x201, 0x202, 0x202, 0x202,
    0x203, 0x203, 0x203, 0x204, 0x204, 0x204,
};

s32 func_0600EE64(s32 arg0) { return MTH_Sqrt(arg0 << 4) >> 4; }

long ratan2(long dx, long dy) {
    long ret;

    while (dx <= -0x200000 || dx >= 0x200000 || dy <= -0x200000 ||
           dy >= 0x200000) {
        dy = dy >> 1;
        dx = dx >> 1;
    }

    if (dy == 0) {
        if (dx == 0) {
            return 0;
        }
        if (dx > 0) {
            return 0x400;
        } else {
            return 0xC00;
        }
    }

    if (dx >= 0) {
        if (dy > 0) {
            if (dy >= dx) {
                ret = 0x000 + ratan_tbl[(dx << 10) / dy];
            } else {
                ret = 0x400 - ratan_tbl[(dy << 10) / dx];
            }
        } else {
            if (-dy >= dx) {
                ret = 0x800 - ratan_tbl[(dx << 10) / -dy];
            } else {
                ret = 0x400 + ratan_tbl[(-dy << 10) / dx];
            }
        }
    } else {
        if (dy < 0) {
            if (-dy >= -dx) {
                ret = 0x800 + ratan_tbl[(-dx << 10) / -dy];
            } else {
                ret = 0xC00 - ratan_tbl[(-dy << 10) / -dx];
            }
        } else {
            if (dy >= -dx) {
                ret = 0x1000 - ratan_tbl[(-dx << 10) / dy];
            } else {
                ret = 0xC00 + ratan_tbl[(dy << 10) / -dx];
            }
        }
    }
    return ret;
}

const s16 rsin_tbl[] = {
    0x0000, 0x0006, 0x000C, 0x0012, 0x0019, 0x001F, 0x0025, 0x002B, 0x0032,
    0x0038, 0x003E, 0x0045, 0x004B, 0x0051, 0x0057, 0x005E, 0x0064, 0x006A,
    0x0071, 0x0077, 0x007D, 0x0083, 0x008A, 0x0090, 0x0096, 0x009D, 0x00A3,
    0x00A9, 0x00AF, 0x00B6, 0x00BC, 0x00C2, 0x00C8, 0x00CF, 0x00D5, 0x00DB,
    0x00E2, 0x00E8, 0x00EE, 0x00F4, 0x00FB, 0x0101, 0x0107, 0x010D, 0x0114,
    0x011A, 0x0120, 0x0127, 0x012D, 0x0133, 0x0139, 0x0140, 0x0146, 0x014C,
    0x0152, 0x0159, 0x015F, 0x0165, 0x016B, 0x0172, 0x0178, 0x017E, 0x0184,
    0x018B, 0x0191, 0x0197, 0x019D, 0x01A4, 0x01AA, 0x01B0, 0x01B6, 0x01BD,
    0x01C3, 0x01C9, 0x01CF, 0x01D6, 0x01DC, 0x01E2, 0x01E8, 0x01EF, 0x01F5,
    0x01FB, 0x0201, 0x0208, 0x020E, 0x0214, 0x021A, 0x0221, 0x0227, 0x022D,
    0x0233, 0x0239, 0x0240, 0x0246, 0x024C, 0x0252, 0x0259, 0x025F, 0x0265,
    0x026B, 0x0271, 0x0278, 0x027E, 0x0284, 0x028A, 0x0290, 0x0297, 0x029D,
    0x02A3, 0x02A9, 0x02AF, 0x02B6, 0x02BC, 0x02C2, 0x02C8, 0x02CE, 0x02D5,
    0x02DB, 0x02E1, 0x02E7, 0x02ED, 0x02F3, 0x02FA, 0x0300, 0x0306, 0x030C,
    0x0312, 0x0318, 0x031F, 0x0325, 0x032B, 0x0331, 0x0337, 0x033D, 0x0344,
    0x034A, 0x0350, 0x0356, 0x035C, 0x0362, 0x0368, 0x036F, 0x0375, 0x037B,
    0x0381, 0x0387, 0x038D, 0x0393, 0x0399, 0x03A0, 0x03A6, 0x03AC, 0x03B2,
    0x03B8, 0x03BE, 0x03C4, 0x03CA, 0x03D0, 0x03D7, 0x03DD, 0x03E3, 0x03E9,
    0x03EF, 0x03F5, 0x03FB, 0x0401, 0x0407, 0x040D, 0x0413, 0x041A, 0x0420,
    0x0426, 0x042C, 0x0432, 0x0438, 0x043E, 0x0444, 0x044A, 0x0450, 0x0456,
    0x045C, 0x0462, 0x0468, 0x046E, 0x0474, 0x047A, 0x0480, 0x0486, 0x048C,
    0x0492, 0x0498, 0x049E, 0x04A5, 0x04AB, 0x04B1, 0x04B7, 0x04BD, 0x04C3,
    0x04C9, 0x04CF, 0x04D5, 0x04DB, 0x04E0, 0x04E6, 0x04EC, 0x04F2, 0x04F8,
    0x04FE, 0x0504, 0x050A, 0x0510, 0x0516, 0x051C, 0x0522, 0x0528, 0x052E,
    0x0534, 0x053A, 0x0540, 0x0546, 0x054C, 0x0552, 0x0558, 0x055D, 0x0563,
    0x0569, 0x056F, 0x0575, 0x057B, 0x0581, 0x0587, 0x058D, 0x0593, 0x0599,
    0x059E, 0x05A4, 0x05AA, 0x05B0, 0x05B6, 0x05BC, 0x05C2, 0x05C7, 0x05CD,
    0x05D3, 0x05D9, 0x05DF, 0x05E5, 0x05EB, 0x05F0, 0x05F6, 0x05FC, 0x0602,
    0x0608, 0x060E, 0x0613, 0x0619, 0x061F, 0x0625, 0x062B, 0x0630, 0x0636,
    0x063C, 0x0642, 0x0648, 0x064D, 0x0653, 0x0659, 0x065F, 0x0664, 0x066A,
    0x0670, 0x0676, 0x067B, 0x0681, 0x0687, 0x068D, 0x0692, 0x0698, 0x069E,
    0x06A3, 0x06A9, 0x06AF, 0x06B5, 0x06BA, 0x06C0, 0x06C6, 0x06CB, 0x06D1,
    0x06D7, 0x06DC, 0x06E2, 0x06E8, 0x06ED, 0x06F3, 0x06F9, 0x06FE, 0x0704,
    0x070A, 0x070F, 0x0715, 0x071B, 0x0720, 0x0726, 0x072B, 0x0731, 0x0737,
    0x073C, 0x0742, 0x0748, 0x074D, 0x0753, 0x0758, 0x075E, 0x0763, 0x0769,
    0x076F, 0x0774, 0x077A, 0x077F, 0x0785, 0x078A, 0x0790, 0x0795, 0x079B,
    0x07A0, 0x07A6, 0x07AC, 0x07B1, 0x07B7, 0x07BC, 0x07C2, 0x07C7, 0x07CD,
    0x07D2, 0x07D7, 0x07DD, 0x07E2, 0x07E8, 0x07ED, 0x07F3, 0x07F8, 0x07FE,
    0x0803, 0x0809, 0x080E, 0x0813, 0x0819, 0x081E, 0x0824, 0x0829, 0x082E,
    0x0834, 0x0839, 0x083F, 0x0844, 0x0849, 0x084F, 0x0854, 0x085A, 0x085F,
    0x0864, 0x086A, 0x086F, 0x0874, 0x087A, 0x087F, 0x0884, 0x088A, 0x088F,
    0x0894, 0x0899, 0x089F, 0x08A4, 0x08A9, 0x08AF, 0x08B4, 0x08B9, 0x08BE,
    0x08C4, 0x08C9, 0x08CE, 0x08D3, 0x08D9, 0x08DE, 0x08E3, 0x08E8, 0x08EE,
    0x08F3, 0x08F8, 0x08FD, 0x0902, 0x0908, 0x090D, 0x0912, 0x0917, 0x091C,
    0x0921, 0x0927, 0x092C, 0x0931, 0x0936, 0x093B, 0x0940, 0x0945, 0x094B,
    0x0950, 0x0955, 0x095A, 0x095F, 0x0964, 0x0969, 0x096E, 0x0973, 0x0978,
    0x097D, 0x0982, 0x0987, 0x098D, 0x0992, 0x0997, 0x099C, 0x09A1, 0x09A6,
    0x09AB, 0x09B0, 0x09B5, 0x09BA, 0x09BF, 0x09C4, 0x09C9, 0x09CE, 0x09D3,
    0x09D7, 0x09DC, 0x09E1, 0x09E6, 0x09EB, 0x09F0, 0x09F5, 0x09FA, 0x09FF,
    0x0A04, 0x0A09, 0x0A0E, 0x0A12, 0x0A17, 0x0A1C, 0x0A21, 0x0A26, 0x0A2B,
    0x0A30, 0x0A35, 0x0A39, 0x0A3E, 0x0A43, 0x0A48, 0x0A4D, 0x0A51, 0x0A56,
    0x0A5B, 0x0A60, 0x0A65, 0x0A69, 0x0A6E, 0x0A73, 0x0A78, 0x0A7C, 0x0A81,
    0x0A86, 0x0A8B, 0x0A8F, 0x0A94, 0x0A99, 0x0A9D, 0x0AA2, 0x0AA7, 0x0AAC,
    0x0AB0, 0x0AB5, 0x0ABA, 0x0ABE, 0x0AC3, 0x0AC8, 0x0ACC, 0x0AD1, 0x0AD5,
    0x0ADA, 0x0ADF, 0x0AE3, 0x0AE8, 0x0AEC, 0x0AF1, 0x0AF6, 0x0AFA, 0x0AFF,
    0x0B03, 0x0B08, 0x0B0C, 0x0B11, 0x0B15, 0x0B1A, 0x0B1F, 0x0B23, 0x0B28,
    0x0B2C, 0x0B31, 0x0B35, 0x0B3A, 0x0B3E, 0x0B42, 0x0B47, 0x0B4B, 0x0B50,
    0x0B54, 0x0B59, 0x0B5D, 0x0B62, 0x0B66, 0x0B6A, 0x0B6F, 0x0B73, 0x0B78,
    0x0B7C, 0x0B80, 0x0B85, 0x0B89, 0x0B8D, 0x0B92, 0x0B96, 0x0B9A, 0x0B9F,
    0x0BA3, 0x0BA7, 0x0BAC, 0x0BB0, 0x0BB4, 0x0BB8, 0x0BBD, 0x0BC1, 0x0BC5,
    0x0BCA, 0x0BCE, 0x0BD2, 0x0BD6, 0x0BDA, 0x0BDF, 0x0BE3, 0x0BE7, 0x0BEB,
    0x0BEF, 0x0BF4, 0x0BF8, 0x0BFC, 0x0C00, 0x0C04, 0x0C08, 0x0C0D, 0x0C11,
    0x0C15, 0x0C19, 0x0C1D, 0x0C21, 0x0C25, 0x0C29, 0x0C2D, 0x0C31, 0x0C36,
    0x0C3A, 0x0C3E, 0x0C42, 0x0C46, 0x0C4A, 0x0C4E, 0x0C52, 0x0C56, 0x0C5A,
    0x0C5E, 0x0C62, 0x0C66, 0x0C6A, 0x0C6E, 0x0C72, 0x0C76, 0x0C79, 0x0C7D,
    0x0C81, 0x0C85, 0x0C89, 0x0C8D, 0x0C91, 0x0C95, 0x0C99, 0x0C9D, 0x0CA0,
    0x0CA4, 0x0CA8, 0x0CAC, 0x0CB0, 0x0CB4, 0x0CB7, 0x0CBB, 0x0CBF, 0x0CC3,
    0x0CC7, 0x0CCA, 0x0CCE, 0x0CD2, 0x0CD6, 0x0CD9, 0x0CDD, 0x0CE1, 0x0CE5,
    0x0CE8, 0x0CEC, 0x0CF0, 0x0CF3, 0x0CF7, 0x0CFB, 0x0CFE, 0x0D02, 0x0D06,
    0x0D09, 0x0D0D, 0x0D11, 0x0D14, 0x0D18, 0x0D1C, 0x0D1F, 0x0D23, 0x0D26,
    0x0D2A, 0x0D2D, 0x0D31, 0x0D35, 0x0D38, 0x0D3C, 0x0D3F, 0x0D43, 0x0D46,
    0x0D4A, 0x0D4D, 0x0D51, 0x0D54, 0x0D58, 0x0D5B, 0x0D5F, 0x0D62, 0x0D65,
    0x0D69, 0x0D6C, 0x0D70, 0x0D73, 0x0D77, 0x0D7A, 0x0D7D, 0x0D81, 0x0D84,
    0x0D87, 0x0D8B, 0x0D8E, 0x0D91, 0x0D95, 0x0D98, 0x0D9B, 0x0D9F, 0x0DA2,
    0x0DA5, 0x0DA9, 0x0DAC, 0x0DAF, 0x0DB2, 0x0DB6, 0x0DB9, 0x0DBC, 0x0DBF,
    0x0DC2, 0x0DC6, 0x0DC9, 0x0DCC, 0x0DCF, 0x0DD2, 0x0DD5, 0x0DD9, 0x0DDC,
    0x0DDF, 0x0DE2, 0x0DE5, 0x0DE8, 0x0DEB, 0x0DEE, 0x0DF2, 0x0DF5, 0x0DF8,
    0x0DFB, 0x0DFE, 0x0E01, 0x0E04, 0x0E07, 0x0E0A, 0x0E0D, 0x0E10, 0x0E13,
    0x0E16, 0x0E19, 0x0E1C, 0x0E1F, 0x0E22, 0x0E25, 0x0E28, 0x0E2B, 0x0E2D,
    0x0E30, 0x0E33, 0x0E36, 0x0E39, 0x0E3C, 0x0E3F, 0x0E42, 0x0E44, 0x0E47,
    0x0E4A, 0x0E4D, 0x0E50, 0x0E53, 0x0E55, 0x0E58, 0x0E5B, 0x0E5E, 0x0E60,
    0x0E63, 0x0E66, 0x0E69, 0x0E6B, 0x0E6E, 0x0E71, 0x0E74, 0x0E76, 0x0E79,
    0x0E7C, 0x0E7E, 0x0E81, 0x0E84, 0x0E86, 0x0E89, 0x0E8B, 0x0E8E, 0x0E91,
    0x0E93, 0x0E96, 0x0E98, 0x0E9B, 0x0E9E, 0x0EA0, 0x0EA3, 0x0EA5, 0x0EA8,
    0x0EAA, 0x0EAD, 0x0EAF, 0x0EB2, 0x0EB4, 0x0EB7, 0x0EB9, 0x0EBC, 0x0EBE,
    0x0EC0, 0x0EC3, 0x0EC5, 0x0EC8, 0x0ECA, 0x0ECD, 0x0ECF, 0x0ED1, 0x0ED4,
    0x0ED6, 0x0ED8, 0x0EDB, 0x0EDD, 0x0EDF, 0x0EE2, 0x0EE4, 0x0EE6, 0x0EE8,
    0x0EEB, 0x0EED, 0x0EEF, 0x0EF2, 0x0EF4, 0x0EF6, 0x0EF8, 0x0EFA, 0x0EFD,
    0x0EFF, 0x0F01, 0x0F03, 0x0F05, 0x0F08, 0x0F0A, 0x0F0C, 0x0F0E, 0x0F10,
    0x0F12, 0x0F14, 0x0F16, 0x0F18, 0x0F1B, 0x0F1D, 0x0F1F, 0x0F21, 0x0F23,
    0x0F25, 0x0F27, 0x0F29, 0x0F2B, 0x0F2D, 0x0F2F, 0x0F31, 0x0F33, 0x0F35,
    0x0F37, 0x0F39, 0x0F3B, 0x0F3C, 0x0F3E, 0x0F40, 0x0F42, 0x0F44, 0x0F46,
    0x0F48, 0x0F4A, 0x0F4B, 0x0F4D, 0x0F4F, 0x0F51, 0x0F53, 0x0F55, 0x0F56,
    0x0F58, 0x0F5A, 0x0F5C, 0x0F5D, 0x0F5F, 0x0F61, 0x0F63, 0x0F64, 0x0F66,
    0x0F68, 0x0F69, 0x0F6B, 0x0F6D, 0x0F6E, 0x0F70, 0x0F72, 0x0F73, 0x0F75,
    0x0F77, 0x0F78, 0x0F7A, 0x0F7B, 0x0F7D, 0x0F7F, 0x0F80, 0x0F82, 0x0F83,
    0x0F85, 0x0F86, 0x0F88, 0x0F89, 0x0F8B, 0x0F8C, 0x0F8E, 0x0F8F, 0x0F91,
    0x0F92, 0x0F94, 0x0F95, 0x0F96, 0x0F98, 0x0F99, 0x0F9B, 0x0F9C, 0x0F9D,
    0x0F9F, 0x0FA0, 0x0FA1, 0x0FA3, 0x0FA4, 0x0FA5, 0x0FA7, 0x0FA8, 0x0FA9,
    0x0FAB, 0x0FAC, 0x0FAD, 0x0FAE, 0x0FB0, 0x0FB1, 0x0FB2, 0x0FB3, 0x0FB4,
    0x0FB6, 0x0FB7, 0x0FB8, 0x0FB9, 0x0FBA, 0x0FBB, 0x0FBD, 0x0FBE, 0x0FBF,
    0x0FC0, 0x0FC1, 0x0FC2, 0x0FC3, 0x0FC4, 0x0FC5, 0x0FC6, 0x0FC7, 0x0FC8,
    0x0FC9, 0x0FCA, 0x0FCB, 0x0FCC, 0x0FCD, 0x0FCE, 0x0FCF, 0x0FD0, 0x0FD1,
    0x0FD2, 0x0FD3, 0x0FD4, 0x0FD5, 0x0FD6, 0x0FD7, 0x0FD8, 0x0FD9, 0x0FD9,
    0x0FDA, 0x0FDB, 0x0FDC, 0x0FDD, 0x0FDE, 0x0FDE, 0x0FDF, 0x0FE0, 0x0FE1,
    0x0FE1, 0x0FE2, 0x0FE3, 0x0FE4, 0x0FE4, 0x0FE5, 0x0FE6, 0x0FE7, 0x0FE7,
    0x0FE8, 0x0FE9, 0x0FE9, 0x0FEA, 0x0FEB, 0x0FEB, 0x0FEC, 0x0FEC, 0x0FED,
    0x0FEE, 0x0FEE, 0x0FEF, 0x0FEF, 0x0FF0, 0x0FF0, 0x0FF1, 0x0FF1, 0x0FF2,
    0x0FF2, 0x0FF3, 0x0FF3, 0x0FF4, 0x0FF4, 0x0FF5, 0x0FF5, 0x0FF6, 0x0FF6,
    0x0FF7, 0x0FF7, 0x0FF7, 0x0FF8, 0x0FF8, 0x0FF9, 0x0FF9, 0x0FF9, 0x0FFA,
    0x0FFA, 0x0FFA, 0x0FFB, 0x0FFB, 0x0FFB, 0x0FFB, 0x0FFC, 0x0FFC, 0x0FFC,
    0x0FFC, 0x0FFD, 0x0FFD, 0x0FFD, 0x0FFD, 0x0FFE, 0x0FFE, 0x0FFE, 0x0FFE,
    0x0FFE, 0x0FFE, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
    0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF, 0x0FFF,
};

// original name: SSsin
s32 rsin(s32 angle) {
    s32 a = angle & 0xFFF;
    s32 ret;

    if (a < 0x800) {
        if (a < 0x400) {
            ret = rsin_tbl[a];
        } else {
            ret = rsin_tbl[0x7FF - a];
        }
    } else {
        if (a < 0xC00) {
            ret = -rsin_tbl[a - 0x800];
        } else {
            ret = -rsin_tbl[0xFFF - a];
        }
    }
    return ret;
}

// original name: SScos
s32 rcos(s32 angle) {
    s32 a = angle & 0xFFF;
    s32 ret;

    if (a < 0x800) {
        if (a < 0x400) {
            ret = rsin_tbl[0x3FF - a];
        } else {
            ret = -rsin_tbl[a - 0x400];
        }
    } else {
        if (a < 0xC00) {
            ret = -rsin_tbl[0xBFF - a];
        } else {
            ret = rsin_tbl[a - 0xC00];
        }
    }
    return ret;
}

void rsincos(s32 angle, s32* sinOut, s32* cosOut) {
    s32 a = angle & 0xFFF;

    if (a < 0x800) {
        if (a < 0x400) {
            *sinOut = rsin_tbl[a];
            *cosOut = rsin_tbl[0x3FF - a];
        } else {
            *sinOut = rsin_tbl[0x7FF - a];
            *cosOut = -rsin_tbl[a - 0x400];
        }
    } else {
        if (a < 0xC00) {
            *sinOut = -rsin_tbl[a - 0x800];
            *cosOut = -rsin_tbl[0xBFF - a];
        } else {
            *sinOut = -rsin_tbl[0xFFF - a];
            *cosOut = rsin_tbl[a - 0xC00];
        }
    }
}

u32 SquareRoot0(s32 value) {
    u32 root = 1;
    u32 step;

    if (value == 0) {
        return 0;
    }

    for (step = value; step > 1; step >>= 1) {
        root++;
    }

    root = 1 << ((root - 1) / 2);

    for (step = root >> 1; step != 0; step >>= 1) {
        u32 next = root + step;
        if (next * next <= value) {
            root += step;
        }
    }
    return root;
}

#define N 1024 // Size of ring buffer - must be power of 2.
#define N_MIN_1 1023
#define F 34 // Upper limit for match_length.
#define R N - F
// Encode string into position and length, if match_length is greater than this.
#define THRESHOLD 2

s32 DecompressLZSS(u8* src, u8* dst, u32 srclen) {
    s32 r;
    s32 dstCount;
    s32 srcCount;
    u32 i, j, k, c;
    u32 flags;

    if (srclen == 0) {
        return 0;
    }
    for (i = 0; i < R; i++) {
        text_buf[i] = 0;
    }

    r = R;
    dstCount = 0;
    srcCount = 0;
    flags = 0;

    while (true) {
        if (((flags >>= 1) & 0x100) == 0) {
            c = *src++;
            srcCount++;
            flags = c | 0xFF00;
        }
        if (flags & 1) {
            c = *src++;
            *dst++ = c;

            dstCount++;
            srcCount++;

            if (srcCount == srclen) {
                break;
            }
            text_buf[r++] = c;
            r &= N_MIN_1;
        } else {
            i = *src++;
            j = *src++;
            srcCount += 2;

            i |= ((j & 0xE0) << 3);
            j = (j & 0x1F) + THRESHOLD;

            for (k = 0; k <= j; k++) {
                c = text_buf[(i + k) & N_MIN_1];
                *dst++ = c;
                dstCount++;
                text_buf[r++] = c;
                r &= N_MIN_1;
            }
            if (srcCount == srclen || srcCount == (srclen + 1)) {
                break;
            }
        }
    }

    return dstCount;
}

// original name: PSX_SHAKE_MAIN
void UpdateCameraShake(void) {
    DAT_0605CD5C = DAT_0605C100;
    DAT_0605C65C = DAT_0605CD80;
    switch (DAT_06057A10.id) {
    case 0:
        break;
    case 2:
        func_0600FACC();
        DAT_0605C100 = DAT_06057A10.offset;
        break;
    case 1:
    case 3:
    case 4:
    case 6:
        func_0600FACC();
        DAT_0605CD80 = DAT_06057A10.offset;
        break;
    }
}

void func_0600FACC(void) {
    ShakeState* shake = &DAT_06057A10;

    shake->offset = shake->offsets[shake->index];
    shake->index++;
    if (shake->offsets[shake->index] == 0x7FFF) {
        shake->id = 0;
        shake->offset = 0;
    }
}

void func_0600FB0C(s32 arg0) {
    DAT_06057A10.id = arg0;
    DAT_06057A10.index = 0;
    DAT_06057A10.offsets = DAT_06039128[arg0];
}

void func_0600FB34(void) {
    DAT_06057A10.id = 0;
    DAT_06057A10.offset = 0;
}

s32 func_0600FB4C(void) {
    if ((DAT_0605D770.unk2 == 0) && ((g_pads[0].pressed & 0x700) == 0x700)) {
        if ((g_pads[0].tapped & PAD_START) && (DAT_0605C658 != 0)) {
            return 1;
        }
    }
    return 0;
}

// original name: TEST_TEST
void func_0600FB9C(void) { SCL_AllocColRam(SCL_SP0, 32, 0); }

s32 func_0600FBBC(void) {
    if (!CdSoundCommandQueueEmpty()) {
        return 1;
    }
    PlaySfx(SET_UNK_10);
    func_06010400();
    PlaySfx(0xF0000008);
    return 0;
}

// original name: all_map_check
void func_0600FC04(void) {
    s32 tileX, tileY;
    s32 subMap;
    s32 idx;

    if (g_canRevealMap && g_CurrentRoom.stageID != 0x1F) {
        tileX = g_Tilemap.left + (g_PlayerX / 320);
        tileY = g_Tilemap.top + (g_PlayerY / 256);
        if (g_CurrentRoom.stageID & 0x20) {
            tileX = 0x3F - tileX;
            tileY = 0x3F - tileY;
        }
        switch (tileX & 3) {
        case 0:
            subMap = 0x40;
            break;
        case 1:
            subMap = 0x10;
            break;
        case 2:
            subMap = 4;
            break;
        case 3:
            subMap = 1;
            break;
        default:
            subMap = 1;
            break;
        }
        idx = (tileX >> 2) + (tileY << 4);
        if (g_CurrentRoom.stageID & 0x20) {
            idx += 0x400;
        }
        if ((g_CastleMap[idx] & subMap) == 0) {
            g_CastleMap[idx] |= subMap;
            g_RoomCount++;
        }
    }
}

static void DrawSecretPassageOnMap(s32 x, s32 y, s32 dir) {
    Unk0600FCF8 room;
    u32 i;

    if (dir == WALL_NONE) {
        return;
    }

    room.tileX = x;
    room.tileY = y;
    room.dir = dir;
    if (g_CurrentRoom.stageID & STAGE_INVERTEDCASTLE_FLAG) {
        room.inverted = true;
    } else {
        room.inverted = false;
    }
    for (i = 0; i < 0x20; i++) {
        if (memcmp(&DAT_06039144[i], &room, 4) == 0) {
            return;
        }
        if (DAT_06039144[i].dir == WALL_NONE) {
            break;
        }
    }
    if (i < 0x20) {
        DAT_06039144[i] = room;
    }
}

void RevealSecretPassageOnMap(s32 playerTileX, s32 playerTileY, s32 flagId) {
    u8* ptr;

    if (g_CurrentRoom.stageID & STAGE_INVERTEDCASTLE_FLAG) {
        playerTileX = 0x3F - playerTileX;
        playerTileY = 0x3F - playerTileY;
    }
    ptr = DAT_060391C4;
    while (*ptr) {
        s32 tileX = *ptr++;
        s32 tileY = *ptr++;
        s32 dir = *ptr++;
        s32 castleFlagId = *ptr++;
        s32 invertedCastleFlagId = *ptr++;

        if (g_CurrentRoom.stageID & STAGE_INVERTEDCASTLE_FLAG) {
            castleFlagId = invertedCastleFlagId;
        }

        if (castleFlagId != 0xFF) {
            if (flagId != 0xFFFF) {
                if (flagId == castleFlagId) {
                    DrawSecretPassageOnMap(tileX, tileY, dir);
                }
            } else if (tileX == playerTileX && tileY == playerTileY) {
                if (g_CastleFlags[castleFlagId] != 0) {
                    DrawSecretPassageOnMap(tileX, tileY, dir);
                }
            }
        }
    }
}

void RevealSecretPassageAtPlayerPositionOnMap(s32 castleFlagId) {
    s32 playerTileX = g_Tilemap.left + g_PlayerX / 320;
    s32 playerTileY = g_Tilemap.top + g_PlayerY / 240;

    RevealSecretPassageOnMap(playerTileX, playerTileY, castleFlagId);
}

void func_800F2120(void) {}

void SetCanRevealMap(void) {
    g_canRevealMap = true;
    if ((g_CurrentRoom.stageID == 0x41) && (g_CurrentRoom.unk4 == 0x12)) {
        g_canRevealMap = false;
    }
    if (g_CurrentRoom.stageID == 0x1F) {
        g_canRevealMap = false;
    }
    if (g_CurrentRoom.stageID == 0x12) {
        g_canRevealMap = false;
    }
    if (g_CurrentRoom.stageID == 0x38) {
        g_canRevealMap = false;
    }
}

void DestroyEntitiesFrom(s16 arg0) {
    s32 i;
    Entity* entity;

    entity = &g_Entities[arg0];
    for (i = arg0; i < 0x100; i++, entity++) {
        DestroyEntity(entity);
    }
}

void DestroyEntity(Entity* self) {
    if (self->unk0 != NULL) {
        ((void (*)())DestroySpriteObject)(self->unk0);
    }
    if (self->flags & FLAG_HAS_PRIMS) {
        ((s32(*)())FreePrimitives)(self->primIndex);
    }
    memset(self, 0, sizeof(Entity));
}

// func_06010008
void InitDebugPrint(void) {
    SclConfig scfg;

    DAT_06062224[1] = 0;
    DAT_06062224[0] = 0;
    ClearDebugPrintTilemap();
    SCL_InitConfigTb(&scfg);
    scfg.dispenbl = ON;
    scfg.charsize = SCL_CHAR_SIZE_1X1;
    scfg.pnamesize = SCL_PN1WORD;
    scfg.platesize = SCL_PL_SIZE_1X1;
    scfg.coltype = SCL_COL_TYPE_16;
    scfg.datatype = SCL_CELL;
    scfg.mapover = SCL_OVER_0;
    scfg.flip = SCL_PN_10BIT;
    scfg.patnamecontrl = 0x66;
    scfg.plate_addr[0] = SCL_VDP2_VRAM_B0 + 0x18000;
    scfg.plate_addr[1] = SCL_VDP2_VRAM_B0 + 0x18000;
    scfg.plate_addr[2] = SCL_VDP2_VRAM_B0 + 0x18000;
    scfg.plate_addr[3] = SCL_VDP2_VRAM_B0 + 0x18000;
    SCL_SetConfig(SCL_NBG0, &scfg);
    DAT_0605D6C0[3].tileFlags = 0x10;
    DAT_0605D6C0[3].src = &DAT_06039210[2];
    DAT_0605D6C0[3].dest = (u16*)(SCL_COLRAM_ADDR + 0x600);
    DAT_0605D6C0[3].cnt = 0x80;
}

// 0x060100B8
// clears the debug print tilemap area, debug prints are at least used by
// the stage select screen on the title screen
void ClearDebugPrintTilemap(void) {
    u16 i;
    u16* ptr;

    ptr = (u16*)(SCL_VDP2_VRAM_B0 + 0x18000);
    for (i = 0; i < 0x1000; i++) {
        HW_STORE(ptr++, 0);
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f60100DC, func_060100DC);

// debug print function used by title screen stage select
// _DEBUG_FONT_SET2
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6010274, func_06010274);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6010328, func_06010328);
