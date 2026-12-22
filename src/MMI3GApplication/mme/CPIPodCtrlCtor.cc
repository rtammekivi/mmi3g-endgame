/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: */
#include "CHBString.h"

struct CPIPodCtrlState {
    int m_value;
    void init() { m_value = 1; }
};

struct CPIPodCtrlName {
    char *m_p;
    void init() { m_p = hbEmptyString; }
};

struct CPIPodCtrlRaw {
    char *m_vptr0;
    char *m_vptr4;
    char m_pad8[12];
    char *m_vptr20;
    char m_pad24[12];
    char *m_vptr36;
    int m_hub;
    void *m_devCtrl;
    void *m_zoneDevCtrl;
    char m_data[0xcc - 52];
    char m_autoplay[0x29c - 0xcc];
    char m_list[0x394 - 0x29c];
    char m_mapper[0x428 - 0x394];
    CPIPodCtrlState m_state;
    CPIPodCtrlName m_name;
};

extern char vtblCtrl[] __asm__("d_095f43e8");
extern char vtblCtrl36[] __asm__("d_095f446c");
extern const char s_MmeDevCtrl[] __asm__("s_095f4470");
extern const char s_MmeZoneDevCtrl[] __asm__("s_095f447c");

void ctorBase0(void *p) __asm__("FUN_0878a3f0");
void ctorBase4(void *p) __asm__("FUN_084666e0");
void ctorBase20(void *p) __asm__("FUN_08454a38");
void *findDevCtrl(const char *name) __asm__("FUN_08465ab4");
void *findZoneDevCtrl(const char *name) __asm__("FUN_08454168");
void ctorData(void *p, int hub) __asm__("FUN_0878f4dc");
void ctorAutoplay(void *p, void *data, void *zoneDevCtrl) __asm__("FUN_0878c764");
void ctorList(void *p, void *data, int hub, void *zoneDevCtrl, int owner) __asm__("FUN_08788258");
void ctorMapper(void *p, int hub) __asm__("FUN_08787640");

void ctorCtrl(CPIPodCtrlRaw *self, int hub, int owner) __asm__("FUN_0878a494");

void ctorCtrl(CPIPodCtrlRaw *self, int hub, int owner)
{
    ctorBase0(self);
    ctorBase4(&self->m_vptr4);
    ctorBase20(&self->m_vptr20);
    char *v = vtblCtrl;
    self->m_vptr0 = v;
    v += 92;
    self->m_vptr4 = v;
    v += 20;
    self->m_vptr20 = v;
    self->m_hub = hub;
    self->m_vptr36 = vtblCtrl36;
    self->m_devCtrl = findDevCtrl(s_MmeDevCtrl);
    self->m_zoneDevCtrl = findZoneDevCtrl(s_MmeZoneDevCtrl);
    ctorData(self->m_data, hub);
    ctorAutoplay(self->m_autoplay, self->m_data, self->m_zoneDevCtrl);
    ctorList(self->m_list, self->m_data, hub, self->m_zoneDevCtrl, owner);
    ctorMapper(self->m_mapper, hub);
    self->m_state.init();
    self->m_name.init();
}
