// SPDX-License-Identifier: AGPL-3.0-or-later
#include "zero.h"
#include "saturn_hw.h"
#include "zero/sound.h"
#include "inc_asm.h"
#include "sattypes.h"

void func_06010400(void) {
    s32 i;
    s32 temp;
    u32* ptr;

    if (DAT_060644C5 == 0) {
        if (DAT_06064398 != 0) {
            DAT_06064398--;
        } else if (DAT_060644A0 != 0) {
            DAT_060644A0--;
        } else {
            DAT_060644C5 = 1;
            func_060125EC();
        }
    }
    if (DAT_060644A8 != 0) {
        if (DAT_06064420 != 0) {
            DAT_06064420--;
        } else {
            SND_StopSeq(7);
            DAT_060644A8 = 0;
        }
    }
    if (DAT_06064401 != 0) {
        if (DAT_060642D8 != 0) {
            DAT_060642D8--;
        } else {
            SND_StopSeq(6);
            DAT_06064401 = 0;
        }
    }
    if (DAT_060643C7 != 0) {
        SND_SetSeqPan(7, 0, DAT_0606436E);
        DAT_060643C7 = 0;
    }
    if (DAT_0606440C != 0) {
        SND_SetSeqPan(6, 0, DAT_060644E6);
        DAT_0606440C = 0;
    }
    if (DAT_06064354 == 2) {
        func_060126D4(1);
        DAT_06064354 = 3;
    }
    if (DAT_06064354 == 3) {
        func_060126D4(0);
    }
    if (DAT_060644AC == 2) {
        func_060127F0(1);
        DAT_060644AC = 3;
    }
    if (DAT_060644AC == 3) {
        func_060127F0(0);
    }
    if (DAT_060641D8 == 1) {
        if (DAT_06063BEC != 0) {
            SND_ChgMixPrm(0, 0, 0x1F);
            SND_ChgMixPrm(1, 0, 0xF);
            func_060129BC(1);
            DAT_06063BEC = 0;
        }
        DAT_06041278 = func_060129BC(0);
        if (DAT_06041278 == -1) {
            DAT_060641D8 = 0;
        }
        if (DAT_06041278 == 0) {
            DAT_060641D8 = 0;
        }
    }
    if (DAT_0606440D != 0) {
        return;
    }
    temp = DAT_06064250[0];
    if (temp == 0) {
        return;
    }
    if (DAT_06064414 != DAT_0606423A) {
        return;
    }
    for (i = 0; i < 0x1F; i++) {
        DAT_06064250[i] = DAT_06064250[i + 1];
    }
    DAT_06064250[0x1F] = 0;
    if (temp > 0 && temp <= 0x300) {
        if ((DAT_06064214 == 0) && (DAT_06063BE0 == 0)) {
            ptr = DAT_06039414;
            if (DAT_06062280 == NULL) {
                return;
            }
            if (temp < (ptr[1] + 1)) {
                DAT_06062254 = temp;
                DAT_06064214 = !DAT_06064214;
                DAT_06064204 = 1;
                DAT_060623BC = 0;
                DAT_06062248 = 0;
                DAT_0606423C = 0;
                DAT_06064350 = 0;
                DAT_060642E8 = 0;
                DAT_060644C2 = 0;
                DAT_06063BD8 = 0;
            }
            return;
        }
        if ((DAT_060641DC == 0) || (DAT_06064210 == 0)) {
            DAT_060641DC = temp;
            DAT_06064210 = 0;
        }
        return;
    }
    if (temp >= 0xE0000000 && temp < 0xE1000000) {
        if (DAT_06062258 == temp) {
            DAT_06063C24 = 0;
            return;
        }
        if (DAT_06062258 == -1) {
            DAT_0606422C = 0;
            DAT_06063C18 = 0;
        }
        DAT_06062258 = temp;
        DAT_060641E0 = 1;
        DAT_06063BE0 = 1;
        DAT_060641F4 = 0;
        DAT_06063EB4 = 0;
        DAT_06062248 = 0;
        DAT_060644C1 = 0;
        DAT_060644DC = 0;
        DAT_06064400 = 0;
        DAT_06064330 = 0;
        DAT_060644C5 = 1;
        DAT_06064398 = 0;
        DAT_06064474 = 0;
        DAT_06064378 = 0;
        DAT_0606442C = 0;
        if (func_06012DFC() != 0) {
            DAT_06063BFC = 1;
            DAT_060641DC = 0;
            DAT_06064210 = 0;
            DAT_06062248 = 0;
            DAT_060642E8 = 0;
            DAT_060644C2 = 0;
        }
        DAT_06063BD8 = 0;
        DAT_06063C24 = 0;
        return;
    }
    switch (temp) {
    case 0xF0000005:
        SND_SET_SND_CTRL(SND_CTRL_OUTPUT_MONO);
        break;
    case 0xF0000006:
        SND_SET_SND_CTRL(SND_CTRL_OUTPUT_STEREO);
        break;
    case 0xFE000008:
        SND_StopSeq(0);
        SND_StopSeq(1);
        SND_StopSeq(2);
        SND_StopSeq(3);
        break;
    case 0xFE000009:
        SND_StopSeq(4);
        SND_StopSeq(5);
        SND_StopSeq(6);
        SND_StopSeq(7);
        DAT_060643E0[6] = 0;
        DAT_060643E0[7] = 0;
        if (DAT_060644C0 == 1) {
            DAT_060644C0 = 2;
        }
        break;
    case 0xFE00000A:
        DAT_0606435C = 1;
        break;
    case 0xF000000A:
        DAT_06063BD0 = 1;
        DAT_06063EB4 = 0;
        DAT_06064400 = 0;
        DAT_06064330 = 0;
        DAT_060644C5 = 1;
        DAT_06064398 = 0;
        DAT_06063BD8 = 0;
        DAT_06063BFC = 1;
        DAT_060641DC = 0;
        DAT_06064210 = 0;
        DAT_06062248 = 0;
        DAT_06063BD8 = 0;
        break;
    case 0xFE00000E:
        func_060110C0(0xFE00000E);
        break;
    case 0xFE00000F:
        func_060110C0(0xFE00000F);
        break;
    case 0xFE000010:
        func_060110C0(0xFE000010);
        break;
    case 0xFE000011:
        func_060110C0(0xFE000011);
        break;
    case 0xF0000010:
        if (DAT_06063BE0 != 0) {
            DAT_06064474 = 1;
            DAT_06064378 = 0;
            DAT_060644C5 = 1;
            func_060122C0(0xA);
            break;
        }
        if (DAT_06064214 != 0) {
            DAT_060642E8 = 1;
            DAT_060644C2 = 0;
            func_060123D4(0xA);
        } else {
            DAT_06064474 = 0;
            DAT_06064378 = 0;
        }
        break;
    case 0xF0000011:
        if (DAT_06062248 != 0) {
            DAT_060644C2 = 1;
            DAT_060642E8 = 0;
            func_06012428(10);
            break;
        }
        if (DAT_06064214 == 0 && DAT_06064330 != 0) {
            CDC_GetCurStat(&DAT_060644D0);
            if ((DAT_060644D0.status &
                 (PLAYER_STATUS_UNK8 | PLAYER_STATUS_WOLF_FORM |
                  PLAYER_STATUS_MIST_FORM | PLAYER_STATUS_BAT_FORM)) == 2) {
                DAT_06064398 = 0x50;
            }
            if (DAT_0606440E != 0) {
                DAT_06064398 = 0x64;
                DAT_0606440E = 0;
            }
            func_06012358(10);
            DAT_06064378 = 1;
            DAT_06064474 = 0;
            DAT_06064330 = 0;
        }
        break;
    case 0xFE000090:
        if (DAT_06063BE0 == 5) {
            func_060121F0(DAT_06064428);
            DAT_0606442C = 1;
            break;
        }
        if (DAT_06064214 == 5) {
            func_06012260(DAT_06064428);
            break;
        }
        if (DAT_06063BE0 != 0) {
            DAT_06063BD0 = 1;
            DAT_06063EB4 = 0;
            DAT_06064400 = 0;
            DAT_06064330 = 0;
            DAT_060644C5 = 1;
            DAT_06064398 = 0;
            DAT_0606442C = 1;
        } else {
            if (DAT_06064214 != 0) {
                DAT_06063BFC = 1;
                DAT_060641DC = 0;
                DAT_06064210 = 0;
                DAT_06062248 = 0;
                DAT_06063BD8 = 0;
            }
        }
        break;
    case 0xF00000A0:
        break;
    case 0xF00000A1:
        SND_SetSeqVl(6, 1, 1);
        DAT_060642D8 = 0x96;
        DAT_06064401 = 1;
        break;
    case 0xF00000A2:
        SND_StopSeq(6);
        break;
    case 0xF00000A3:
        SND_StopSeq(6);
        break;
    case 0xF00000A4:
        if (DAT_060643E0[6] == 0x2B4 || DAT_060643E0[6] == 0x2B5 ||
            DAT_060643E0[6] == 0x2B6) {
            break;
        }
        if (DAT_060643E0[6] != 0) {
            SND_StartSeq_DR(6, g_SaturnSoundConfigs[DAT_060643E0[6]].bankNum,
                            g_SaturnSoundConfigs[DAT_060643E0[6]].songNum,
                            g_SaturnSoundConfigs[DAT_060643E0[6]].priority);
            DAT_0606440C = 1;
        }
        break;
    case 0xF00000A5:
        SND_SetSeqVl(7, 1, 1);
        DAT_06064420 = 0x96;
        DAT_060644A8 = 1;
        DAT_060643E0[7] = 0;
        break;
    case 0xF00000A6:
        SND_StopSeq(7);
        DAT_060643E0[7] = 0;
        break;
    case 0xF00000A7:
        SND_StopSeq(7);
        break;
    case 0xF00000A8:
        if (DAT_060643E0[7] != 0) {
            SND_StartSeq_DR(7, g_SaturnSoundConfigs[DAT_060643E0[7]].bankNum,
                            g_SaturnSoundConfigs[DAT_060643E0[7]].songNum,
                            g_SaturnSoundConfigs[DAT_060643E0[7]].priority);
            DAT_060643C7 = 1;
            break;
        }
        break;
    case 0xF0000800:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
        }
        break;
    case 0xF0000801:
        func_0601269C();
        break;
    case 0xF0000804:
        func_060126B8();
        if (DAT_060644AC == 0) {
            DAT_060644AC = 2;
        }
        break;
    case 0xF0000805:
        func_060126B8();
        break;
    case 0xF0000807:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E0;
        }
        break;
    case 0xF0000808:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E1;
        }
        break;
    case 0xF0000809:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E2;
        }
        break;
    case 0xF000080A:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E3;
        }
        break;
    case 0xF000080B:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E4;
        }
        break;
    case 0xF000080C:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E5;
        }
        break;
    case 0xF000080D:
        func_060126B8();
        if (DAT_060644AC == 0) {
            DAT_060644AC = 2;
        }
        DAT_06064324 = 0xF00000D0;
        break;
    case 0xF000080E:
        func_060126B8();
        if (DAT_060644AC == 0) {
            DAT_060644AC = 2;
        }
        DAT_06064324 = 0xF00000D1;
        break;
    case 0xF000080F:
        func_060126B8();
        if (DAT_060644AC == 0) {
            DAT_060644AC = 2;
        }
        DAT_06064324 = 0xF00000D2;
        break;
    case 0xF0000810:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E6;
        }
    case 0xF0000811:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E7;
        }
        break;
    case 0xF0000812:
        func_0601269C();
        if (DAT_06064354 == 0) {
            DAT_06064354 = 2;
            DAT_06064324 = 0xF00000E8;
        }
        break;
    case 0xF0000001:
        DAT_06064388 = 1;
        break;
    case 0xF0000002:
        DAT_06064388 = 2;
        break;
    case 0xFE000001:
        SND_SetSeqVl(0, 1, DAT_060643A0);
        SND_SetSeqVl(1, 1, DAT_060643A0);
        break;
    case 0xFE000002:
        SND_SetSeqVl(2, 1, DAT_060643A0);
        SND_SetSeqVl(3, 1, DAT_060643A0);
        break;
    case 0xFE000003:
        SND_SetSeqVl(4, 1, DAT_060643A0);
        SND_SetSeqVl(5, 1, DAT_060643A0);
        break;
    case 0xFE000004:
        SND_SetSeqVl(6, 1, DAT_060643A0);
        DAT_060642D8 = 0x96;
        DAT_06064401 = 1;
        break;
    case 0xFE000005:
        SND_SetSeqVl(7, 1, DAT_060643A0);
        DAT_06064420 = 0x96;
        DAT_060644A8 = 1;
        DAT_060643E0[7] = 0;
        break;
    case 0xFE000006:
        func_06012290(DAT_060642F4);
        break;
    }
}

