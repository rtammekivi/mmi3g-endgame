/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN10CAmpTargetC1EP11CAmpTrigger=0x0836a460 _ZN10CAmpTargetnwEj=0x0807e738 */

struct CAmpTrigger;

struct CAmpTarget {
    CAmpTarget(CAmpTrigger *t);
    void *operator new(unsigned size) throw();
    char m_0[32];
};

CAmpTarget *ampTarget(CAmpTrigger *t) __asm__("FUN_0836a484");

CAmpTarget *ampTarget(CAmpTrigger *t)
{
    return new CAmpTarget(t);
}
