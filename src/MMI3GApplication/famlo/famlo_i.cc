/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __movstrSI12_i4=0x0804d180 */
struct S12 {
    int a, b, c;
};
inline void put(short *d, const short &s)
{
    *d = s;
}
char *mk081d0924(void *a, int k) __asm__("FUN_081d08d4");
void send081d0924(void *a, char *m) __asm__("FUN_08093164");
void f081d0924(void *a, const S12 *b, short c) __asm__("FUN_081d0924");
void f081d0924(void *a, const S12 *b, short c)
{
    char *m = mk081d0924(a, 0);
    *(S12 *)(m + 56) = *b;
    put((short *)(m + 68), c);
    send081d0924(a, m);
}

char *mk081d0974(void *a, int k) __asm__("FUN_081d08d4");
void send081d0974(void *a, char *m) __asm__("FUN_08093164");
void f081d0974(void *a, const S12 *b, short c) __asm__("FUN_081d0974");
void f081d0974(void *a, const S12 *b, short c)
{
    char *m = mk081d0974(a, 1);
    *(S12 *)(m + 56) = *b;
    put((short *)(m + 68), c);
    send081d0974(a, m);
}

char *mk081d0a24(void *a, int k) __asm__("FUN_081d08d4");
void send081d0a24(void *a, char *m) __asm__("FUN_08093164");
void f081d0a24(void *a, const S12 *b, short c) __asm__("FUN_081d0a24");
void f081d0a24(void *a, const S12 *b, short c)
{
    char *m = mk081d0a24(a, 3);
    *(S12 *)(m + 56) = *b;
    put((short *)(m + 68), c);
    send081d0a24(a, m);
}

char *mk081d7efc(void *a, int k) __asm__("FUN_081d7ea8");
void send081d7efc(void *a, char *m) __asm__("FUN_08093164");
void f081d7efc(void *a, const S12 *b, short c) __asm__("FUN_081d7efc");
void f081d7efc(void *a, const S12 *b, short c)
{
    char *m = mk081d7efc(a, 0);
    *(S12 *)(m + 56) = *b;
    put((short *)(m + 68), c);
    send081d7efc(a, m);
}

char *mk081dbcac(void *a, int k) __asm__("FUN_081dbc5c");
void send081dbcac(void *a, char *m) __asm__("FUN_08093164");
void f081dbcac(void *a, const S12 *b, short c) __asm__("FUN_081dbcac");
void f081dbcac(void *a, const S12 *b, short c)
{
    char *m = mk081dbcac(a, 0);
    *(S12 *)(m + 56) = *b;
    put((short *)(m + 68), c);
    send081dbcac(a, m);
}
