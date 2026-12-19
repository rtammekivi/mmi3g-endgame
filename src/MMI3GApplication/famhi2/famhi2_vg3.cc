/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:     _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

int g08b930a8(char *, int, int *) __asm__("FUN_08b91f04");
int f08b930a8(char *self) __asm__("FUN_08b930a8");
int f08b930a8(char *self)
{
    int v;
    if (!g08b930a8(self, 21, &v))
        v = *(int *)(*(char **)(*(char **)self + 160) + 64 + 0);
    return v;
}

int g08b930e0(char *, int, int *) __asm__("FUN_08b91f04");
int f08b930e0(char *self) __asm__("FUN_08b930e0");
int f08b930e0(char *self)
{
    int v;
    if (!g08b930e0(self, 72, &v))
        v = *(int *)(*(char **)(*(char **)self + 160) + 64 + 4);
    return v;
}

int g08b93118(char *, int, int *) __asm__("FUN_08b91f04");
int f08b93118(char *self) __asm__("FUN_08b93118");
int f08b93118(char *self)
{
    int v;
    if (!g08b93118(self, 47, &v))
        v = *(int *)(*(char **)(*(char **)self + 160) + 64 + 8);
    return v;
}

int g08b93558(char *, int, int *) __asm__("FUN_08b91f04");
int f08b93558(char *self) __asm__("FUN_08b93558");
int f08b93558(char *self)
{
    int v;
    if (!g08b93558(self, 29, &v))
        v = *(int *)(*(char **)(*(char **)self + 160) + 64 + 28);
    return v;
}