// original name: pause_seq
void func_060110C0(s32 arg0) {
    switch (arg0) {
    case 0xFE00000E:
        if (g_SaturnSoundConfigs[DAT_060643E0[0]].unk2 == 9) {
            SND_PauseSeq(0);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[1]].unk2 == 9) {
            SND_PauseSeq(1);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[2]].unk2 == 9) {
            SND_PauseSeq(2);
        }
        break;

    case 0xFE000010:
        if (g_SaturnSoundConfigs[DAT_060643E0[3]].unk2 == 9) {
            SND_PauseSeq(3);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[4]].unk2 == 9) {
            SND_PauseSeq(4);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[5]].unk2 == 9) {
            SND_PauseSeq(5);
        }
        break;

    case 0xFE00000F:
        if (g_SaturnSoundConfigs[DAT_060643E0[0]].unk2 == 9) {
            SND_ContSeq(0);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[1]].unk2 == 9) {
            SND_ContSeq(1);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[2]].unk2 == 9) {
            SND_ContSeq(2);
        }
        break;

    case 0xFE000011:
        if (g_SaturnSoundConfigs[DAT_060643E0[3]].unk2 == 9) {
            SND_ContSeq(3);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[4]].unk2 == 9) {
            SND_ContSeq(4);
        }
        if (g_SaturnSoundConfigs[DAT_060643E0[5]].unk2 == 9) {
            SND_ContSeq(5);
        }
        break;
    }
}

// func_06011264
void SignalSlaveSh2(void) {
    // set input capture flag on sub-sh2
    HW_WRITE16(SH2_REG_M_FRT_IC, 0xFFFF);
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6011278, PlaySfx);

void func_06011A6C(s32 arg0) {
    s32 i;

    for (i = 0;; i++) {
        if (DAT_06064250[i] != 0) {
            if (i != 0x1E) {
                continue;
            }
        }
        break;
    }
    DAT_06064250[i] = arg0;
    DAT_06064250[i + 1] = 0;
}

s32 PlaySfxVolPan(s32 sfxId, s32 sfxVol, s16 sfxPan) {
    s32 ret = 0;

    if (sfxId < 0x600 || sfxId > 0x916) {
        return -3;
    }
    if (sfxPan < -8 || sfxPan > 8) {
        sfxPan = 0x40;
        ret = -1;
    } else {
        if (sfxPan == 0) {
            sfxPan = sfxPan * 8 + 0x40;
        } else if (sfxPan > 0) {
            sfxPan = sfxPan * 8 + 0x3F;
        } else {
            sfxPan = sfxPan * 8 + 0x40;
        }
    }
    DAT_06064230 = sfxVol;
    DAT_060643C4 = sfxPan;
    DAT_060644C4 = 1;
    PlaySfx(sfxId);
    DAT_060644C4 = 0;
    return ret;
}

s32 func_06011B28(s32 arg0) {
    if (arg0 < 0) {
        arg0 = 0;
    } else if (arg0 < 0x10) {
        arg0 *= 2;
    } else if (arg0 < 0x20) {
        arg0 = ((arg0 - 0x10) * 0x26) / 0x10 + 0x20;
    } else if (arg0 < 0x30) {
        arg0 = ((arg0 - 0x20) * 0x1A) / 0x10 + 0x46;
    } else if (arg0 < 0x40) {
        arg0 = ((arg0 - 0x30) * 0x0D) / 0x10 + 0x60;
    } else if (arg0 < 0x50) {
        arg0 = (arg0 - 0x40) / 2 + 0x6D;
    } else if (arg0 < 0x60) {
        arg0 = ((arg0 - 0x50) * 5) / 0x10 + 0x75;
    } else if (arg0 < 0x70) {
        arg0 = (arg0 - 0x60) / 4 + 0x7A;
    } else if (arg0 < 0x82) {
        arg0 = ((arg0 - 0x70) * 4) / 18 + 0x7E;
    }
    if (arg0 == 0) {
        arg0 = 1;
    }
    return arg0;
}

s32 func_06011C28(s32 volume, s16 pan) {
    s32 result;

    result = 0;
    if (DAT_060643E0[7] == 0) {
        return -2;
    }
    if (pan < -8 || pan > 8) {
        pan = 0x40;
        result = -1;
    } else if (pan == 0) {
        pan = 0x40;
    } else {
        if (pan > 0) {
            pan = pan * 8 + 0x3F;
        } else {
            pan = pan * 8 + 0x40;
        }
    }
    volume = func_06011B28((DAT_060644B0 * volume) / 127);
    if (volume == 0) {
        volume = 1;
    }
    SND_SetSeqVl(7, volume, 0);
    SND_SetSeqPan(7, 0, pan);
    DAT_0606436E = pan;
    return result;
}

void func_06011CE4(void) {
    SndIniDt sys_ini;
    s32 temp_r0;
    s32 i, j;
    u32 msk;

    msk = get_imask();
    set_imask(15);
    func_06012108();
    DAT_06063BD8 = 0;
    for (i = 0; i < 4; i++) {
        DAT_06063C30[i].unk0 = 0;
    }
    func_06014424();
    DAT_06063C0C = 0x25A78000;
    DAT_06063EBC = (u16*)0x25A78000;
    DAT_06064480 = (u8*)0x25A76000;
    SND_INI_PRG_ADR(sys_ini) = g_SoundDriver68k;
    SND_INI_PRG_SZ(sys_ini) = 0x67F2;
    SND_INI_ARA_ADR(sys_ini) = DAT_0603AA40;
#ifdef SATZ
    SND_INI_ARA_SZ(sys_ini) = 0x1D;
#else
    SND_INI_ARA_SZ(sys_ini) = 0x3A;
#endif
    SND_Init(&sys_ini);
    SND_ChgMap(0);
    DAT_0606441C = func_06012C4C(0xFF, 0);
    DAT_060644C8 = func_06012C4C(0x10, 0);
    SND_SetTlVl(0x7F);
    DAT_060644C0 = 0;
    func_06012FB4();
    DAT_06064390 = NULL;
    DAT_060643D0 = NULL;
    DAT_06064404[0] = 0;
    DAT_06064404[1] = 0;
    DAT_06064404[2] = 0;
    DAT_06063E90.type = GFS_DIR_NAME;
    DAT_06063E90.dir.dir_n = &DAT_060623D0;
    DAT_06063E90.ndir = 0x100;
    GFS_LoadDir(GFS_NameToId("SD"), &DAT_06063E90);
    for (j = 0; j < 0x24; j++) {
        GFS_SetTransPara(DAT_06062290[j], 1);
    }
    GFS_SetTransPara(DAT_06062280, 1);
    GFS_SetTransPara(DAT_0606223C, 1);
    temp_r0 = func_06014C54();
    if (temp_r0 == -1) {
        DAT_06064218 = 0;
    } else if (temp_r0 == 0) {
        DAT_06064218 = 2;
    }
    DAT_06064390 = NULL;
    DAT_060643D0 = NULL;
    for (j = 0; j < 0x36; j++) {
        DAT_06062290[j] = NULL;
    }
    DAT_0606223C = NULL;
    DAT_060643C8 = 1;
    set_imask(msk);
}

void func_06011EE0(s32 arg0, s32 arg1) {
    s32 i;
    u32 msk;

    msk = get_imask();
    set_imask(15);
    DAT_06063BD8 = 0;
    for (i = 0; i < 4; i++) {
        DAT_06063C30[i].unk0 = 0;
    }
    func_06014424();
    set_imask(msk);
}

void func_06011F40(s32 arg0) { SND_StopPcm(arg0); }

void func_06011F58(void) {
    ((void (*)())func_06011F40)(7);
    DAT_060641F4 = 0;
    DAT_06063EB4 = 0;
    DAT_06062258 = 0;
    if (DAT_06062290[DAT_06062268] != NULL) {
        GFS_NwStop(DAT_06062290[DAT_06062268]);
        DAT_06063C1C = 0;
    }
    DAT_06063BE0 = 0;
    DAT_06063BD4 = 0;
}

// original name: KeyOffBGM2
void func_06011FC8(void) {
    ((void (*)())func_06011F40)(7);
    DAT_060641F4 = 0;
    DAT_06063EB4 = 0;
    if (DAT_06062290[DAT_06062268] != NULL) {
        GFS_NwStop(DAT_06062290[DAT_06062268]);
        DAT_06063C1C = 0;
    }
    DAT_06063BE0 = 0;
    DAT_06063BD4 = 0;
}

void func_06012030(void) {
    ((void (*)())func_06011F40)(7);
    DAT_06063BE0 = 0;
}

// original name: KeyOffVox
void func_06012054(void) {
    ((void (*)())func_06011F40)(6);
    if (DAT_06062280 != NULL) {
        GFS_NwStop(DAT_06062280);
        PcmClose(DAT_06062280, 1);
        DAT_06062280 = NULL;
    }
    DAT_06064214 = 0;
}

void func_060120A0(void) {
    ((void (*)())func_06011F40)(6);
    if (DAT_06062280 != NULL) {
        GFS_NwStop(DAT_06062280);
    }
    DAT_06064214 = 0;
}

void func_060120D8(void) {
    ((void (*)())func_06011F40)(6);
    if (DAT_06062280 != NULL) {
        GFS_NwStop(DAT_06062280);
    }
}

s32 func_06012108(void) {
    u8* base;

    DAT_060641D0 = 0x11800;
    base = DAT_00200000;
    DAT_06062244 = base;
    DAT_06062378 = DAT_06062244 + 0x4000;
    DAT_06062270[0] = DAT_06062378 + 0x800;
    DAT_06062270[1] = DAT_06062378 + 0x7000;
    return 0;
}

void func_06012154(u32 arg0) {
    DAT_06062388 = (DAT_060641EC / arg0) >> 1;
    if (DAT_06062388 == 0) {
        DAT_06062388 = 1;
    }
    DAT_0606422C = 0;
}

// original name: BgmFadeOut
s32 func_06012190(u32 arg0) {
    if (DAT_06063BE0 != 0) {
        if (DAT_06063C18 != DAT_060641EC) {
            DAT_0606422C = (DAT_060641EC / arg0) >> 1;
            if (DAT_0606422C == 0) {
                DAT_0606422C = 1;
            }
            DAT_06062388 = 0;
            return 0;
        }
        return -1;
    }
    return -1;
}

s32 func_060121F0(u32 arg0) {
    if (DAT_06063BE0 != 0) {
        if ((DAT_06063C18 != DAT_060641EC) || (DAT_06062388 != 0)) {
            DAT_0606422C = (DAT_060641EC / arg0) >> 1;
            if (DAT_0606422C == 0) {
                DAT_0606422C = 1;
            }
            DAT_06062388 = 0;
            DAT_06062258 = -1;
            return 0;
        }
        return -1;
    }
    return -1;
}

// original name: VoxFadeOutStop
s32 func_06012260(s32 arg0) {
    if (DAT_06064214 != 0) {
        DAT_06064384 = arg0;
        DAT_0606423C = 1;
        return 0;
    }
    return -1;
}

s32 func_06012290(s32 arg0) {
    if (DAT_06064300 != 0) {
        DAT_060642F4 = arg0;
        DAT_06064430 = 1;
        return 0;
    }
    return -1;
}

s32 func_060122C0(u32 arg0) {
    if (DAT_06064330 != 0) {
        return;
    }
    if (DAT_06063BE0 < 5) {
        PlaySfx(SET_UNK_10);
        return 0;
    }
    DAT_06064330 = 1;
    if (DAT_06063BE0 != 0) {
        if ((DAT_06063C18 != DAT_060641EC) || (DAT_06062388 != 0)) {
            DAT_0606422C = (DAT_060641EC / arg0) >> 1;
            if (DAT_0606422C == 0) {
                DAT_0606422C = 1;
            }
            DAT_06062388 = 0;
            DAT_06064358 = 1;
            return 0;
        }
        return -1;
    }
    return -1;
}

