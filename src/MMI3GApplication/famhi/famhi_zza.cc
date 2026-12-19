/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

typedef int (*vf08e5a660)(void *);
bool f08e5a660(void *o) __asm__("FUN_08e5a660");
bool f08e5a660(void *o)
{
    return (*(vf08e5a660 *)(*(char **)o + 56))(o) != 0;
}

typedef int (*vf08f522a8)(void *);
bool f08f522a8(void *o) __asm__("FUN_08f522a8");
bool f08f522a8(void *o)
{
    return (*(vf08f522a8 *)(*(char **)o + 32))(o) != 0;
}
