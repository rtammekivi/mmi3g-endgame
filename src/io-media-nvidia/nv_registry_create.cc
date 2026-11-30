/* asmtree-cflags: -O0 -fomit-frame-pointer */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Resume=0x082958a0 _Unwind_SjLj_Unregister=0x082952a0 __cxa_call_unexpected=0x08045228 */
void atomic_add(volatile int *mem, int val) __asm__("FUN_08062a98");
void *nv_member12(char *x) __asm__("FUN_08063cf4");

void *nv_registry_create(char *r) throw() __asm__("FUN_0806395c");
void *nv_registry_create(char *r) throw()
{
    atomic_add((volatile int *)(r + 8), 1);
    return nv_member12(r);
}