// original name: BgmPauseFadeIn
void func_06012358(u32 fadeDuration) {
    if (DAT_06064400 != 0) {
        DAT_06062258 = 0;
        PlaySfx(DAT_06064320);
        DAT_06064400 = 0;
    }
    func_06012154(fadeDuration);
    func_06012554();
}

s32 func_060123D4(s32 arg0) {
    if (DAT_06064214 < 5) {
        PlaySfx(SET_UNK_10);
        return 0;
    }

    if (DAT_06064214 != 0) {
        DAT_06064384 = arg0;
        DAT_0606423C = 1;
        DAT_060644E4 = 1;
        return 0;
    }
    return -1;
}

void func_06012428(s32 arg0) {
    if (arg0 != 0) {
        DAT_06064350 = arg0;
    } else {
        DAT_06064350 = 1;
    }
    DAT_0606423C = 1;
    DAT_06064488 = 2;
    DAT_06064384 = 0;
    func_06012554();
}

void func_06012474(void) {
    if (DAT_06063BE0 == 5) {
        DAT_06063E70 = 1;
        if ((DAT_060641D4 != -1 && DAT_06063EB4 == 0) ||
            (DAT_060641D4 == -1 && DAT_06062238 != 0)) {
            DAT_06063EB4 = 1;
            DAT_060641F4 = 0;
            DAT_06063BE0 = 8;
            ((void (*)())func_06011F40)(7);
            DAT_060623B0[0] &= ~2;
        } else {
            DAT_06063E70 = 0;
        }
    }

    if (DAT_06064214 == 5) {
        DAT_06062250 = 1;
        if (DAT_06063EB0 != 0) {
            DAT_06062248 = 1;
            DAT_060623BC = 0;
            DAT_060641DC = 0;
            DAT_06064210 = 0;
            DAT_06064214 = 8;
            ((void (*)())func_06011F40)(6);
            DAT_060623B0[1] &= ~2;
        } else {
            DAT_06062250 = 0;
        }
    }
}

// original name: BgmPauseOff
void func_06012554(void) {
    if (DAT_06062248 == 1) {
        DAT_06064214 = 1;
        DAT_060623BC = 1;
        DAT_06062248 = 0;
        DAT_06062250 = 0;
    } else if (DAT_06063EB4 == 1 && DAT_06064214 == 0) {
        DAT_06063BE0 = 9;
        DAT_060644C5 = 0;
        DAT_060644A0 = 30;
        GFS_CdMovePickup(DAT_06062290[DAT_06062268]);
    }
    DAT_060623A0 = 0;
    DAT_060641E4 = 0;
}

void func_060125EC(void) {
    DAT_06063BE0 = 1;
    DAT_060641E0 = 1;
    DAT_060641F4 = 1;
    DAT_06063EB4 = 0;
    DAT_06063E70 = 0;
}

// original name: BgmPauseKeyOff
void func_06012620(void) {
    if (DAT_06063EB4 == 1) {
        DAT_06063BE0 = 0;
        DAT_060641F4 = 0;
        DAT_06063EB4 = 0;
        DAT_06063E70 = 0;
        DAT_06063BD0 = 1;
    }

    if (DAT_06062248 == 1) {
        DAT_06064214 = 0;
        DAT_060623BC = 0;
        DAT_06062248 = 0;
        DAT_06062250 = 0;
        DAT_06063BFC = 1;
    }

    DAT_060623A0 = 0;
    DAT_060641E4 = 0;
}

void func_0601269C(void) {
    if (DAT_06064354 == 1) {
        DAT_06064354 = 0;
    }
}

void func_060126B8(void) {
    if (DAT_060644AC == 1) {
        DAT_060644AC = 0;
    }
}

s32 func_060126D4(s32 arg0) {
    s32 sctsz;
    s32 nsct;
    s32 lstlen;
    s32 amode;
    s32 result;

    if (arg0 != 0) {
        DAT_06041280 = 0;
        return 1;
    }

    if (DAT_06041280 == 0) {
        ((void (*)())func_06011F40)(5);
        DAT_06064390 = PcmOpen(DAT_06064324, 2);
        if (DAT_06064390 == NULL) {
            DAT_06064390 = NULL;
            DAT_060644AC = 0;
            return -1;
        }
        GFS_GetFileSize(DAT_06064390, &sctsz, &nsct, &lstlen);
        DAT_06057C28 = sctsz * (nsct - 1) + lstlen;
        PcmLseek(DAT_06064390, 0);
        result = func_06016B9C(DAT_06064390, DAT_00211800, DAT_06057C28);
        if (result == -1) {
            DAT_06064390 = NULL;
            DAT_060644AC = 0;
            return result;
        }
        DAT_06041280 = 1;
    }

    if (DAT_06041280 == 1) {
        GFS_NwExecOne(DAT_06064390);
        GFS_NwGetStat(DAT_06064390, &amode, &DAT_06057C24);
        if (DAT_06057C24 >= DAT_06057C28) {
            DAT_06064354 = 1;
            PcmClose(DAT_06064390, 2);
            return 0;
        }
        return 1;
    }
    return DAT_06041280;
}

s32 func_060127F0(s32 arg0) {
    s32 sctsz;
    s32 nsct;
    s32 lstlen;
    s32 amode;
    s32 result;

    if (arg0 != 0) {
        DAT_06041284 = 0;
        return 1;
    }

    if (DAT_06041284 == 0) {
        ((void (*)())func_06011F40)(5);
        DAT_060643D0 = PcmOpen(DAT_06064324, 2);
        if (DAT_060643D0 == NULL) {
            DAT_060643D0 = NULL;
            DAT_060644AC = 0;
            return -1;
        }

        GFS_GetFileSize(DAT_060643D0, &sctsz, &nsct, &lstlen);
        DAT_06057C30 = sctsz * (nsct - 1) + lstlen;
        PcmLseek(DAT_060643D0, 0);
        result = func_06016B9C(DAT_060643D0, DAT_0022A000, DAT_06057C30);
        if (result == -1) {
            DAT_060643D0 = NULL;
            DAT_060644AC = 0;
            return result;
        }
        DAT_06041284 = 1;
    }

    if (DAT_06041284 == 1) {
        GFS_NwExecOne(DAT_060643D0);
        GFS_NwGetStat(DAT_060643D0, &amode, &DAT_06057C2C);
        if (DAT_06057C2C >= DAT_06057C30) {
            DAT_060644AC = 1;
            PcmClose(DAT_060643D0, 2);
            return 0;
        }
        return 1;
    }
    return DAT_06041284;
}

void func_06012908(void) {
    ((void (*)())func_06011F40)(5);
    if (DAT_06064338 != NULL) {
        GFS_NwStop(DAT_06064338);
        PcmClose(DAT_06064338, 2);
        DAT_06064338 = NULL;
    }
    DAT_06064300 = 0;
}

void func_06012954(void) {
    ((void (*)())func_06011F40)(5);
    if (DAT_06064338 != NULL) {
        GFS_NwStop(DAT_06064338);
    }
    DAT_06064300 = 0;
}

void func_0601298C(void) {
    ((void (*)())func_06011F40)(5);
    if (DAT_06064338 != NULL) {
        GFS_NwStop(DAT_06064338);
    }
}

s32 func_060129BC(s32 arg0) {
    s32 sctsz;
    s32 nsct;
    s32 lstlen;
    s32 amode;
    s32 err;

    if (arg0 != 0) {
        DAT_06041288 = 0;
        return 1;
    }
    if (DAT_06041288 == 0) {
        if ((DAT_06063BD4 != 0) && (DAT_06063EB4 == 0)) {
            return 1;
        }
        if ((DAT_06063BE0 == 5) && (DAT_0606238C == 0)) {
            return 1;
        }
        if (DAT_06064224 < 0x39) {
            GfsHn ret =
                func_06017F5C(g_SaturnSoundFiles[DAT_06064224].filename);
            DAT_0606223C = ret;
            if (DAT_0606223C == NULL) {
                DAT_0606223C = NULL;
                if (DAT_06064224 == 0) {
                    DAT_06064404[0] = 0;
                } else if ((DAT_06064224 > 2) && (DAT_06064224 != 0x33)) {
                    DAT_06064404[2] = 0;
                } else {
                    DAT_06064404[1] = 0;
                }
                return -1;
            }
        }
        GFS_GetFileSize(DAT_0606223C, &sctsz, &nsct, &lstlen);
        DAT_06057C40 = (sctsz * (nsct - 1)) + lstlen;
        if (DAT_06064224 == 0xB8) {
            DAT_06057C3C = DAT_0606441C;
        } else {
            DAT_06064470 = DAT_06064224;
            DAT_06057C3C = DAT_060644C8;
        }
        DAT_06041288 = 1;
    }
    if (DAT_06041288 == 1) {
        if ((DAT_06063BD4 != 0) && (DAT_06063EB4 == 0)) {
            return DAT_06041288;
        }
        if ((DAT_06063BE0 == 5) && (DAT_0606238C == 0)) {
            return 1;
        }
        if (func_06016B9C(DAT_0606223C, DAT_06057C3C, DAT_06057C40) == -1) {
            DAT_0606223C = NULL;
            if (DAT_06064224 == 0) {
                DAT_06064404[0] = 0;
            } else if ((DAT_06064224 > 2) && (DAT_06064224 != 0x33)) {
                DAT_06064404[2] = 0;
            } else {
                DAT_06064404[1] = 0;
            }
            return -1;
        }
        DAT_06041288 = 2;
    }
    if (DAT_06041288 == 2) {
        err = GFS_NwExecOne(DAT_0606223C);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_0606223C, &amode, &DAT_06057C38);
        DAT_06057C3C += 0xC000;
        DAT_060623B0[2] |= 2;
        DAT_06057C40 -= DAT_06057C38;
        if (DAT_06057C40 > 0) {
            DAT_06041288 = 1;
            return 1;
        }
        PcmClose(DAT_0606223C, 2);
        DAT_0606223C = NULL;
        DAT_060623B0[2] &= ~2;
        DAT_06041288 = 0;
        if (DAT_06064224 == 0) {
            DAT_06064404[0] = 1;
        } else if ((DAT_06064224 > 2) && (DAT_06064224 != 0x33)) {
            DAT_06064404[2] = 1;
        } else {
            DAT_06064404[1] = 1;
        }
        return 0;
    }
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6012C4C, func_06012C4C);

void func_06012CAC(void) {
    if (DAT_06064300 == 5) {
        DAT_06064234 = 1;
        if ((DAT_06064394 != -1 && DAT_0606438C == 0) ||
            (DAT_06064394 == -1 && DAT_06064360 != 0)) {
            DAT_0606438C = 1;
            DAT_06064334 = 0;
            DAT_06064300 = 8;
            ((void (*)())func_06011F40)(5);
            DAT_060623B0[2] &= ~2;
        } else {
            DAT_06064234 = 0;
        }
    }
}

void func_06012D30(void) {
    if (DAT_0606438C == 1) {
        DAT_06064300 = 1;
        DAT_0606433C = 1;
        DAT_06064334 = 1;
        DAT_0606438C = 0;
        DAT_06064234 = 0;
        GFS_CdMovePickup(DAT_06064338);
    }
    DAT_060642DC = 0;
}

u8 func_06012D88(void) {
    if (DAT_060641D8 == 0) {
        if (DAT_060642EC < 2) {
            if (DAT_06064354 < 2 && DAT_060644AC < 2) {
                return 0;
            }
        }
    }
    return 2;
}

// original name : xa_play_ck
bool func_06012DD0(void) {
#ifdef SATZ
    extern int sotn_satz_voice;
    if (sotn_satz_voice >= 0) {
        return sotn_satz_voice;
    }
#endif
    if (DAT_06063BE0 == 9 || (DAT_06063BE0 == 0 && DAT_06064214 == 0)) {
        return 0;
    } else {
        return 1;
    }
}

// original name : vox_play_ck
bool func_06012DFC(void) {
    if (DAT_06064214 != 0) {
        return 1;
    } else {
        return 0;
    }
}

// SAT: 0x06012E18
bool CdSoundCommandQueueEmpty(void) {
    if (DAT_06064250[0] != 0 || DAT_06064414 != DAT_0606423A) {
        return 0;
    } else {
        return 1;
    }
}

