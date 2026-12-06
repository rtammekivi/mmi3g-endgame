/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPIPodListRawLife {
    char *m_vptr0;
    char m_pad4[12];
    char *m_vptr16;
    char m_pad20[0xcc];
};

extern char vtblList[] __asm__("d_095f311c");

void listDtorBase0(void *p) __asm__("FUN_08454a5c");
void listDtorBase16(void *p) __asm__("FUN_08463194");
void listDtorField56(void *p) __asm__("FUN_08788088");
void listDtorItems(void *p) __asm__("FUN_087880d8");
void listDtorPlaylist(void *p) __asm__("FUN_08776d68");
void listSetActive(CPIPodListRawLife *p, int active) __asm__("FUN_08787fa8");
void listDelete(void *p) __asm__("FUN_0807e414");

void dtorListLifeDelete(CPIPodListRawLife *self) __asm__("FUN_0878813c");

static inline void destroyList(CPIPodListRawLife *self)
{
    char *base = (char *)self;
    void *p16 = base + 16;
    char *v = vtblList;
    self->m_vptr0 = v;
    v += 24;
    self->m_vptr16 = v;
    listSetActive(self, 0);
    listDtorPlaylist(base + 0xc8);
    listDtorItems(base + 0x94);
    listDtorField56(base + 56);
    listDtorBase16(p16);
    listDtorBase0(self);
}

void dtorListLifeDelete(CPIPodListRawLife *self)
{
    destroyList(self);
    listDelete(self);
}
