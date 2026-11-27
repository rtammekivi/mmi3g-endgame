/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fpm_lock {
    int d[2];
    fpm_lock(void *m);
    ~fpm_lock();
};
__asm__(".set _ZN8fpm_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpm_lockD1Ev, FUN_08165740");

struct FpmSpu {
    char pad[0x514];
    char mutex[8];
    int set;
    int mode;
};

void fpm_spu_update(FpmSpu *s) __asm__("FUN_080e1b80");

int fpm_set_mode(FpmSpu *s, int mode) __asm__("FUN_081939a0");
int fpm_set_mode(FpmSpu *s, int mode)
{
    fpm_lock l(s->mutex);
    s->mode = mode;
    s->set = 1;
    fpm_spu_update(s);
    return 0;
}