// original name: sd_xapause_chk
s32 func_80133950(void) {
    if ((DAT_060642E8 != 0) && (((s32(*)())func_06012DFC)() == 0)) {
        DAT_060642E8 = 0;
    }
    if ((DAT_060644C2 != 0) && (DAT_0606423C == 0)) {
        DAT_060644C2 = 0;
    }
    if ((DAT_060642E8 == 0) && (DAT_060644C2 == 0)) {
        if (DAT_06064474 != 0) {
            if (((s32(*)())func_06012DD0)() == 0) {
                DAT_06064474 = 0;
            }
            if (DAT_06064400 != 0) {
                DAT_06064474 = 0;
            }
        }
        if ((DAT_06064378 != 0) && (((s32(*)())func_06012DD0)() != 0) &&
            (DAT_06062388 == 0) && (DAT_06064350 == 0)) {
            DAT_06064378 = 0;
        }
        if (DAT_06064474 == 0 && (DAT_06064378 == 0 || DAT_0606442C != 0)) {
            return 1;
        }
    }
    return 0;
}

void func_06012F30(void) {
    while ((DAT_06063BE0 != 0 && DAT_06063BE0 < 5) ||
           (DAT_06064214 != 0 && DAT_06064214 < 5)) {
        func_06010400();
        SCL_DisplayFrame();
    }
}

// original name: sd_xa_wait2
s32 func_06012F7C(void) {
    if ((DAT_06063BE0 != 0) && (DAT_06063BE0 < 5)) {
        return 0;
    }
    if ((DAT_06064214 != 0) && (DAT_06064214 < 5)) {
        return 0;
    }
    return 1;
}

const s32 DAT_06012FB0 = 0;

void func_06012FB4(void) {
    s32 i;

    DAT_06063BE0 = DAT_06064214 = 0;
    DAT_0606238C = 0;
    DAT_06063BD4 = 0;
    DAT_06063BF8 = 0;
    DAT_060641FC = 0;
    DAT_06063BE4 = 0;
    DAT_06063E70 = DAT_06062250 = 0;
    DAT_060623A0 = DAT_060641E4 = 0;
    DAT_06063C1C = 0;
    DAT_06063E68 = DAT_06012FB0;
    DAT_06063EA4 = DAT_06012FB0;
    DAT_060641E8 = DAT_06012FB0;
    DAT_06063C00 = DAT_06012FB0;
    DAT_060641D8 = 0;
    DAT_06063EB4 = DAT_06062248 = DAT_06063EA0 = 0;
    DAT_06063BFC = 0;
    DAT_06063EC0 = 0;
    DAT_06062390[0] = -1;
    DAT_06062390[1] = -1;
    DAT_06062390[2] = -1;
    DAT_06062390[3] = -1;
    DAT_060641DC = 0;
    DAT_06064210 = 0;
    DAT_06062374 = 0;
    DAT_06063E64 = 0;
    DAT_060644E0 = 1;
    DAT_06064300 = 0;
    DAT_06064234 = DAT_0606437C = 0;
    DAT_0606438C = 0;
    DAT_0606435C = DAT_060643C0 = 0;
    DAT_06064344 = 0;
    DAT_060642E4 = 0;
    DAT_060643CC = 0;
    DAT_060642EC = 0;
    DAT_06064354 = 0;
    DAT_060644AC = 0;
    DAT_0606432C = 0;
    DAT_060642D0 = 0;
    DAT_06064470 = -1;
    DAT_060644A4 = 0;
    DAT_06064358 = DAT_060644E4 = 0;
    DAT_0606423C = 0;
    DAT_06064430 = 0;
    DAT_06062258 = 0;
    for (i = 0; i < 8; i++) {
        DAT_060643E0[i] = 0;
        DAT_060644B8[i] = 0;
    }
    DAT_060644C3 = 0;
    for (i = 0; i < 0x80; i++) {
        *((u16*)&DAT_06063ED0[i][0]) = 0;
        DAT_06063ED0[i][2] = 0;
        DAT_06063ED0[i][3] = 0;
        DAT_06063ED0[i][4] = 0;
    }
    DAT_0606423A = 0;
    DAT_06064414 = 0;
    DAT_06064310[0] = 0x40;
    DAT_06064310[1] = 0x40;
    DAT_06064310[2] = 0x40;
    DAT_06064310[3] = 0x40;
    DAT_06064310[4] = 0x40;
    DAT_06064310[5] = 0x40;
    DAT_06064310[6] = 0x40;
    DAT_06064310[7] = 0x40;
    DAT_06064310[8] = 0x40; // BUG: DAT_06064310 has 8 elements
    DAT_0606436E = 0x40;
    DAT_060644E6 = 0x40;
    DAT_060643C7 = 0;
    DAT_0606440C = 0;
    DAT_06064328 = DAT_06064418 = DAT_060642F0 = 0;
    DAT_06064380 = DAT_060643C6 = DAT_06064379 = 0;
    DAT_060644C4 = 0;
    DAT_06064250[0] = 0;
    DAT_060643A0 = 1;
    DAT_06064324 = 0xF00000E0;
    DAT_06064400 = 0;
    DAT_06064330 = 0;
    DAT_06064474 = 0;
    DAT_06064378 = 0;
    DAT_060642E8 = 0;
    DAT_060644C2 = 0;
    DAT_06064420 = 0;
    DAT_060644A8 = 0;
    DAT_060642D8 = 0;
    DAT_06064401 = 0;
    DAT_060644C1 = 0;
    DAT_060644DC = 0;
    DAT_0606442C = 0;
    DAT_0606440D = 0;
    DAT_060644C5 = 1;
    DAT_060644A0 = 0;
    DAT_06064398 = 0;
    DAT_06064388 = 0;
    DAT_0606446C = 100;
    DAT_0606440E = 0;
}

// original name: sd_alloff_chk
bool func_06013320(void) {
    if (DAT_060644C0 == 2) {
        return 1;
    }
    return 0;
}

// original name: sd_reset2
void func_0601333C(void) {
    s32 temp_r0;
    u32 msk;

    msk = get_imask();
    set_imask(15);

    temp_r0 = func_06014C54();
    if (temp_r0 == -1) {
        DAT_06064218 = 0;
    } else if (temp_r0 == 0) {
        DAT_06064218 = 2;
    }

    set_imask(msk);
}

void MuteCd(void) {
    DAT_060644C1 = 1;
    DAT_060644DC = 2;
}

void UnMuteCd(void) {
    DAT_060644C1 = 0;
    DAT_060644DC = 2;
}

// _conve
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f60133CC, func_060133CC);

extern s32 g_AdpcmDeltaTable[];
extern s32 g_AdpcmIndexAdjust[];

// original name: convertDVI_STE
void func_06013538(u8* arg0, u16* arg1, u16* arg2, u32 arg3, s16* arg4,
                   s16* arg5, s32* arg6, s32* arg7) {
#define CLAMP(x, min, max)                                                     \
    if (x < min) {                                                             \
        x = min;                                                               \
    } else if (x > max) {                                                      \
        x = max;                                                               \
    }

    s32 count;
    u32 i;
    s32 var_r2;
    s32 var_r3;
    u8 temp_r1;
    s32 hi, lo;
    u8* ptr;

    var_r2 = *arg6;
    var_r3 = *arg4;
    ptr = arg0;
    count = i = arg3 >> 2;
    for (i = count; i > 0; i--) {
        temp_r1 = *ptr++;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);

        temp_r1 = *ptr++;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);

        temp_r1 = *ptr++;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);

        temp_r1 = *ptr;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        ptr += 5;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg1++, var_r3);
    }
    *arg6 = var_r2;
    *arg4 = var_r3;

    var_r2 = *arg7;
    var_r3 = *arg5;
    ptr = arg0 + 4;
    for (i = count; i > 0; i--) {
        temp_r1 = *ptr++;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);

        temp_r1 = *ptr++;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);

        temp_r1 = *ptr++;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);

        temp_r1 = *ptr;
        hi = temp_r1 >> 4;
        lo = temp_r1 & 0xF;
        ptr += 5;
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + hi];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[hi];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);
        var_r3 += g_AdpcmDeltaTable[(var_r2 * 0x10) + lo];
        CLAMP(var_r3, -0x8000, 0x7FFF);
        var_r2 += g_AdpcmIndexAdjust[lo];
        CLAMP(var_r2, 0, 0x58);
        HW_STORE(arg2++, var_r3);
    }
    *arg7 = var_r2;
    *arg5 = var_r3;
}

void func_060139C4(void);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f60139C4, func_060139C4);

void func_06014424(void) {
    PER_SMPC_NO_IREG(PER_SM_SSHOFF);
    SYS_SETSINT(0x94, func_060139C4);
    PER_PokeByte(PER_REG_SF, PER_B_SF);
    PER_SMPC_GO_CMD(PER_SM_SSHON);
}

void func_0601449C(
    u8* arg0, u16* arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5, s32 arg6) {
    while (UNCACHED_SOUND_REQUESTS[arg6].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg6].unk8 = arg0;
    DAT_06063C30[arg6].unkC = arg1;
    DAT_06063C30[arg6].unk10 = arg2;
    DAT_06063C30[arg6].unk24 = arg3;
    DAT_06063C30[arg6].unk1C = arg4;
    DAT_06063C30[arg6].unk14 = 1;
    DAT_06063C30[arg6].unk18 = arg5;
    DAT_06063C30[arg6].unk4 = 0;
    DAT_06063C30[arg6].unk0 = 1;
}

void func_06014504(u8* arg0, u16* arg1, s32 arg2, s32 arg3, s32 arg4) {
    while (UNCACHED_SOUND_REQUESTS[arg4].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg4].unk8 = arg0;
    DAT_06063C30[arg4].unkC = arg1;
    DAT_06063C30[arg4].unk10 = arg2;
    DAT_06063C30[arg4].unk14 = 1;
    DAT_06063C30[arg4].unk18 = arg3;
    DAT_06063C30[arg4].unk4 = 0;
    DAT_06063C30[arg4].unk0 = 1;
}

void func_0601454C(
    u8* arg0, u16* arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5) {
    while (UNCACHED_SOUND_REQUESTS[arg5].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg5].unk8 = arg0;
    DAT_06063C30[arg5].unkC = arg1;
    DAT_06063C30[arg5].unk10 = arg2;
    DAT_06063C30[arg5].unk24 = arg3;
    DAT_06063C30[arg5].unk1C = arg4;
    DAT_06063C30[arg5].unk14 = 0;
    DAT_06063C30[arg5].unk4 = 0;
    DAT_06063C30[arg5].unk0 = 1;
}

void func_060145AC(u8* arg0, u16* arg1, s32 arg2, s32 arg3) {
    while (UNCACHED_SOUND_REQUESTS[arg3].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg3].unk8 = arg0;
    DAT_06063C30[arg3].unkC = arg1;
    DAT_06063C30[arg3].unk10 = arg2;
    DAT_06063C30[arg3].unk14 = 0;
    DAT_06063C30[arg3].unk4 = 0;
    DAT_06063C30[arg3].unk0 = 1;
}

void func_060145F8(
    u8* arg0, u16* arg1, s32 arg2, s16 arg3, s32 arg4, s32 arg5) {
    while (UNCACHED_SOUND_REQUESTS[arg5].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg5].unk8 = arg0;
    DAT_06063C30[arg5].unkC = arg1;
    DAT_06063C30[arg5].unk10 = arg2;
    DAT_06063C30[arg5].unk14 = 0;
    DAT_06063C30[arg5].unk24 = arg3;
    DAT_06063C30[arg5].unk1C = arg4;
    DAT_06063C30[arg5].unk4 = 1;
    DAT_06063C30[arg5].unk0 = 1;
}

void func_06014658(u8* arg0, u16* arg1, s32 arg2, s32 arg3) {
    while (UNCACHED_SOUND_REQUESTS[arg3].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg3].unk8 = arg0;
    DAT_06063C30[arg3].unkC = arg1;
    DAT_06063C30[arg3].unk10 = arg2;
    DAT_06063C30[arg3].unk14 = 0;
    DAT_06063C30[arg3].unk4 = 1;
    DAT_06063C30[arg3].unk0 = 1;
}

