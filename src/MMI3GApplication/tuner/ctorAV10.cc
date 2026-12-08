/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

void base0835e1f4(char *self) __asm__("FUN_08365250");
extern char vt0835e1f4[] __asm__("d_094935dc");
extern const char file0835e1f4[] __asm__("s_09493618");
void ctor0835e1f4(char *self, int a, int b, int c, const int d) __asm__("FUN_0835e1f4");
void ctor0835e1f4(char *self, int a, int b, int c, const int d)
{
    base0835e1f4(self);
    *(int *)self = (int)vt0835e1f4;
    *(int *)(self + 4) = a;
    *(int *)(self + 8) = b;
    *(int *)(self + 12) = c;
    *(int *)(self + 16) = d;
    if (d == 0)
        hbAssertFailed(52, file0835e1f4);
}

void base08360160(char *self) __asm__("FUN_08365318");
extern char vt08360160[] __asm__("d_094938d0");
extern const char file08360160[] __asm__("s_094938f8");
void ctor08360160(char *self, int a, int b, int c, const int d) __asm__("FUN_08360160");
void ctor08360160(char *self, int a, int b, int c, const int d)
{
    base08360160(self);
    *(int *)self = (int)vt08360160;
    *(int *)(self + 4) = a;
    *(int *)(self + 8) = b;
    *(int *)(self + 12) = c;
    *(int *)(self + 16) = d;
    if (d == 0)
        hbAssertFailed(64, file08360160);
}

void base0835a9e0(char *self) __asm__("FUN_08365168");
extern char vt0835a9e0[] __asm__("d_09492b5c");
extern const char file0835a9e0[] __asm__("s_09492bf4");
void ctor0835a9e0(char *self, int a, int b, int c, const int d) __asm__("FUN_0835a9e0");
void ctor0835a9e0(char *self, int a, int b, int c, const int d)
{
    base0835a9e0(self);
    *(int *)self = (int)vt0835a9e0;
    *(int *)(self + 8) = a;
    *(int *)(self + 12) = b;
    *(int *)(self + 16) = c;
    *(int *)(self + 20) = d;
    *(int *)(self + 24) = 0;
    *(char *)(self + 28) = 0;
    if (d == 0)
        hbAssertFailed(79, file0835a9e0);
}
