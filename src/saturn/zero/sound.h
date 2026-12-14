// SPDX-License-Identifier: AGPL-3.0-or-later
#ifndef SATURN_ZERO_SOUND_H
#define SATURN_ZERO_SOUND_H

#include "sattypes.h"

#include "lib/gfs/gfs.h"
#include "lib/snd.h"

#define SH2_REG_M_FRT_IC 0x21000000

typedef struct {
    s32 unk0;
    s32 unk4;
    u8* unk8;
    u16* unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s16 unk24;
    s16 unk26;
} SoundRequest;

#ifdef SATZ
void satz_idle(void);
#define UNCACHED_SOUND_REQUESTS DAT_06063C30
#define SOUND_REQUEST_WAIT() satz_idle()
#else
#define UNCACHED_SOUND_REQUESTS                                                \
    ((volatile SoundRequest*)((Uint32) & DAT_06063C30 + 0x20000000))
#define SOUND_REQUEST_WAIT()
#endif

GfsHn PcmOpen(s32 code, s32 arg1);
GfsHn func_06017F5C(char* fname);
void PcmClose(GfsHn gfs, s32 type);

typedef struct {
    char filename[16];
    u8 bank;
} SaturnSoundFile;

typedef struct {
    SndSeqBnkNum bankNum;
    u8 unk1;
    u8 unk2;
    SndSeqSongNum songNum;
    SndSeqPri priority;
} SaturnSoundConfig;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 command;
} SaturnSoundCommandConfig;

typedef struct {
    u32 unk0;
    u32 unk4;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} UNK_060644EC;

// DATA
extern u32 DAT_06039414[];
extern u32 DAT_0603A514[];
extern u32 DAT_0603A574[];
extern u8 DAT_0603A578;
extern u8 DAT_0603A580[];
extern u8 DAT_0603A5CC;
extern u8 DAT_0603A5D4[];
extern u8 DAT_0603A650;
extern u8 DAT_0603A658[];
extern u8 DAT_0603A6EC;
extern u8 DAT_0603A6F4[];
extern u8 DAT_0603A770;
extern u8 DAT_0603A778[];
extern u8 DAT_0603A7D0;
extern u8 DAT_0603A7D8[];
extern u8 DAT_0603A890;
extern u8 DAT_0603A898[];
extern u8 DAT_0603A8B4;
extern u8 DAT_0603A8BC[];
extern u8 DAT_0603A974;
extern u8 DAT_0603A97C[];
extern u8 DAT_0603A998;
extern u8 DAT_0603A9A0[];
extern u8 DAT_0603A9E0;
extern u8 DAT_0603A9E8[];
extern u8 DAT_0603AA1C;
extern u8 DAT_0603AA24[];
extern u16 DAT_0603AA40[];
extern u16 g_SoundDriver68k[]; // 0x0603AA7C
extern s32 DAT_06041278;
extern s32 DAT_06041280;
extern s32 DAT_06041284;
extern s32 DAT_06041288;
extern SaturnSoundFile g_SaturnSoundFiles[57]; // 0x0604128C
extern SaturnSoundConfig g_SaturnSoundConfigs[791];
extern u16 g_SaturnSoundValues64[];  // 0x06043C50
extern u16 g_SaturnSoundValues512[]; // 0x06043CD0
extern s32 DAT_060440D0;
extern s32 DAT_060440E0;
extern s32 DAT_060440E4;
extern s32 DAT_060440EC;
extern s32 DAT_060440D4;
extern u32 DAT_060440F8;
extern s32 DAT_060440FC;
extern s32 DAT_06044104;
extern u32 DAT_06044108;
extern s32 DAT_0604410C;
extern u32 DAT_06044110;
extern s32 DAT_06044114;
extern SaturnSoundCommandConfig g_SaturnSoundCommands[93];

