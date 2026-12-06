/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vtblZero[] __asm__("d_0961398c");

struct CPIPodZeroRaw {
    char *m_vptr;
    int m_4;
    long long m_8;
    int m_16;
};

void ctorZeroRaw(CPIPodZeroRaw *self) __asm__("FUN_087b77e8");

void ctorZeroRaw(CPIPodZeroRaw *self)
{
    self->m_vptr = vtblZero;
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_16 = 0;
}

struct CPIPodZeroRaw2 {
    int m_0;
    int m_4;
    int m_8;
    long long m_12;
};

void ctorZeroRaw2(CPIPodZeroRaw2 *self) __asm__("FUN_08787ffc");

void ctorZeroRaw2(CPIPodZeroRaw2 *self)
{
    self->m_0 = 0;
    self->m_4 = 0;
    self->m_8 = 0;
    self->m_12 = 0;
}
