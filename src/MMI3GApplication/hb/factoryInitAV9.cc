/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9T084231c8C1Ev=0x084235d8 _ZN9T084231c8nwEj=0x0807e738 */

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char sourceFile[] __asm__("s_0950e948");

struct T084231c8 {
    T084231c8();
    void *operator new(unsigned size) throw();
    char m_[24];
};

struct Holder {
    char m_0[4];
    T084231c8 *m_4;
};

int init084231c8(Holder *self) __asm__("FUN_084231c8");

int init084231c8(Holder *self)
{
    self->m_4 = new T084231c8;
    if (self->m_4 == 0) {
        hbAssertFailed(54, sourceFile);
        return 0;
    }
    return 1;
}
