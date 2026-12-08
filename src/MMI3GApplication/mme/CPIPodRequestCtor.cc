/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

extern char vtblRequest[] __asm__("d_095f50fc");

void requestCtorBase(void *p) __asm__("FUN_08454a38");

struct CPIPodRequestRaw {
    char *m_vptr;
    char m_pad4[12];
    int m_16;
    int m_20;
    long long m_24;
};

void ctorRequestRaw(CPIPodRequestRaw *self, int a, int b, long long id) __asm__("FUN_0878c5b8");

void ctorRequestRaw(CPIPodRequestRaw *self, int a, int b, long long id)
{
    requestCtorBase(self);
    self->m_vptr = vtblRequest;
    self->m_16 = a;
    self->m_20 = b;
    self->m_24 = id;
}
