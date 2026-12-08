/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor089a7b9c(char *) __asm__("FUN_089a759c");
void del089a7b9c(char *) __asm__("FUN_0807e79c");
void f089a7b9c(char *self) __asm__("FUN_089a7b9c");
void f089a7b9c(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 28 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 28;
            edtor089a7b9c(e);
        }
        del089a7b9c(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor089a7b9c(self + 12);
}

void edtor089d1e44(char *) __asm__("FUN_089cd504");
void del089d1e44(char *) __asm__("FUN_0807e79c");
void f089d1e44(char *self) __asm__("FUN_089d1e44");
void f089d1e44(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 28 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 28;
            edtor089d1e44(e);
        }
        del089d1e44(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor089d1e44(self + 12);
}
