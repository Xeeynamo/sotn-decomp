#include "sys.h"
#include "machine.h"

extern interrupt_t func_06030CA4;
extern interrupt_t func_06030CAA;
extern interrupt_t func_06030CB0;
extern interrupt_t func_06030CB6;
extern interrupt_t func_06030CBC;
extern interrupt_t func_06030CC2;
extern interrupt_t func_06030CC8;
extern interrupt_t func_06030CCE;
extern interrupt_t func_06030CD4;
extern interrupt_t func_06030CDA;
extern interrupt_t func_06030CE0;
extern interrupt_t func_06030CE6;
extern interrupt_t func_06030CEC;
extern interrupt_t func_06030CF2;
extern interrupt_t func_06030CF8;
extern interrupt_t func_06030CFE;
extern interrupt_t func_06030D04;
extern interrupt_t func_06030D0A;
extern interrupt_t func_06030D10;
extern interrupt_t func_06030D16;
extern interrupt_t func_06030D1C;
extern interrupt_t func_06030D22;
extern interrupt_t func_06030D28;
extern interrupt_t func_06030D2E;
extern interrupt_t func_06030D34;
extern interrupt_t func_06030D3A;
extern interrupt_t func_06030D40;
extern interrupt_t func_06030D46;
extern interrupt_t func_06030D4C;
extern interrupt_t func_06030D52;

const interrupt_t g_SysUintMacSaveStubs[0x20] = {
    &func_06030CA4,
    &func_06030CAA,
    &func_06030CB0,
    &func_06030CB6,
    &func_06030CBC,
    &func_06030CC2,
    &func_06030CC8,
    &func_06030CCE,
    &func_06030CD4,
    &func_06030CDA,
    &func_06030CE0,
    &func_06030CE6,
    &func_06030CEC,
    &func_06030CF2,
    0,
    0,
    &func_06030CF8,
    &func_06030CFE,
    &func_06030D04,
    &func_06030D0A,
    &func_06030D10,
    &func_06030D16,
    &func_06030D1C,
    &func_06030D22,
    &func_06030D28,
    &func_06030D2E,
    &func_06030D34,
    &func_06030D3A,
    &func_06030D40,
    &func_06030D46,
    &func_06030D4C,
    &func_06030D52,
};

const char* sys_version = "SYS Version 2.50 1997-06-10";
const Uint32 DAT_06030AF8 = 0x00000000;

extern interrupt_t DAT_06065D60[];

void SYS_SetUintMacSave(Uint32 Num, interrupt_t Hdr) {
    interrupt_t sp8;
    Uint32 msk;

    msk = get_imask();
    set_imask(15);
    DAT_06065D60[Num - 0x40] = Hdr;
    if (Hdr == 0) {
        sp8 = 0;
    } else {
        sp8 = g_SysUintMacSaveStubs[Num - 0x40];
    }
    SYS_SETUINT_NO_MACSAVE(Num, sp8);
    set_imask(msk);
    return;
}

interrupt_t SYS_GetUintMacSave(Uint32 Num) {
    Uint32 msk;
    interrupt_t sp8;

    msk = get_imask();
    set_imask(15);
    sp8 = DAT_06065D60[Num - 0x40];
    if (sp8 == 0) {
        sp8 = SYS_GETUINT_NO_MACSAVE(Num);
    }
    set_imask(msk);
    return sp8;
}
