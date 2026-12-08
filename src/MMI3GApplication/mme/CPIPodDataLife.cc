/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

struct CPIPodDataRawLife {
    char *m_vptr0;
    char m_pad4[28];
    char *m_vptr32;
    char m_pad36[12];
    char *m_vptr48;
    char m_pad52[8];
    char *m_vptr60;
    char m_pad64[12];
    char *m_vptr76;
    char m_pad80[0x7b4 - 80];
};

extern char vtblData0[] __asm__("d_095f6b38");
extern char vtblData32[] __asm__("d_095f6bfc");
extern char vtblData48[] __asm__("d_095f6c9c");
extern char vtblData60[] __asm__("d_095f6cb4");
extern char vtblData76[] __asm__("d_095f6cc8");

void dataUnlisten(void *p, unsigned id, int flag) __asm__("FUN_08718b30");
void dataDtor7b0(void *p) __asm__("FUN_0878f5e4");
void dataDtor77c(void *p) __asm__("FUN_09182574");
void dataDtorString(void *p) __asm__("FUN_08077774");
void dataDtor92(void *p) __asm__("FUN_087c2f4c");
void dataDtor76(void *p) __asm__("FUN_08463194");
void dataDtor60(void *p) __asm__("FUN_08459994");
void dataDtor32(void *p) __asm__("FUN_087189b4");
void dataDtor0(void *p) __asm__("FUN_087ad590");
void dataDelete(void *p) __asm__("FUN_0807e414");

void dtorDataLifeDelete(CPIPodDataRawLife *self) __asm__("FUN_0878f954");

static inline void destroyData(CPIPodDataRawLife *self)
{
    char *base = (char *)self;
    void *p76 = base + 76;
    void *p32 = base + 32;
    void *p60 = base + 60;
    self->m_vptr0 = vtblData0;
    self->m_vptr32 = vtblData32;
    self->m_vptr48 = vtblData48;
    self->m_vptr60 = vtblData60;
    *(char **)p76 = vtblData76;
    dataUnlisten(p32, 0x80000003, 0);
    dataDtor7b0(base + 0x7b0);
    dataDtor77c(base + 0x77c);
    dataDtorString(base + 0x768);
    dataDtor92(base + 92);
    dataDtor76(p76);
    dataDtor60(p60);
    dataDtor32(p32);
    dataDtor0(self);
}

void dtorDataLifeDelete(CPIPodDataRawLife *self)
{
    destroyData(self);
    dataDelete(self);
}