void func_060146A4(u8* arg0, u16* arg1, s32 arg2, s16 arg3, s16 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8) {
    while (UNCACHED_SOUND_REQUESTS[arg8].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg8].unk8 = arg0;
    DAT_06063C30[arg8].unkC = arg1;
    DAT_06063C30[arg8].unk10 = arg2;
    DAT_06063C30[arg8].unk24 = arg3;
    DAT_06063C30[arg8].unk26 = arg4;
    DAT_06063C30[arg8].unk1C = arg5;
    DAT_06063C30[arg8].unk20 = arg6;
    DAT_06063C30[arg8].unk14 = 1;
    DAT_06063C30[arg8].unk18 = arg7;
    DAT_06063C30[arg8].unk4 = 2;
    DAT_06063C30[arg8].unk0 = 1;
}

void func_06014724(u8* arg0, u16* arg1, s32 arg2, s32 arg3, s32 arg4) {
    while (UNCACHED_SOUND_REQUESTS[arg4].unk0 != 0) {
        SOUND_REQUEST_WAIT();
    }

    DAT_06063C30[arg4].unk8 = arg0;
    DAT_06063C30[arg4].unkC = arg1;
    DAT_06063C30[arg4].unk10 = arg2;
    DAT_06063C30[arg4].unk14 = 1;
    DAT_06063C30[arg4].unk18 = arg3;
    DAT_06063C30[arg4].unk4 = 2;
    DAT_06063C30[arg4].unk0 = 1;
}

s32 func_0601476C(s32 arg0) {
    s32 amode;
    s32 i;
    s32* ndata;
    s32 err;

    if (arg0 != 0) {
        DAT_060440D0 = 0;
        return 1;
    }
    if (DAT_060440D0 == 0) {
        DAT_06063E70 = 1;
        if (DAT_06062258 > 0xE00000FF) {
            ((void (*)())func_06011F40)(7);
            for (i = 0; i < 0x36; i++) {
                if (DAT_06062290[i] != NULL) {
                    PcmClose(DAT_06062290[i], 0);
                    DAT_06062290[i] = NULL;
                }
            }
        }
        if (DAT_06062290[DAT_06062268] != NULL) {
            ((void (*)())func_06011F40)(7);
            GFS_NwStop(DAT_06062290[DAT_06062268]);
        }
        DAT_06062268 = DAT_06062258 & 0xFFF0FF;
        DAT_06063C1C = 0;
        DAT_060440D0 = 1;
        return 1;
    }
    if (DAT_060440D0 == 1) {
        if (DAT_06063C1C != 0) {
            return 1;
        }
        if (DAT_06062290[DAT_06062268] == NULL) {
            if (func_06014CB8(DAT_06062268) != 0) {
                DAT_06062258 = 0;
                DAT_06062268 = 0;
                DAT_06063E70 = 0;
                DAT_060440D0 = 0;
                return -1;
            }
        }
        PcmLseek(DAT_06062290[DAT_06062268], 0);
        DAT_060623B0[0] &= ~2;
        ndata = &DAT_06057C44;
        *ndata =
            func_06016B9C(DAT_06062290[DAT_06062268], DAT_06062378, 0x6800);
        DAT_060440D0 = 2;
    }
    if (DAT_060440D0 == 2) {
        err = GFS_NwExecOne(DAT_06062290[DAT_06062268]);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            PlaySfx(SET_STOP_MUSIC);
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_06062290[DAT_06062268], &amode, &DAT_06057C44);
        DAT_06063EB8 = DAT_06062378[8] << 0x18;
        DAT_06063EB8 |= DAT_06062378[9] << 0x10;
        DAT_06063EB8 |= DAT_06062378[10] << 8;
        DAT_06063EB8 |= DAT_06062378[11] & ~3;
        DAT_06063E60 = DAT_06063EB8;
        DAT_06062238 = DAT_06063EB8 / 2;
        DAT_060641D4 = DAT_06062378[12] << 0x18;
        DAT_060641D4 |= DAT_06062378[13] << 0x10;
        DAT_060641D4 |= DAT_06062378[14] << 8;
        DAT_060641D4 |= DAT_06062378[15];
        DAT_06064228 = DAT_06062378[16] << 8;
        DAT_06064228 |= DAT_06062378[17];
        DAT_060641EC = DAT_06062378[18] << 8;
        DAT_060641EC |= DAT_06062378[19];
        DAT_06063E74 = DAT_06062378[22] << 8;
        DAT_06063E74 |= DAT_06062378[23];
        DAT_06062264 = DAT_06062378[32] << 8;
        DAT_06062264 |= DAT_06062378[33];
        DAT_06063BF4 = DAT_06062378[38] << 8;
        DAT_06063BF4 |= DAT_06062378[39];
        DAT_060641EC = g_SaturnSoundValues64[DAT_06062258 % 0x100];
        if (DAT_060641EC > 0x7FFF) {
            DAT_060641EC = 0x7FFF;
        }
        DAT_06062368 = DAT_060641EC;
        if (DAT_06064208 == 0) {
            DAT_0606422C = DAT_06063C18 = DAT_06062388 = 0;
        } else {
            func_06016C08();
        }
        DAT_0606224C = 0;
        DAT_06063C10 = (DAT_060641EC / 2) - (DAT_060641EC / 8);
        DAT_06063BDC = DAT_06063C10 / 60;
        if (DAT_06063BDC == 0) {
            DAT_06063BDC = 1;
        }
        DAT_06063C20 = 0;
        DAT_06063E60 -= DAT_06057C44 - 0x800;
        DAT_06062370 = 1;
        DAT_060623B0[0] |= 2;
        DAT_06062230[0] = 1;
        DAT_06062230[1] = 0;
        DAT_06063E7C = 0;
        DAT_06063C08 = 1;
        DAT_06063E6C = 0;
        DAT_06064200 = 0;
        DAT_06063EAC = 0;
        DAT_0606225C = 1;
        DAT_06063BD4 = 0;
        DAT_06063E70 = 0;
        DAT_060440D0 = 0;
        return 0;
    }
}

// original name: RestartBgmStream
s32 func_06014B80(s32 arg0) {
    if (arg0 != 0) {
        DAT_060440D4 = 0;
        return 1;
    }
    if (DAT_060440D4 == 0) {
        if (DAT_06062290[DAT_06062268] == NULL) {
            return -1;
        }
        DAT_060623B0[0] &= ~2;
        DAT_0606225C = 0;
        func_06016C08();
        DAT_060440D4 = 1;
    }
    if (DAT_060440D4 != 1) {
        return DAT_060440D4;
    }
    if (DAT_060641D4 != -1 && func_06015140(0)) {
        return 1;
    }
    DAT_060623B0[0] |= 2;
    DAT_060440D4 = 0;
    return 0;
}

s32 func_06014C20(void) {
    if (DAT_06062280 == NULL) {
        return -1;
    }
    DAT_060623B0[1] |= 2;
    DAT_0606227C = 0;
    return 0;
}

// original name: OpenVoxFile
s32 func_06014C54(void) {
    if (DAT_06062280 != NULL) {
        ((void (*)())func_06011F40)(6);
        PcmClose(DAT_06062280, 1);
        DAT_06062280 = NULL;
    }

    DAT_06062280 = PcmOpen(0xF00000F0, 1);
    if (DAT_06062280 == NULL) {
        return -1;
    }

    DAT_060623B0[1] &= ~2;
    return 0;
}

s32 func_06014CB8(s32 arg0) {
    if (DAT_06062290[arg0] != NULL) {
        ((void (*)())func_06011F40)(7);
        PcmClose(DAT_06062290[arg0], 0);
        DAT_06062290[arg0] = 0;
    }

    DAT_06062290[arg0] = PcmOpen(arg0 + 0xE0000000, 0);
    if (DAT_06062290[arg0] == NULL)
        return -1;
    DAT_060623B0[0] &= ~2;
    GFS_SetGmode(DAT_06062290[arg0], GFS_GMODE_ERASE);
    return 0;
}

s32 func_06014D44(s32 arg0) {
    s32 amode;
    s32 err;
    u32* ptr;
    u32* ptr2;

    if (arg0 == 0) {
        DAT_060440E0 = 0;
        return 1;
    }
    if (DAT_060440E0 == 0) {
        if (DAT_06062280 != NULL) {
            GFS_NwStop(DAT_06062280);
        }
        if ((DAT_06063BD4 != 0) && (DAT_06063EB4 == 0)) {
            return 1;
        }
        if ((DAT_06063BE0 == 5) && (DAT_0606238C == 0)) {
            return 1;
        }
        DAT_06062250 = 1;
        ptr = DAT_06039414;
        if ((DAT_06062280 == NULL) || (arg0 >= (ptr[1] + 1)) ||
            (DAT_06064218 == 0)) {
            DAT_06062250 = 0;
            return -1;
        }
        ptr2 = DAT_06039414 + 2 + (arg0 - 1) * 2;
        PcmLseek(DAT_06062280, ptr2[0]);
        DAT_06063EC0 = 1;
        DAT_06063EB0 = DAT_060641F0 = DAT_060623C0 = ptr2[1];
        DAT_06063E78 = -1;
        DAT_06057C4C = func_06016B9C(DAT_06062280, &DAT_06062244[0], 0x2000);
        DAT_060440E0 = 1;
    }
    if (DAT_060440E0 == 1) {
        err = GFS_NwExecOne(DAT_06062280);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            PlaySfx(SET_STOP_MUSIC);
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_06062280, &amode, &DAT_06057C4C);
        if (DAT_060641F0 > DAT_06057C4C) {
            DAT_060641F0 -= DAT_06057C4C;
            DAT_06063E80 = 0x2000;
            DAT_060623B0[1] |= 2;
        } else {
            DAT_060641F0 = 0;
            DAT_06063E80 = 0x2000;
            DAT_060623B0[1] &= ~2;
        }
        DAT_06062248 = 0;
        DAT_060623BC = 0;
        DAT_06062380[0] = 1;
        DAT_06062380[1] = 0;
        DAT_06063C04 = 0;
        DAT_060641F8 = 0;
        DAT_06062240 = 1;
        DAT_0606227C = 1;
        DAT_06062250 = 0;
        DAT_060440E0 = 0;
        return 0;
    }
}

s32 func_06014F3C(s32 arg0) {
    s32 amode;
    s32 err;

    if (arg0 != 0) {
        DAT_060440E4 = 0;
        return 1;
    }
    if (DAT_060440E4 == 0) {
        if ((DAT_06063E60 != 0) && (DAT_06063BE0 != 8) && (DAT_06063BE0 != 1)) {
            if (DAT_06062230[DAT_06063C08] == 0) {
                if (DAT_06063E60 > 0x6000) {
                    s32* ndata = &DAT_06057C50;
                    *ndata = func_06016BBC(DAT_06062290[DAT_06062268],
                                           DAT_06062270[DAT_06062370], 0x6000);
                    DAT_060440E4 = 1;
                } else {
                    s32* ndata = &DAT_06057C50;
                    *ndata =
                        func_06016BBC(DAT_06062290[DAT_06062268],
                                      DAT_06062270[DAT_06062370], DAT_06063E60);
                    DAT_060440E4 = 2;
                }
            } else {
                DAT_060440E4 = 0;
                return 0;
            }
        } else {
            DAT_060440E4 = 0;
            return 0;
        }
    }

    if (DAT_060440E4 == 1) {
        err = GFS_NwExecOne(DAT_06062290[DAT_06062268]);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            PlaySfx(SET_STOP_MUSIC);
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_06062290[DAT_06062268], &amode, &DAT_06057C50);
        DAT_06062230[DAT_06063C08] = 1;
        DAT_06063C08 = (DAT_06063C08 + 1) % 2;
        DAT_06063E60 -= 0x6000;
        DAT_06062370 = (DAT_06062370 + 1) % 2;
        DAT_0606238C = 0;
        DAT_060440E4 = 0;
        return 0;
    }
    if (DAT_060440E4 == 2) {
        err = GFS_NwExecOne(DAT_06062290[DAT_06062268]);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            PlaySfx(SET_STOP_MUSIC);
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_06062290[DAT_06062268], &amode, &DAT_06057C50);
        DAT_06062230[DAT_06063C08] = 1;
        DAT_06063C08 = (DAT_06063C08 + 1) % 2;
        DAT_06063E60 = 0;
        DAT_060623B0[0] &= ~2;
        DAT_0606238C = 0;
        DAT_060440E4 = 0;
        return 0;
    }
}

