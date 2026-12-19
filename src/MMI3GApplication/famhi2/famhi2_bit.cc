/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-delayed-branch */
/* asmtree-syms:        _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

char *g08a208b4(void *) __asm__("FUN_08a36d3c");
void h08a208b4(void *) __asm__("FUN_08a36d54");
void f08a208b4(void *self, int on) __asm__("FUN_08a208b4");
void f08a208b4(void *self, int on)
{
    char *o = g08a208b4(self);
    if (on)
        *(int *)(o + 12) |= 1;
    else {
        int m = -2;
        m &= *(int *)(o + 12);
        *(int *)(o + 12) = m;
    }
    h08a208b4(self);
}

char *g08a21b88(void *) __asm__("FUN_08a36d3c");
void h08a21b88(void *) __asm__("FUN_08a36d54");
void f08a21b88(void *self, int on) __asm__("FUN_08a21b88");
void f08a21b88(void *self, int on)
{
    char *o = g08a21b88(self);
    if (on)
        *(int *)(o + 4) |= 2;
    else {
        int m = -3;
        m &= *(int *)(o + 4);
        *(int *)(o + 4) = m;
    }
    h08a21b88(self);
}

char *g08a27a9c(void *) __asm__("FUN_08a36d3c");
void h08a27a9c(void *) __asm__("FUN_08a36d54");
void f08a27a9c(void *self, int on) __asm__("FUN_08a27a9c");
void f08a27a9c(void *self, int on)
{
    char *o = g08a27a9c(self);
    if (on)
        *(int *)(o + 24) |= 8;
    else {
        int m = -9;
        m &= *(int *)(o + 24);
        *(int *)(o + 24) = m;
    }
    h08a27a9c(self);
}

char *g08a2c1e8(void *) __asm__("FUN_08a36d3c");
void h08a2c1e8(void *) __asm__("FUN_08a36d54");
void f08a2c1e8(void *self, int on) __asm__("FUN_08a2c1e8");
void f08a2c1e8(void *self, int on)
{
    char *o = g08a2c1e8(self);
    if (on)
        *(int *)(o + 24) |= 8;
    else {
        int m = -9;
        m &= *(int *)(o + 24);
        *(int *)(o + 24) = m;
    }
    h08a2c1e8(self);
}

char *g08a2c2dc(void *) __asm__("FUN_08a36d3c");
void h08a2c2dc(void *) __asm__("FUN_08a36d54");
void f08a2c2dc(void *self, int on) __asm__("FUN_08a2c2dc");
void f08a2c2dc(void *self, int on)
{
    char *o = g08a2c2dc(self);
    if (on)
        *(int *)(o + 24) |= 2;
    else {
        int m = -3;
        m &= *(int *)(o + 24);
        *(int *)(o + 24) = m;
    }
    h08a2c2dc(self);
}

char *g08a2e59c(void *) __asm__("FUN_08a36d3c");
void h08a2e59c(void *) __asm__("FUN_08a36d54");
void f08a2e59c(void *self, int on) __asm__("FUN_08a2e59c");
void f08a2e59c(void *self, int on)
{
    char *o = g08a2e59c(self);
    if (on)
        *(int *)(o + 0) |= 32;
    else {
        int m = -33;
        m &= *(int *)(o + 0);
        *(int *)(o + 0) = m;
    }
    h08a2e59c(self);
}

char *g08a2ee28(void *) __asm__("FUN_08a36d3c");
void h08a2ee28(void *) __asm__("FUN_08a36d54");
void f08a2ee28(void *self, int on) __asm__("FUN_08a2ee28");
void f08a2ee28(void *self, int on)
{
    char *o = g08a2ee28(self);
    if (on)
        *(int *)(o + 0) |= 2;
    else {
        int m = -3;
        m &= *(int *)(o + 0);
        *(int *)(o + 0) = m;
    }
    h08a2ee28(self);
}
