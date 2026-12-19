/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern int fl082cf95c __asm__("d_09a32f48");
extern long long tab082cf95c[] __asm__("d_09cd0988");
void init082cf95c(long long *t) __asm__("FUN_082cf818");
long long f082cf95c(int i) __asm__("FUN_082cf95c");
long long f082cf95c(int i)
{
    if (fl082cf95c) {
        fl082cf95c = 0;
        init082cf95c(tab082cf95c);
    }
    return tab082cf95c[i];
}

extern int fl082d13d0 __asm__("d_09a32f4c");
extern long long tab082d13d0[] __asm__("d_09cd0be0");
void init082d13d0(long long *t) __asm__("FUN_082d1100");
long long f082d13d0(int i) __asm__("FUN_082d13d0");
long long f082d13d0(int i)
{
    if (fl082d13d0) {
        fl082d13d0 = 0;
        init082d13d0(tab082d13d0);
    }
    return tab082d13d0[i];
}