const u32 DAT_0601513C = 0xAAAAAAAB;

// _BgmCdLoadWithLoop
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6015140, func_06015140);

// original name: VoxCdLoad
s32 func_060155CC(s32 arg0) {
    s32 amode;
    s32 err;

    if (arg0 != 0) {
        DAT_060440EC = 0;
        return 1;
    }
    if (DAT_060440EC == 0) {
        if ((DAT_06063BD4 != 0) && (DAT_06063EB4 == 0)) {
            return 1;
        }
        if ((DAT_06063BE0 == 5) && (DAT_0606238C == 0)) {
            return 1;
        }
        if ((DAT_060641F0 != 0) && (DAT_06064214 != 8) && (DAT_06064214 != 1) &&
            (DAT_06062380[DAT_06062240] == 0)) {
            if (DAT_060641F0 > 0x2000) {
                s32* ndata = &DAT_06057C5C;
                *ndata = func_06016B9C(
                    DAT_06062280, &DAT_06062244[DAT_06063E80], 0x2000);
                DAT_060440EC = 1;
            } else {
                s32* ndata = &DAT_06057C5C;
                *ndata = func_06016B9C(
                    DAT_06062280, &DAT_06062244[DAT_06063E80], DAT_060641F0);
                DAT_060440EC = 2;
            }
        } else {
            DAT_060440EC = 0;
            return 0;
        }
    }
    if (DAT_060440EC == 1) {
        err = GFS_NwExecOne(DAT_06062280);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            PlaySfx(SET_STOP_MUSIC);
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_06062280, &amode, &DAT_06057C5C);
        DAT_06062380[DAT_06062240] = 1;
        DAT_06062240 = (DAT_06062240 + 1) % 2;
        DAT_060641F0 -= 0x2000;
        DAT_06063E80 = (DAT_06063E80 + 0x2000) % 0x4000;
        DAT_060440EC = 0;
        return 0;
    }
    if (DAT_060440EC == 2) {
        err = GFS_NwExecOne(DAT_06062280);
        DAT_060642E0 = err;
        if (DAT_060642E0 == GFS_ERR_CDRD) {
            PlaySfx(SET_STOP_MUSIC);
            return -1;
        }
        if (DAT_060642E0 != GFS_SVR_COMPLETED) {
            return 1;
        }
        GFS_NwGetStat(DAT_06062280, &amode, &DAT_06057C5C);
        DAT_06062380[DAT_06062240] = 1;
        DAT_06062240 = (DAT_06062240 + 1) % 2;
        DAT_060623B0[1] &= ~2;
        DAT_060641F0 = 0;
        DAT_060440EC = 0;
        return 2;
    }
}

const u32 DAT_060157C8 = 0xAAAAAAAB;

void func_060157CC(void);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f60157CC, func_060157CC);

void func_06015E68(void);
INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6015E68, func_06015E68);

void func_06016614(void) {
    if (DAT_060641D4 == -1) {
        func_060157CC();
    } else {
        func_06015E68();
    }
}

void func_06016644(void) {
    SndPcmPlayAdr pcm_adr;
    SndPcmStartPrm sprm;
    u32 size;

    switch (DAT_06064214 % 0x10) {
    case 2:
        DAT_060440FC = 0;
        if (DAT_0606227C != 0) {
            ((void (*)())func_060145F8)(
                &DAT_06062244[0], &DAT_06063EBC[0], 0x100, 0, 0, 1);
            DAT_06063C04 = (DAT_06063C04 + 0x100) % 0x4000;
            DAT_06063EB0 -= 0x100;
            DAT_0606420C = 0x200;
            DAT_0606227C = 0;
            DAT_06064214++;
        } else {
            if (DAT_06063EB0 != 0) {
                if (DAT_06063EB0 > 0x100) {
                    ((void (*)())func_06014658)(
                        &DAT_06062244[DAT_06063C04],
                        &DAT_06063EBC[DAT_0606420C], 0x100, 1);
                    DAT_06063EB0 -= 0x100;
                    DAT_06063C04 = (DAT_06063C04 + 0x100) % 0x4000;
                    DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
                    DAT_06064214++;
                } else {
                    ((void (*)())func_06014658)(
                        &DAT_06062244[DAT_06063C04],
                        &DAT_06063EBC[DAT_0606420C], DAT_06063EB0, 1);
                    size = 0x100 - DAT_06063EB0;
                    if (size != 0) {
                        memset(&DAT_06063EBC[DAT_0606420C] + (DAT_06063EB0 * 2),
                               0, size);
                    }
                    DAT_06063C04 += DAT_06063EB0;
                    DAT_06063EB0 = 0;
                    DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
                    DAT_06064214 += 2;
                }
            } else {
                DAT_06064214 = 7;
            }
        }
        if ((DAT_06063C04 % 0x2000) == 0) {
            DAT_06062380[DAT_060641F8] = 0;
            DAT_060641F8 = (DAT_060641F8 + 1) % 2;
        }
        break;

    case 3:
        if (DAT_06063EB0 != 0) {
            if (DAT_06063EB0 > 0x100) {
                ((void (*)())func_06014658)(
                    &DAT_06062244[DAT_06063C04], &DAT_06063EBC[DAT_0606420C],
                    0x100, 1);
                DAT_06063EB0 -= 0x100;
                DAT_06063C04 = (DAT_06063C04 + 0x100) % 0x4000;
                DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
                DAT_06064214++;
            } else {
                ((void (*)())func_06014658)(
                    &DAT_06062244[DAT_06063C04], &DAT_06063EBC[DAT_0606420C],
                    DAT_06063EB0, 1);
                size = 0x100 - DAT_06063EB0;
                if (size != 0) {
                    memset(&DAT_06063EBC[DAT_0606420C] + (DAT_06063EB0 * 2), 0,
                           size);
                }
                DAT_06063C04 += DAT_06063EB0;
                DAT_06063EB0 = 0;
                DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
                DAT_06064214++;
            }
        } else {
            DAT_06064214 = 7;
        }
        if ((DAT_06063C04 % 0x2000) == 0) {
            DAT_06062380[DAT_060641F8] = 0;
            DAT_060641F8 = (DAT_060641F8 + 1) % 2;
        }
        break;

    case 4:
        DAT_060643C6 = 2;
        SND_PRM_MODE(sprm) = SND_MD_16;
        SND_PRM_SADR(sprm) = 0x7800;
        SND_PRM_SIZE(sprm) = 0x2000;
        SND_PRM_NUM(DAT_06064440) = 6;
        DAT_06063EA8 = DAT_06064498 =
            g_SaturnSoundValues512[DAT_06062254 & 0xFFFFF];
        if (DAT_06064350 != 0) {
            DAT_06064498 = 0;
        }
        SND_PRM_TL(DAT_06064440) = 0xFF;
        SND_PRM_LEV(DAT_06064440) = 7;
        SND_PRM_PAN(DAT_06064440) = 0;
        SND_PRM_PICH(DAT_06064440) = 0x7800;
        SND_L_EFCT_IN(DAT_06064440) = 0;
        SND_L_EFCT_LEV(DAT_06064440) = 0;
        SND_R_EFCT_IN(DAT_06064440) = 0;
        SND_R_EFCT_LEV(DAT_06064440) = 0;
        SND_StartPcmTL(&sprm, &DAT_06064440);
        DAT_06064214++;
        if (DAT_06063EB0 == 0) {
            DAT_06064214++;
        }
        break;

    case 5:
        SND_GetPcmPlayAdr(&pcm_adr, 6);
        if ((pcm_adr.radr == (DAT_0606420C / 0x1000)) &&
            (DAT_0606420C % 0x1000) == 0) {
            break;
        }
        if (DAT_06062380[DAT_060641F8] == 0) {
            memset(&DAT_06063EBC[DAT_0606420C], 0, 0x400);
            DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
            break;
        }
        if (DAT_06063EB0 != 0) {
            if (DAT_06063EB0 > 0x100) {
                ((void (*)())func_06014658)(
                    &DAT_06062244[DAT_06063C04], &DAT_06063EBC[DAT_0606420C],
                    0x100, 1);
                DAT_06063EB0 -= 0x100;
                DAT_06063C04 = (DAT_06063C04 + 0x100) % 0x4000;
                DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
            } else {
                ((void (*)())func_06014658)(
                    &DAT_06062244[DAT_06063C04], &DAT_06063EBC[DAT_0606420C],
                    DAT_06063EB0, 1);
                size = 0x100 - DAT_06063EB0;
                if (size != 0) {
                    memset(&DAT_06063EBC[DAT_0606420C] + (DAT_06063EB0 * 2), 0,
                           size);
                }
                DAT_06063C04 += DAT_06063EB0;
                DAT_06063EB0 = 0;
                DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
                DAT_06064214++;
            }
        }
        if ((DAT_06063C04 % 0x2000) == 0) {
            DAT_06062380[DAT_060641F8] = 0;
            DAT_060641F8 = (DAT_060641F8 + 1) % 2;
        }
        break;

    case 6:
        SND_GetPcmPlayAdr(&pcm_adr, 6);
        if (pcm_adr.radr != (DAT_0606420C / 0x1000)) {
            memset(&DAT_06063EBC[DAT_0606420C], 0, 0x400);
            DAT_060440F8 = DAT_0606420C + 0x200;
            DAT_060440FC = 1;
        } else if (DAT_0606420C & 0xF00) {
            memset(&DAT_06063EBC[DAT_0606420C], 0, 0x400);
            DAT_0606420C = (DAT_0606420C + 0x200) % 0x2000;
        }
        if (DAT_060440FC == 1) {
            if (pcm_adr.radr == (DAT_0606420C / 0x1000)) {
                DAT_06064214++;
            } else {
                memset(&DAT_06063EBC[DAT_060440F8], 0, 0x400);
                DAT_060440F8 = (DAT_060440F8 + 0x200) % 0x2000;
            }
        }
        break;

    case 7:
        SND_StopPcm2(1);
        break;
    }
}

GfsHn PcmOpen(s32 code, s32 arg1) {
    u8 name[0x10];
    code2name(code, name);
    return func_06017F5C(name);
}

s32 PcmLseek(GfsHn gfs, Sint32 offset) {
    s32 sector = GFS_ByteToSct(gfs, offset + 1);
    return GFS_Seek(gfs, sector - 1, GFS_SEEK_SET);
}

s32 func_06016B9C(GfsHn gfs, void* buf, s32 nbyte) {
    return func_06017FA4(buf, nbyte, gfs);
}

s32 func_06016BBC(GfsHn gfs, void* buf, s32 nbyte) {
    return func_06017FA4(buf, nbyte, gfs);
}

void PcmClose(GfsHn gfs, s32 arg1) {
    GFS_Close(gfs);
    DAT_060623B0[arg1] = 0;
}

void func_06016C08(void) {
    s32* var_r8 = &DAT_06064208;

    // func_06012154 is defined above with a u32 parameter; the call site passes
    // its argument as a 16-bit value.
    if (*var_r8 == 0xFF0000F8) {
        ((void (*)(s16))func_06012154)(0x78);
    } else if (*var_r8 == 0xFF0000F9) {
        ((void (*)(s16))func_06012154)(0xF0);
    } else {
        return;
    }

    DAT_06063C18 = DAT_060641EC;
    *var_r8 = 0;
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6016C60, func_06016C60);

void func_06016D84(void) {
    u32 var_r0;
    u32 var_r0_2;
    u32 var_r2;

    if ((DAT_06064214 == 5) && (DAT_0606423C != 0)) {
        if (DAT_06064384 != 0) {
            var_r2 = DAT_06064498;
            var_r0 = DAT_06063EA8 / DAT_06064384;
            if (var_r0 < 0x10) {
                var_r0 = 0x10;
            }
            if (var_r2 < var_r0) {
                var_r2 = 0;
            } else {
                var_r2 -= var_r0;
            }
            DAT_06064498 = var_r2;
            if (DAT_06064498 == 0) {
                DAT_0606423C = 0;
                if (DAT_060644E4 == 0) {
                    ((void (*)())func_060120A0)();
                }
            }
        } else if (DAT_06064350 != 0) {
            if ((DAT_06064488 != 0) && (var_r2 = 0, (DAT_06064498 == 0))) {
                DAT_06064488--;
            } else {
                var_r2 = DAT_06064498;
            }
            var_r0_2 = DAT_06063EA8 / DAT_06064350;
            if (var_r0_2 < 0x10) {
                var_r0_2 = 0x10;
            }
            var_r2 += var_r0_2;
            if (var_r2 > DAT_06063EA8) {
                var_r2 = DAT_06063EA8;
            }
            DAT_06064498 = var_r2;
            if (DAT_06064498 == DAT_06063EA8) {
                DAT_0606423C = 0;
                DAT_06064350 = 0;
            }
        }
    }
    if ((DAT_06064498 == 0) && (DAT_060644E4 == 1)) {
        DAT_060644E4 = 0;
        func_06012474();
    }
}

