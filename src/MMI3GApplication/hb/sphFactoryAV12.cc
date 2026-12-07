/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9T09068d90C1EPKiii=0x09069cb0 _ZN9T09068d90nwEj=0x0807e738 _ZN9T0906d1c4C1EPKiii=0x0906df64 _ZN9T0906d1c4nwEj=0x0807e738 */

struct T09068d90 {
    T09068d90(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[84];
};

T09068d90 *create09068d90(void *x, const int *p) __asm__("FUN_09068d90");

T09068d90 *create09068d90(void *x, const int *p)
{
    return new T09068d90(p + 2, 514, *p);
}

struct T0906d1c4 {
    T0906d1c4(const int *p, int c, int v);
    void *operator new(unsigned size) throw();
    char m_[64];
};

T0906d1c4 *create0906d1c4(void *x, const int *p) __asm__("FUN_0906d1c4");

T0906d1c4 *create0906d1c4(void *x, const int *p)
{
    return new T0906d1c4(p + 2, 514, *p);
}

