#include "sys.h"
#include "machine.h"

const interrupt_t g_SysUintMacSaveStubs[32] = {
    (interrupt_t)0x06030CA4, (interrupt_t)0x06030CAA, (interrupt_t)0x06030CB0,
    (interrupt_t)0x06030CB6, (interrupt_t)0x06030CBC, (interrupt_t)0x06030CC2,
    (interrupt_t)0x06030CC8, (interrupt_t)0x06030CCE, (interrupt_t)0x06030CD4,
    (interrupt_t)0x06030CDA, (interrupt_t)0x06030CE0, (interrupt_t)0x06030CE6,
    (interrupt_t)0x06030CEC, (interrupt_t)0x06030CF2, (interrupt_t)0x00000000,
    (interrupt_t)0x00000000, (interrupt_t)0x06030CF8, (interrupt_t)0x06030CFE,
    (interrupt_t)0x06030D04, (interrupt_t)0x06030D0A, (interrupt_t)0x06030D10,
    (interrupt_t)0x06030D16, (interrupt_t)0x06030D1C, (interrupt_t)0x06030D22,
    (interrupt_t)0x06030D28, (interrupt_t)0x06030D2E, (interrupt_t)0x06030D34,
    (interrupt_t)0x06030D3A, (interrupt_t)0x06030D40, (interrupt_t)0x06030D46,
    (interrupt_t)0x06030D4C, (interrupt_t)0x06030D52,
};

const char* sys_version = "SYS Version 2.50 1997-06-10";
const Uint32 pad_06030af8 = 0x00000000;

extern interrupt_t DAT_0603095C[];
extern interrupt_t DAT_06065C60[];

void SYS_SetUintMacSave(Uint32 Num, interrupt_t Hdr) {
    interrupt_t sp8;
    Uint32 msk;

    msk = get_imask();
    set_imask(15);
    DAT_06065C60[Num] = Hdr;
    if (Hdr == 0) {
        sp8 = 0;
    } else {
        sp8 = DAT_0603095C[Num];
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
    sp8 = DAT_06065C60[Num];
    if (sp8 == 0) {
        sp8 = SYS_GETUINT_NO_MACSAVE(Num);
    }
    set_imask(msk);
    return sp8;
}
