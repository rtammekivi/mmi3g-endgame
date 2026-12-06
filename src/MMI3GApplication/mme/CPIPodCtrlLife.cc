/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 */
#include "CHBString.h"

struct CPIPodCtrlRaw {
    char *m_vptr0;
    char *m_vptr4;
    char m_pad8[12];
    char *m_vptr20;
    char m_pad24[12];
    char *m_vptr36;
    int m_hub;
    void *m_44;
    void *m_48;
    char m_data[0x428 - 52];
    char m_428[4];
    char m_42c[4];
};

extern char vtblCtrl[] __asm__("d_095f43e8");
extern char vtblCtrl36[] __asm__("d_095f446c");

void dtorBase0(void *p) __asm__("FUN_0878a408");
void dtorBase4(void *p) __asm__("FUN_08466704");
void dtorBase20(void *p) __asm__("FUN_08454a5c");
void dtorObj44(void *p) __asm__("FUN_08465af8");
void dtorObj48(void *p) __asm__("FUN_08454194");
void dtorMapper(void *p) __asm__("FUN_087876b4");
void dtorList(void *p) __asm__("FUN_087881c8");
void dtorAutoplay(void *p) __asm__("FUN_0878d3ec");
void dtorData(void *p) __asm__("FUN_0878f48c");
void deleteObj(void *p) __asm__("FUN_0807e414");
void ctrlSetActive(CPIPodCtrlRaw *p, int *active) __asm__("FUN_0878aa1c");
void ctrlUnlisten(CPIPodCtrlRaw *p) __asm__("FUN_0878aad4");

void dtorCtrl(CPIPodCtrlRaw *self) __asm__("FUN_0878ac0c");
void dtorCtrlDelete(CPIPodCtrlRaw *self) __asm__("FUN_0878ab0c");

static inline void destroyCtrl(CPIPodCtrlRaw *self)
{
    char *base = (char *)self;
    void *p20 = base + 20;
    void *p4 = base + 4;
    char *v = vtblCtrl;
    self->m_vptr0 = v;
    v += 92;
    self->m_vptr4 = v;
    v += 20;
    self->m_vptr20 = v;
    self->m_vptr36 = vtblCtrl36;
    int zero = 0;
    ctrlSetActive(self, &zero);
    ctrlUnlisten(self);
    dtorObj44(self->m_44);
    dtorObj48(self->m_48);
    ((CHBString *)self->m_42c)->~CHBString();
    dtorMapper(base + 0x394);
    dtorList(base + 0x29c);
    dtorAutoplay(base + 0xcc);
    dtorData(self->m_data);
    dtorBase20(p20);
    dtorBase4(p4);
    dtorBase0(self);
}

void dtorCtrl(CPIPodCtrlRaw *self)
{
    destroyCtrl(self);
}

void dtorCtrlDelete(CPIPodCtrlRaw *self)
{
    destroyCtrl(self);
    deleteObj(self);
}
