/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void log08106704(char *p, int code, int seq, int a) __asm__("FUN_08094130");
char *mk08106704(char *p, int k) __asm__("FUN_08105c90");
int asg08106704(char *d, const void *s) __asm__("FUN_0833f170");
void send08106704(char *p, char *m) __asm__("FUN_08093164");
int f08106704(char *p, int a, const void *b, int c) __asm__("FUN_08106704");
int f08106704(char *p, int a, const void *b, int c)
{
    log08106704(p, (int)0x80000013, ++*(int *)(p + 16), a);
    char *m = mk08106704(p, 31);
    char *d = m + 56;
    asg08106704(d + 208, b);
    *(int *)(d + 1152) = c;
    *(int *)(m + 52) = *(int *)(p + 16);
    send08106704(p, m);
    return *(int *)(p + 16);
}

void log081760b0(char *p, int code, int seq, int a) __asm__("FUN_08094130");
char *mk081760b0(char *p, int k) __asm__("FUN_081755c0");
int asg081760b0(char *d, const void *s) __asm__("FUN_080641d0");
void send081760b0(char *p, char *m) __asm__("FUN_08093164");
int f081760b0(char *p, int a, const void *b, int c) __asm__("FUN_081760b0");
int f081760b0(char *p, int a, const void *b, int c)
{
    log081760b0(p, (int)0x80000001, ++*(int *)(p + 16), a);
    char *m = mk081760b0(p, 14);
    char *d = m + 56;
    asg081760b0(d + 704, b);
    *(int *)(d + 708) = c;
    *(int *)(m + 52) = *(int *)(p + 16);
    send081760b0(p, m);
    return *(int *)(p + 16);
}

void log08176e28(char *p, int code, int seq, int a) __asm__("FUN_08094130");
char *mk08176e28(char *p, int k) __asm__("FUN_081755c0");
int asg08176e28(char *d, const void *s) __asm__("FUN_08344ee0");
void send08176e28(char *p, char *m) __asm__("FUN_08093164");
int f08176e28(char *p, int a, const void *b, int c) __asm__("FUN_08176e28");
int f08176e28(char *p, int a, const void *b, int c)
{
    log08176e28(p, (int)0x80000009, ++*(int *)(p + 16), a);
    char *m = mk08176e28(p, 52);
    char *d = m + 56;
    asg08176e28(d + 888, b);
    *(int *)(d + 988) = c;
    *(int *)(m + 52) = *(int *)(p + 16);
    send08176e28(p, m);
    return *(int *)(p + 16);
}
