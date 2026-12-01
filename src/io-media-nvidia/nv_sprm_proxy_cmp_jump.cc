/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 __cxa_call_unexpected=0x08045228 */
__asm__(".set _ZTIi, d_082a9f28");

struct pm_proxy {
    unsigned short gprm_op() throw(int) __asm__("FUN_08265ce0");
    unsigned short operand(int c) throw(int) __asm__("FUN_08265f60");
    int compare(unsigned op, unsigned short a, unsigned short b) throw() __asm__("FUN_08266100");
    int jump(int c) throw(int) __asm__("FUN_08262ee0");
    int cmp_jump(int a, unsigned op, int c) throw(int) __asm__("FUN_08263940");
};

int pm_proxy::cmp_jump(int a, unsigned op, int c) throw(int)
{
    unsigned short g = gprm_op();
    unsigned short y = operand(a);
    if (compare(op, g, y))
        return jump(c);
    return 0;
}
