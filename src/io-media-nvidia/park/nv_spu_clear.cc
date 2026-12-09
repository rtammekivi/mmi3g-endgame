/* asmtree-cflags: -gcc=q3.3 -O2 -fomit-frame-pointer -frename-registers */
/* asmtree-syms: __gxx_personality_sj0=0x08045c24 _Unwind_SjLj_Register=0x08295200 _Unwind_SjLj_Unregister=0x082952a0 _Unwind_SjLj_Resume=0x082958a0 */
struct fpc_lock {
    int d[2];
    fpc_lock(void *m);
    ~fpc_lock();
};
__asm__(".set _ZN8fpc_lockC1EPv, FUN_08165640");
__asm__(".set _ZN8fpc_lockD1Ev, FUN_08165740");

struct FpcSpu {
    char pad[0x514];
    char mutex[8];
    int pad51c[2];
    int dirty;
    int valid;
    int pad52c[2];
    int x534;
    int x538;
    short x53c;
    short x53e;
    short x540;
    short x542;
    unsigned char c[8];
};

void fpc_spu_update(FpcSpu *s) __asm__("FUN_080e1b80");

int fpc_clear(FpcSpu *s) __asm__("FUN_08193d40");
int fpc_clear(FpcSpu *s)
{
    s->x53c = 0;
    s->x53e = 0;
    s->x540 = 0;
    s->x542 = 0;
    fpc_lock l(s->mutex);
    { __typeof__(s->c[0]) *pbv0_ = &(s->c[0]); *pbv0_ = 0; }
    s->c[1] = 0;
    s->c[6] = 0;
    s->c[2] = 0;
    s->c[3] = 0;
    s->c[4] = 0;
    s->c[5] = 0;
    s->c[7] = 0;
    s->dirty = 1;
    s->x534 = 0;
    s->x538 = 0;
    s->valid = 0;
    fpc_spu_update(s);
    return 0;
}