// BSS
extern s32 DAT_06057C24;
extern s32 DAT_06057C28;
extern s32 DAT_06057C2C;
extern s32 DAT_06057C30;
extern s32 DAT_06057C38;
extern s32 DAT_06057C3C;
extern s32 DAT_06057C40;
extern s32 DAT_06057C44;
extern u32 DAT_06057C4C;
extern s32 DAT_06057C50;
extern s32 DAT_06057C5C;
extern s32 DAT_06057C60;
extern s32 DAT_06062230[2];
extern s32 DAT_06062238;
extern GfsHn DAT_0606223C;
extern u32 DAT_06062240;
extern u8* DAT_06062244;
extern s32 DAT_06062248;
extern s32 DAT_0606224C;
extern s32 DAT_06062250;
extern s32 DAT_06062254;
extern u32 DAT_06062258;
extern u8 DAT_0606225C;
extern s16 DAT_06062264;
extern s32 DAT_06062268;
extern u8* DAT_06062270[2];
extern s8 DAT_0606227C;
extern GfsHn DAT_06062280;
extern GfsHn DAT_06062290[];
extern u32 DAT_06062368;
extern u32 DAT_06062370;
extern s8 DAT_06062374;
extern u8* DAT_06062378;
extern s32 DAT_06062380[2];
extern u32 DAT_06062388;
extern s32 DAT_0606238C;
extern s32 DAT_06062390[4];
extern s32 DAT_060623A0;
extern s32 DAT_060623B0[3];
extern s32 DAT_060623BC;
extern s32 DAT_060623C0;
extern GfsDirName DAT_060623D0;
extern s32 DAT_06063BD0;
extern s32 DAT_06063BD4;
extern s32 DAT_06063BD8;
extern s32 DAT_06063BDC;
extern u32 DAT_06063BE0;
extern s32 DAT_06063BE4;
extern s32 DAT_06063BEC;
extern s32 DAT_06063BF4;
extern s32 DAT_06063BF8;
extern s32 DAT_06063BFC;
extern s32 DAT_06063C00;
extern u32 DAT_06063C04;
extern u32 DAT_06063C08;
extern s32 DAT_06063C0C;
extern s32 DAT_06063C10;
extern s32 DAT_06063C18;
extern s32 DAT_06063C1C;
extern s32 DAT_06063C20;
extern s32 DAT_06063C24;
extern volatile SoundRequest DAT_06063C30[];
extern u32 DAT_06063E60;
extern s32 DAT_06063E64;
extern s32 DAT_06063E68;
extern s32 DAT_06063E6C;
extern s32 DAT_06063E70;
extern s32 DAT_06063E74;
extern s32 DAT_06063E78;
extern s32 DAT_06063E7C;
extern s32 DAT_06063E80;
extern GfsDirTbl DAT_06063E90;
extern s32 DAT_06063EA0;
extern s32 DAT_06063EA4;
extern u32 DAT_06063EA8;
extern u32 DAT_06063EAC;
extern u32 DAT_06063EB0;
extern s32 DAT_06063EB4;
extern u32 DAT_06063EB8;
extern u16* DAT_06063EBC;
extern s32 DAT_06063EC0;
extern s8 DAT_06063ED0[0x80][6];
extern s32 DAT_060641D0;
extern s32 DAT_060641D4;
extern s32 DAT_060641D8;
extern s32 DAT_060641DC;
extern s32 DAT_060641E0;
extern s32 DAT_060641E4;
extern s32 DAT_060641E8;
extern u32 DAT_060641EC;
extern u32 DAT_060641F0;
extern s32 DAT_060641F4;
extern u32 DAT_060641F8;
extern s32 DAT_060641FC;
extern s32 DAT_06064200;
extern s32 DAT_06064204;
extern s32 DAT_06064208;
extern u32 DAT_0606420C;
extern s32 DAT_06064210;
extern u32 DAT_06064214;
extern s32 DAT_06064218;
extern u32 DAT_06064224;
extern s16 DAT_06064228;
extern s32 DAT_0606422C;
extern s32 DAT_06064230;
extern s32 DAT_06064234;
extern s16 DAT_06064238;
extern u8 DAT_0606423A;
extern u32 DAT_0606423C;
extern s32 DAT_06064250[0x20];
extern s32 DAT_060642D0;
extern s32 DAT_060642D8;
extern s32 DAT_060642DC;
extern s32 DAT_060642E0;
extern s32 DAT_060642E4;
extern s8 DAT_060642E8;
extern s32 DAT_060642EC;
extern s32 DAT_060642F0;
extern s32 DAT_060642F4;
extern u32 DAT_06064300;
extern s16 DAT_06064310[8];
extern s32 DAT_06064320;
extern s32 DAT_06064324;
extern s32 DAT_06064328;
extern s32 DAT_0606432C;
extern s8 DAT_06064330;
extern s32 DAT_06064334;
extern GfsHn DAT_06064338;
extern s32 DAT_0606433C;
extern s32 DAT_06064340;
extern s32 DAT_06064344;
extern void* DAT_06064348;
extern u32 DAT_0606434C;
extern u32 DAT_06064350;
extern s32 DAT_06064354;
extern s32 DAT_06064358;
extern s32 DAT_0606435C;
extern u32 DAT_06064360;
extern SndPcmStartPrm DAT_06064368;
extern s16 DAT_0606436E;
extern s8 DAT_06064378;
extern s8 DAT_06064379;
extern s32 DAT_0606437C;
extern s8 DAT_06064380;
extern u32 DAT_06064384;
extern s8 DAT_06064388;
extern s32 DAT_0606438C;
extern GfsHn DAT_06064390;
extern s32 DAT_06064394;
extern s8 DAT_06064398;
extern SndFade DAT_060643A0;
extern s32 DAT_060643C0;
extern s16 DAT_060643C4;
extern s8 DAT_060643C6;
extern s8 DAT_060643C7;
extern s8 DAT_060643C8;
extern s32 DAT_060643CC;
extern GfsHn DAT_060643D0;
extern s32 DAT_060643E0[8];
extern s8 DAT_06064400;
extern s8 DAT_06064401;
extern s8 DAT_06064404[];
extern u32 DAT_06064408;
extern s8 DAT_0606440C;
extern u8 DAT_0606440D;
extern s8 DAT_0606440E;
extern u8 DAT_06064414;
extern s32 DAT_06064418;
extern s32 DAT_0606441C;
extern s32 DAT_06064420;
extern s32 DAT_06064428;
extern s8 DAT_0606442C;
extern s32 DAT_06064430;
extern SndPcmChgPrm DAT_06064440;
extern SndPcmChgPrm DAT_06064460;
extern s8 DAT_0606446C;
extern s32 DAT_06064470;
extern s8 DAT_06064474;
extern s16 DAT_0606447C;
extern u8* DAT_06064480;
extern u32 DAT_06064484;
extern s8 DAT_06064488;
extern u32 DAT_0606448C;
extern s32 DAT_06064490[2];
extern u32 DAT_06064498;
extern s32 DAT_0606449C;
extern u8 DAT_060644A0;
extern s32 DAT_060644A4;
extern s8 DAT_060644A8;
extern s32 DAT_060644AC;
extern s32 DAT_060644B0;
extern s8 DAT_060644B8[8];
extern s8 DAT_060644C0;
extern u8 DAT_060644C1;
extern s8 DAT_060644C2;
extern s8 DAT_060644C3;
extern u8 DAT_060644C4;
extern u8 DAT_060644C5;
extern s32 DAT_060644C8;
extern s32 DAT_060644CC;
extern CdcStat DAT_060644D0;
extern u8 DAT_060644DC;
extern s32 DAT_060644E0;
extern s8 DAT_060644E4;
extern s16 DAT_060644E6;
extern u8* DAT_060644E8;
extern UNK_060644EC* DAT_060644EC;

void PlaySfx(s32 sfxId);
void code2name(u32 code, u8* name);
void func_06010400(void);
void func_060110C0(s32 arg0);
void func_06012358(u32 fadeDuration);
void func_06012428(s32 arg0);
void func_06012554(void);
void func_060125EC(void);
void func_0601269C(void);
void func_060126B8(void);
void func_06014424(void);
void func_06016C08(void);
void func_06017508(void);
void func_06017988(void);
u16 func_060180E0(u32 arg0, s32 arg1);
#endif
