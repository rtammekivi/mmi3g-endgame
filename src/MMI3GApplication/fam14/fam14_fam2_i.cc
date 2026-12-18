/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor080e05c0(char *) __asm__("FUN_0804d504");
void del080e05c0(char *) __asm__("FUN_0807e79c");
void f080e05c0(char *self) __asm__("FUN_080e05c0");
void f080e05c0(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 24 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 24;
            edtor080e05c0(e + 8);
        }
        del080e05c0(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor080e05c0(self + 20);
}

void edtor08111dd8(char *) __asm__("FUN_081b0388");
void del08111dd8(char *) __asm__("FUN_0807e79c");
void f08111dd8(char *self) __asm__("FUN_08111dd8");
void f08111dd8(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 40 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 40;
            edtor08111dd8(e + 8);
        }
        del08111dd8(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor08111dd8(self + 20);
}

void edtor083f08d4(char *) __asm__("FUN_083f0864");
void del083f08d4(char *) __asm__("FUN_0807e79c");
void f083f08d4(char *self) __asm__("FUN_083f08d4");
void f083f08d4(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 92 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 92;
            edtor083f08d4(e + 32);
        }
        del083f08d4(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor083f08d4(self + 44);
}
