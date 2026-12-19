/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

extern const char s0083b373c[] __asm__("s_094eeb8c");
extern const char s1083b373c[] __asm__("s_094eeba0");
extern const char s2083b373c[] __asm__("s_094eebb4");
extern const char s3083b373c[] __asm__("s_094eebc8");
const char *f083b373c(void *self, int v) __asm__("FUN_083b373c");
const char *f083b373c(void *self, int v)
{
    const char *r;
    if (v == 0)
        r = s0083b373c;
    else if (v == 1)
        r = s1083b373c;
    else if (v == 2)
        r = s2083b373c;
    else
        r = s3083b373c;
    return r;
}

extern const char s0083b3774[] __asm__("s_094eebdc");
extern const char s1083b3774[] __asm__("s_094eebf0");
extern const char s2083b3774[] __asm__("s_094eec04");
extern const char s3083b3774[] __asm__("s_094eec18");
const char *f083b3774(void *self, int v) __asm__("FUN_083b3774");
const char *f083b3774(void *self, int v)
{
    const char *r;
    if (v == 0)
        r = s0083b3774;
    else if (v == 1)
        r = s1083b3774;
    else if (v == 2)
        r = s2083b3774;
    else
        r = s3083b3774;
    return r;
}
