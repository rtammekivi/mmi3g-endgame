/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char file08fb8114[] __asm__("s_09952550");
void g08fb8114(void *, void *) __asm__("FUN_0846f970");
void f08fb8114(char *self) __asm__("FUN_08fb8114");
void f08fb8114(char *self)
{
    void *m = *(void **)(self + 20);
    if (!m)
        hbAssertFailed(62, file08fb8114);
    else
        g08fb8114(m, self);
}

extern const char file08fe0e58[] __asm__("s_099706f4");
void g08fe0e58(void *, void *) __asm__("FUN_084d79c4");
void f08fe0e58(char *self) __asm__("FUN_08fe0e58");
void f08fe0e58(char *self)
{
    void *m = *(void **)(self + 20);
    if (!m)
        hbAssertFailed(62, file08fe0e58);
    else
        g08fe0e58(m, self);
}

extern const char file09032cd4[] __asm__("d_0997d538");
void g09032cd4(void *, void *) __asm__("FUN_0852bd58");
void f09032cd4(char *self) __asm__("FUN_09032cd4");
void f09032cd4(char *self)
{
    void *m = *(void **)(self + 20);
    if (!m)
        hbAssertFailed(62, file09032cd4);
    else
        g09032cd4(m, self);
}