void func_06016E84(void) {
    u32 var_r0;
    u32 var_r2;

    if (DAT_06064300 == 5) {
        if (DAT_06064430 != 0) {
            var_r2 = DAT_0606448C;
            var_r0 = var_r2 / DAT_060642F4;
            if (var_r0 < 0x10) {
                var_r0 = 0x10;
            }
            if (var_r2 < var_r0) {
                var_r2 = 0;
            } else {
                var_r2 -= var_r0;
            }
            DAT_0606448C = var_r2;
            if (DAT_0606448C == 0) {
                DAT_06064430 = 0;
            }
        }
    }
}

// ZOE apparently has a later version of this same library
// https://github.com/Joy-Division/old-zoe/blob/51af2e237d75aa27bc1e4803f08bdf48902fa90c/module/sound/sd_file.c#L545

// func_06016EE4
void code2name(u32 code, u8* name) {
    if (code >= 0xE0000000 && code < 0xE0010000) {
        name[0] = 'S';
        name[1] = 'D';
    }
    if (code >= 0xF0000000 && code < 0xF0010000) {
        name[0] = 'S';
        name[1] = 'D';
    }
    if (code >= 0xFE000000 && code < 0xFE010000) {
        name[0] = 'W';
        name[1] = 'V';
    }

    name[2] = num2char((code >> 4) & 0xF);
    name[3] = num2char(code & 0xF);

    name[4] = '.';
    name[5] = 'P';
    name[6] = 'C';
    name[7] = 'M';
    name[8] = '\0';
}

// func_06016F9C
char num2char(u32 num) {
    num &= 0xF;

    if (num < 10) {
        num += '0';
    } else {
        num -= 10;
        num += 'A';
    }
    return num;
}

s32 func_06016FB8(void) {
    if (DAT_06064338 != NULL) {
        ((void (*)())func_06011F40)(5);
        ((void (*)())PcmClose)(DAT_06064338, 2);
        DAT_06064338 = NULL;
    }

    DAT_06064338 = ((GfsHn(*)())PcmOpen)(0xF00000F5, 2);
    if (DAT_06064338 == NULL)
        return -1;

    DAT_060623B0[2] &= ~2;
    return 0;
}

// original name: StartvoxvdStream
s32 func_0601701C(s32 arg0) {
    u8 var_r1;
    s32 ret;

    if (arg0 == 0) {
        DAT_06044104 = 0;
        return 1;
    }

    if (DAT_06044104 == 0) {
        DAT_06064234 = 1;
        DAT_06057C60 = g_SaturnSoundCommands[arg0].command;
        if ((DAT_06057C60 & 0x2000) == 0) {
            if ((DAT_06057C60 & 0xFF00) == 0x1000) {
                DAT_06064348 = &DAT_0603A578;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1100) {
                DAT_06064348 = &DAT_0603A5CC;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1200) {
                DAT_06064348 = &DAT_0603A650;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1300) {
                DAT_06064348 = &DAT_0603A6EC;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1400) {
                DAT_06064348 = &DAT_0603A770;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1500) {
                DAT_06064348 = &DAT_0603A7D0;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1600) {
                DAT_06064348 = &DAT_0603A890;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1700) {
                DAT_06064348 = &DAT_0603A8B4;
            } else if ((DAT_06057C60 & 0xFF00) == 0x1800) {
                DAT_06064348 = &DAT_0603A974;
            }
        } else {
            if ((DAT_06057C60 & 0xFF00) == 0x2000) {
                DAT_06064348 = &DAT_0603A998;
            } else if ((DAT_06057C60 & 0xFF00) == 0x2100) {
                DAT_06064348 = &DAT_0603A9E0;
            } else if ((DAT_06057C60 & 0xFF00) == 0x2200) {
                DAT_06064348 = &DAT_0603AA1C;
            }
        }
        if ((DAT_06057C60 & 0x2000) == 0) {
            if (DAT_06064390 == NULL) {
                return -1;
            }
            if ((DAT_06057C60 & 0xFF00) == 0x1000) {
                DAT_060644EC = &DAT_0603A580[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1100) {
                DAT_060644EC = &DAT_0603A5D4[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1200) {
                DAT_060644EC = &DAT_0603A658[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1300) {
                DAT_060644EC = &DAT_0603A6F4[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1400) {
                DAT_060644EC = &DAT_0603A778[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1500) {
                DAT_060644EC = &DAT_0603A7D8[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1600) {
                DAT_060644EC = &DAT_0603A898[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1700) {
                DAT_060644EC = &DAT_0603A8BC[((DAT_06057C60 & 0xFF) - 1) * 12];
            } else if ((DAT_06057C60 & 0xFF00) == 0x1800) {
                DAT_060644EC = &DAT_0603A97C[((DAT_06057C60 & 0xFF) - 1) * 12];
            }
        } else {
            if (DAT_060643D0 == NULL) {
                return -1;
            }
        }
        if ((DAT_06057C60 & 0xFF00) == 0x2000) {
            DAT_060644EC = &DAT_0603A9A0[((DAT_06057C60 & 0xFF) - 1) * 12];
        } else if ((DAT_06057C60 & 0xFF00) == 0x2100) {
            DAT_060644EC = &DAT_0603A9E8[((DAT_06057C60 & 0xFF) - 1) * 12];
        } else if ((DAT_06057C60 & 0xFF00) == 0x2200) {
            DAT_060644EC = &DAT_0603AA24[((DAT_06057C60 & 0xFF) - 1) * 12];
        }

        DAT_06044104 = 1;
    }
    if (DAT_06044104 == 1) {
        if ((DAT_060644E0 == 0) && (DAT_06063BE0 != 0)) {
            return 1;
        }
        if ((DAT_06057C60 & 0x2000) == 0) {
            DAT_060644E8 = DAT_00211800;
        } else {
            DAT_060644E8 = DAT_0022A000;
        }
        DAT_060644E8 += DAT_060644EC->unk0;
        DAT_0606449C = g_SaturnSoundCommands[arg0].unk1 << 8;
        DAT_0606448C = DAT_0606449C;
        DAT_06064344 = 1;
        DAT_06064360 = DAT_060644CC = DAT_06064340 = DAT_060644EC->unk4;
        ret =
            func_060180E0(DAT_060644EC->unk8, g_SaturnSoundCommands[arg0].unk0);
        DAT_0606447C = ret;
        var_r1 = DAT_060644EC->unkA;
        if (DAT_06064394 != -1) {
            if (var_r1 != 0) {
                if ((DAT_06057C60 & 0x2000) == 0) {
                    DAT_06064394 = DAT_0603A514[var_r1];
                } else {
                    DAT_06064394 = DAT_0603A574[var_r1];
                }
            } else {
                DAT_06064394 = 0;
            }
        }
        DAT_0606438C = 0;
        DAT_06064334 = 0;
        DAT_06064490[0] = 1;
        DAT_06064490[1] = 0;
        DAT_06064408 = 0;
        DAT_06064484 = 0;
        DAT_0606434C = 0;
        DAT_06064238 = 1;
        DAT_06064234 = 0;
        if ((DAT_06063BE0 == 0) && (DAT_06062388 == 0)) {
            DAT_0606432C = 0;
        }
        DAT_06044104 = 0;
        return 0;
    }
    return DAT_06044104;
}

void func_060174D8(void) {
    if (DAT_06064394 == -1) {
        func_06017508();
    } else {
        func_06017988();
    }
}

#ifdef SATZ
void sotn_snd_ram_copy(u8* dst, const void* src, u32 count);
void sotn_snd_ram_clear(u8* dst, u32 count);
#undef memcpy
#undef memset
#define memcpy(dst, src, count) sotn_snd_ram_copy((u8*)(dst), (src), (count))
#define memset(dst, value, count) sotn_snd_ram_clear((u8*)(dst), (count))
#endif

// original name: voxvdSpuTransOnmemNoloop
void func_06017508(void) {
    SndPcmPlayAdr pcm_adr;
    u32 size;

    switch (DAT_06064300 % 0x10) {
    case 2:
        DAT_06044108 = 0;
        DAT_0604410C = 0;
        if (DAT_06064238 != 0) {
            if (DAT_06064360 > 0x800) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, 0x800);
                DAT_060644E8 += 0x800;
                DAT_06064408 = (DAT_06064408 + 0x800) % 0x2000;
                DAT_06064360 -= 0x800;
                DAT_0606434C = 0x800;
                DAT_06064238 = 0;
                DAT_06064300 = 4;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                size = 0x800 - DAT_06064360;
                if (size != 0) {
                    memset(&DAT_06064480[DAT_0606434C] + DAT_06064360, 0, size);
                }
                DAT_06064408 = (DAT_06064408 + DAT_06064360) % 0x2000;
                DAT_0606434C = 0x800;
                DAT_06064360 = 0;
                DAT_06064238 = 0;
                DAT_06064300 = 4;
            }
        } else {
            if (DAT_06064360 != 0) {
                if (DAT_06064360 > 0x800) {
                    memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, 0x800);
                    DAT_060644E8 += 0x800;
                    DAT_06064360 -= 0x800;
                    DAT_06064408 = (DAT_06064408 + 0x800) % 0x2000;
                    DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
                    DAT_06064300 = 4;
                } else {
                    memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8,
                           DAT_06064360);
                    DAT_060644E8 += DAT_06064360;
                    size = 0x800 - DAT_06064360;
                    if (size != 0) {
                        memset(&DAT_06064480[DAT_0606434C] + DAT_06064360, 0,
                               size);
                    }
                    DAT_06064408 = (DAT_06064408 + DAT_06064360) % 0x2000;
                    DAT_06064360 = 0;
                    DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
                    DAT_06064300 = 4;
                }
            } else {
                DAT_06064300 = 7;
            }
        }

        if ((DAT_06064408 % 0x1000) == 0) {
            DAT_06064490[DAT_06064484] = 0;
            DAT_06064484 = (DAT_06064484 + 1) % 2;
        }
        /* fallthrough */
    case 4:
        DAT_06064379 = 2;
        SND_PRM_MODE(DAT_06064368) = SND_MD_8;
        SND_PRM_SADR(DAT_06064368) = 0x7600;
        SND_PRM_SIZE(DAT_06064368) = 0x2000;
        SND_PRM_NUM(DAT_06064460) = 5;
        SND_PRM_LEV(DAT_06064460) = 7;
        SND_PRM_PAN(DAT_06064460) = 0;
        SND_PRM_PICH(DAT_06064460) = DAT_0606447C;
        SND_L_EFCT_IN(DAT_06064460) = 0;
        SND_L_EFCT_LEV(DAT_06064460) = DAT_060642D0;
        SND_R_EFCT_IN(DAT_06064460) = 0;
        SND_R_EFCT_LEV(DAT_06064460) = DAT_060642D0;
        SND_PRM_TL(DAT_06064460) = 0xFF;
        SND_StartPcmTL(&DAT_06064368, &DAT_06064460);
        DAT_06064300++;
        if (DAT_06064360 == 0) {
            DAT_06064300++;
        }
        break;

    case 5:
        SND_GetPcmPlayAdr(&pcm_adr, 5);
        if (pcm_adr.radr == (DAT_0606434C / 0x1000) &&
            (DAT_0606434C % 0x1000) == 0) {
            break;
        }
        if (DAT_06064360 != 0) {
            if (DAT_06064360 > 0x800) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, 0x800);
                DAT_060644E8 += 0x800;
                DAT_06064360 -= 0x800;
                DAT_06064408 = (DAT_06064408 + 0x800) % 0x2000;
                DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                size = 0x800 - DAT_06064360;
                if (size != 0) {
                    memset(&DAT_06064480[DAT_0606434C] + DAT_06064360, 0, size);
                }
                DAT_06064408 += DAT_06064360;
                DAT_06064360 = 0;
                DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
                DAT_06064300++;
            }
        }
        if ((DAT_06064408 % 0x1000) == 0) {
            DAT_06064490[DAT_06064484] = 0;
            DAT_06064484 = (DAT_06064484 + 1) % 2;
        }
        break;

    case 6:
        SND_GetPcmPlayAdr(&pcm_adr, 5);
        if (DAT_0604410C == 0) {
            if (pcm_adr.radr != (DAT_0606434C / 0x1000)) {
                memset(&DAT_06064480[DAT_0606434C], 0, 0x800);
                DAT_06044108 = (DAT_0606434C + 0x800) % 0x2000;
                DAT_0604410C = 1;
            } else if (DAT_0606434C & 0x800) {
                memset(&DAT_06064480[DAT_0606434C], 0, 0x800);
                DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
            }
        }
        if (DAT_0604410C == 1) {
            if (pcm_adr.radr == (DAT_0606434C / 0x1000)) {
                DAT_06064300++;
            } else if (DAT_06044108 % 0x1000) {
                memset(&DAT_06064480[DAT_06044108], 0, 0x800);
                DAT_06044108 = (DAT_06044108 + 0x800) % 0x2000;
            }
        }
        break;

    case 7:
        SND_StopPcm(5);
        break;
    }
}

void func_06017988(void) {
    SndPcmPlayAdr pcm_adr;
    u32 size;

    switch (DAT_06064300 % 0x10) {
    case 2:
        DAT_06044110 = 0;
        DAT_06044114 = 0;
        if (DAT_06064238 != 0) {
            if (DAT_06064360 > 0x800) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, 0x800);
                DAT_060644E8 += 0x800;
                DAT_06064408 = (DAT_06064408 + 0x800) % 0x2000;
                size = 0;
                DAT_06064360 -= 0x800;
                DAT_0606434C = 0x800;
                DAT_06064238 = 0;
                DAT_06064300 = 4;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                size = 0x800 - DAT_06064360;
                DAT_06064408 = (DAT_06064408 + DAT_06064360) % 0x2000;
                DAT_0606434C = DAT_06064360;
                DAT_06064360 = 0;
                DAT_06064238 = 0;
                DAT_06064300 = 4;
            }
        } else if (DAT_06064360 != 0) {
            if (DAT_06064360 > 0x800) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, 0x800);
                DAT_060644E8 += 0x800;
                DAT_06064360 -= 0x800;
                DAT_06064408 = (DAT_06064408 + 0x800) % 0x2000;
                DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
                size = 0;
                DAT_06064300 = 4;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                size = 0x800 - DAT_06064360;
                DAT_06064408 = (DAT_06064408 + DAT_06064360) % 0x2000;
                DAT_0606434C = (DAT_0606434C + DAT_06064360) % 0x2000;
                DAT_06064360 = 0;
                DAT_06064300 = 4;
            }
        }
        while (size != 0) {
            DAT_06064360 = DAT_06064340 - DAT_06064394;
            DAT_060644E8 -= DAT_06064360;
            if (DAT_06064360 >= size) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, size);
                DAT_060644E8 += size;
                DAT_06064408 = (DAT_06064408 + size) % 0x2000;
                DAT_06064360 -= size;
                DAT_0606434C = (DAT_0606434C + size) % 0x2000;
                size = 0;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                DAT_06064408 = (DAT_06064408 + DAT_06064360) % 0x2000;
                DAT_0606434C = (DAT_0606434C + DAT_06064360) % 0x2000;
                size -= DAT_06064360;
                DAT_06064360 = 0;
            }
        }
        if (DAT_06064360 == 0) {
            DAT_06064360 = DAT_06064340 - DAT_06064394;
            DAT_060644E8 -= DAT_06064360;
        }
        if ((DAT_06064408 % 0x2000) == 0) {
            DAT_06064490[DAT_06064484] = 0;
            DAT_06064484 = (DAT_06064484 + 1) % 2;
        }
        /* fallthrough */
    case 4:
        DAT_06064379 = 2;
        SND_PRM_MODE(DAT_06064368) = SND_MD_8;
        SND_PRM_SADR(DAT_06064368) = 0x7600;
        SND_PRM_SIZE(DAT_06064368) = 0x2000;
        SND_PRM_NUM(DAT_06064460) = 5;
        SND_PRM_LEV(DAT_06064460) = 7;
        SND_PRM_PAN(DAT_06064460) = 0;
        SND_PRM_PICH(DAT_06064460) = DAT_0606447C;
        SND_L_EFCT_IN(DAT_06064460) = 0;
        SND_L_EFCT_LEV(DAT_06064460) = DAT_060642D0;
        SND_R_EFCT_IN(DAT_06064460) = 0;
        SND_R_EFCT_LEV(DAT_06064460) = DAT_060642D0;
        SND_PRM_TL(DAT_06064460) = 0xFF;
        SND_StartPcmTL(&DAT_06064368, &DAT_06064460);
        DAT_06064300++;
        if (DAT_06064360 == 0) {
            DAT_06064300++;
        }
        break;

    case 5:
        SND_GetPcmPlayAdr(&pcm_adr, 5);
        if (pcm_adr.radr == (DAT_0606434C / 0x1000) &&
            (DAT_0606434C % 0x1000) == 0) {
            return;
        }
        if (DAT_06064360 != 0) {
            if (DAT_06064360 > 0x800) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, 0x800);
                DAT_060644E8 += 0x800;
                DAT_06064360 -= 0x800;
                DAT_06064408 = (DAT_06064408 + 0x800) % 0x2000;
                DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
                size = 0;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                size = 0x800 - DAT_06064360;
                DAT_06064408 += DAT_06064360;
                DAT_0606434C = (DAT_0606434C + DAT_06064360) % 0x2000;
                DAT_06064360 = 0;
            }
        }
        while (size != 0) {
            DAT_06064360 = DAT_06064340 - DAT_06064394;
            DAT_060644E8 -= DAT_06064360;
            if (DAT_06064360 >= size) {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, size);
                DAT_060644E8 += size;
                DAT_06064408 = (DAT_06064408 + size) % 0x2000;
                DAT_06064360 -= size;
                DAT_0606434C = (DAT_0606434C + size) % 0x2000;
                size = 0;
            } else {
                memcpy(&DAT_06064480[DAT_0606434C], DAT_060644E8, DAT_06064360);
                DAT_060644E8 += DAT_06064360;
                DAT_06064408 = (DAT_06064408 + DAT_06064360) % 0x2000;
                DAT_0606434C = (DAT_0606434C + DAT_06064360) % 0x2000;
                size -= DAT_06064360;
                DAT_06064360 = 0;
            }
        }
        if (DAT_06064360 == 0) {
            DAT_06064360 = DAT_06064340 - DAT_06064394;
            DAT_060644E8 -= DAT_06064360;
        }
        if ((DAT_06064408 % 0x2000) == 0) {
            DAT_06064490[DAT_06064484] = 0;
            DAT_06064484 = (DAT_06064484 + 1) % 2;
        }
        break;

    case 6:
        SND_GetPcmPlayAdr(&pcm_adr, 5);
        if (pcm_adr.radr != (DAT_0606434C / 0x1000)) {
            memset(&DAT_06064480[DAT_0606434C], 0, 0x800);
            DAT_06044110 = (DAT_0606434C + 0x800) % 0x2000;
            DAT_06044114 = 1;
        } else if (DAT_0606434C & 0x800) {
            memset(&DAT_06064480[DAT_0606434C], 0, 0x800);
            DAT_0606434C = (DAT_0606434C + 0x800) % 0x2000;
        }
        if (DAT_06044114 == 1) {
            if (pcm_adr.radr == (DAT_0606434C / 0x1000)) {
                DAT_06064300++;
            } else {
                memset(&DAT_06064480[DAT_06044110], 0, 0x800);
                DAT_06044110 = (DAT_06044110 + 0x800) % 0x2000;
            }
        }
        break;

    case 7:
        SND_StopPcm2(5);
        break;
    }
}

