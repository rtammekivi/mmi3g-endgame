/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor088fbbe0(char *) __asm__("FUN_0835cd58");
void del088fbbe0(char *) __asm__("FUN_0807e79c");
void f088fbbe0(char *self) __asm__("FUN_088fbbe0");
void f088fbbe0(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 16 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 16;
            edtor088fbbe0(e);
        }
        del088fbbe0(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor088fbbe0(self + 12);
}

void edtor089d1e9c(char *) __asm__("FUN_089cd4b8");
void del089d1e9c(char *) __asm__("FUN_0807e79c");
void f089d1e9c(char *self) __asm__("FUN_089d1e9c");
void f089d1e9c(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 8 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 8;
            edtor089d1e9c(e);
        }
        del089d1e9c(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor089d1e9c(self + 12);
}
