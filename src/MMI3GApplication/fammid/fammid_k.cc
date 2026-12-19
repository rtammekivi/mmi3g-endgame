/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int chk082981b0(void *a, int b) __asm__("FUN_08298124");
unsigned *get082981b0(void *a, int b) __asm__("FUN_082972f0");
int f082981b0(void *a, int b) __asm__("FUN_082981b0");
int f082981b0(void *a, int b)
{
    if (chk082981b0(a, b) < 0)
        return 0;
    return (get082981b0(a, b)[4] >> 5) & 1;
}

int chk08298750(void *a, int b) __asm__("FUN_08298124");
unsigned *get08298750(void *a, int b) __asm__("FUN_082972f0");
int f08298750(void *a, int b) __asm__("FUN_08298750");
int f08298750(void *a, int b)
{
    if (chk08298750(a, b) < 0)
        return 7;
    return (get08298750(a, b)[2] >> 5) & 7;
}

int chk0829878c(void *a, int b) __asm__("FUN_08298124");
unsigned *get0829878c(void *a, int b) __asm__("FUN_082972f0");
int f0829878c(void *a, int b) __asm__("FUN_0829878c");
int f0829878c(void *a, int b)
{
    if (chk0829878c(a, b) < 0)
        return 1;
    return (get0829878c(a, b)[2] >> 14) & 1;
}