#ifdef SATZ
#undef memcpy
#undef memset
#endif

// original name: RestartvoxvdStream
s32 func_06017F28(void) {
    if (DAT_06064338 == NULL) {
        return -1;
    } else {
        DAT_060623B0[2] |= 2;
        DAT_06064238 = 0;
        return 0;
    }
}

GfsHn func_06017F5C(char* fname) {
    GfsHn handle;

    GFS_SetDir(&DAT_06063E90);
    handle = GFS_Open(GFS_NameToId(fname));
    GFS_NwStop(handle);
    return handle;
}

// original name: dat_read
s32 func_06017FA4(void* buf, Sint32 nbyte, GfsHn gfs) {
    s32 sector;

    sector = GFS_ByteToSct(gfs, nbyte);
    if (GFS_NwFread(gfs, sector, buf, nbyte) != GFS_ERR_OK) {
        return -1;
    }
    return sector * 0x800;
}

void func_06017FF4(s32 arg0, s32 arg1) {
    arg1 = (0x7FFF - arg1) >> 7;
    if (arg0 == 1) {
        arg1 = (arg1 * 0x50) / 0x80;
    }
    func_06018034(arg1);
}

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6018034, func_06018034);

u16 func_060180E0(u32 arg0, s32 arg1) {
    u32 uVar3;
    u32 uVar4;
    s32 scale[13] = {0x0,    0xF39,  0x1F5A, 0x3070, 0x428A, 0x55B8, 0x6A0A,
                     0x7F91, 0x9660, 0xAE8A, 0xC824, 0xE343, 0x10000};
    s32 shift[13] = {5, 4, 3, 2, 1, 0, 1, 2, 3, 4, 5, 6, 7};

    uVar4 = arg0 + ((scale[arg1 % 12] * arg0) >> 0x10);
    uVar3 = arg1 / 12;
    if (uVar3 > 5) {
        uVar4 <<= shift[uVar3];
    } else if (uVar3 < 5) {
        uVar4 >>= shift[uVar3];
    }

    return func_06018260(uVar4);
}

const double DAT_060181D8 = 0x100000000;
const double DAT_060181E0 = 88200;
const double DAT_060181E8 = 86.1328125;
const double DAT_060181F0 = 0.5;
const double DAT_060181F8 = 0x400;
const double DAT_06018200 = 44100;
const double DAT_06018208 = 43.06640625;
const double DAT_06018210 = 22050;
const double DAT_06018218 = 21.533203125;
const double DAT_06018220 = 11025;
const double DAT_06018228 = 10.7666015625;
const double DAT_06018230 = 5512;
const double DAT_06018238 = 5.3828125;
const double DAT_06018240 = 2756;
const double DAT_06018248 = 2.69140625;
const double DAT_06018250 = 1378;
const double DAT_06018258 = 1.345703125;

INCLUDE_ASM("asm/saturn/zero/f_nonmat", f6018260, func_06018260);

/*u16 func_06018260(u32 arg0) {
    double temp_ret;
    double temp_ret_4;

    if (arg0 >= 176400) {
        return 0x1000;
    }
    if (arg0 >= 88200) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_060181E0) / DAT_060181E8 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4 + 0x800;
        }
        return 0x1000;
    }
    if (arg0 >= 44100) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_06018200) / DAT_06018208 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4;
        }
        return 0x800;
    }
    if (arg0 >= 22050) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_06018210) / DAT_06018218 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4 + 0x7800;
        }
        return 0;
    }
    if (arg0 >= 11025) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_06018220) / DAT_06018228 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4 + 0x7000;
        }
        return 0x7800;
    }
    if (arg0 >= 5512) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_06018230) / DAT_06018238 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4 + 0x6800;
        }
        return 0x7000;
    }
    if (arg0 >= 2756) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_06018240) / DAT_06018248 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4 + 0x6000;
        }
        return 0x6800;
    }
    if (arg0 >= 1378) {
        temp_ret = arg0;
        if (arg0 < 0) {
            temp_ret += DAT_060181D8;
        }
        temp_ret_4 = (temp_ret - DAT_06018250) / DAT_06018258 + DAT_060181F0;
        if (temp_ret_4 < DAT_060181F8) {
            return (u16)temp_ret_4 + 0x5800;
        }
        return 0x6000;
    }
    return 0x5800;
}
*/
