/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms:      _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN1GC1EPKvz=0x086eb0e4 _ZN1GD1Ev=0x086eb108 */
struct G {
    char b[8];
    G(const void *, ...);
    ~G();
};
int find0865f4d8(char *, const int &) __asm__("FUN_0865f2b8");
int *at0865f4d8(char *, int) __asm__("FUN_0865c7c8");
int f0865f4d8(char *self, int key) __asm__("FUN_0865f4d8");
int f0865f4d8(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 1156;
    int i = find0865f4d8(s, key);
    if (i == -1)
        return 0;
    return *at0865f4d8(s, i);
}

int find0865fdf4(char *, const int &) __asm__("FUN_0865fdb0");
int *at0865fdf4(char *, int) __asm__("FUN_0865cfe8");
int f0865fdf4(char *self, int key) __asm__("FUN_0865fdf4");
int f0865fdf4(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 928;
    int i = find0865fdf4(s, key);
    if (i == -1)
        return 0;
    return *at0865fdf4(s, i);
}

int find0865fe60(char *, const int &) __asm__("FUN_0865fdb0");
int *at0865fe60(char *, int) __asm__("FUN_0865cfe8");
int f0865fe60(char *self, int key) __asm__("FUN_0865fe60");
int f0865fe60(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 900;
    int i = find0865fe60(s, key);
    if (i == -1)
        return 0;
    return *at0865fe60(s, i);
}

int find086601d0(char *, const int &) __asm__("FUN_0865ff88");
int *at086601d0(char *, int) __asm__("FUN_0865d038");
int f086601d0(char *self, int key) __asm__("FUN_086601d0");
int f086601d0(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 1368;
    int i = find086601d0(s, key);
    if (i == -1)
        return 0;
    return *at086601d0(s, i);
}

int find08660cb0(char *, const int &) __asm__("FUN_08660c6c");
int *at08660cb0(char *, int) __asm__("FUN_0865d414");
int f08660cb0(char *self, int key) __asm__("FUN_08660cb0");
int f08660cb0(char *self, int key)
{
    G g(*(const void **)(self + 1616));
    char *s = self + 808;
    int i = find08660cb0(s, key);
    if (i == -1)
        return 0;
    return *at08660cb0(s, i);
}
