/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPIPodListRawCtor {
    char *m_vptr0;
    char m_pad4[12];
    char *m_vptr16;
    char m_pad20[12];
    int m_32;
    int m_36;
    int m_40;
    int m_44;
    int m_48;
    int m_52;
    char m_pad56[0xbc - 56];
    char m_bc[8];
    int m_c4;
    char m_pad_c8[0xf0 - 0xc8];
    int m_f0;
};

extern char vtblList[] __asm__("d_095f311c");

void listCtorBase0(void *p) __asm__("FUN_08454a38");
void listCtorBase16(void *p) __asm__("FUN_08463170");
void listCtorField56(void *p) __asm__("FUN_087880b0");
void listCtorField8c(void *p) __asm__("FUN_08788240");
void listCtorPlaylist(void *p) __asm__("FUN_08774414");

void ctorListRaw(CPIPodListRawCtor *self, int b, int c, int d, int e) __asm__("FUN_08788258");

struct CPIPodListSubBc {
    char m_pad0[8];
    int m_8;
    char m_pad12[40];
    int m_52;
};

void ctorListRaw(CPIPodListRawCtor *self, int b, int c, int d, int e)
{
    char *base = (char *)self;
    listCtorBase0(self);
    listCtorBase16(base + 16);
    char *v = vtblList;
    self->m_32 = c;
    self->m_vptr0 = v;
    v += 24;
    self->m_vptr16 = v;
    self->m_44 = d;
    self->m_36 = e;
    self->m_40 = b;
    self->m_48 = 0;
    self->m_52 = 0;
    listCtorField56(base + 56);
    listCtorField8c(base + 0x8c);
    CPIPodListSubBc *s = (CPIPodListSubBc *)(base + 0xbc);
    s->m_8 = 0;
    listCtorPlaylist(base + 0xc8);
    s->m_52 = 0;
}
