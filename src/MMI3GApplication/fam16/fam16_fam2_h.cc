/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:    _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor087d7b94(char *) __asm__("FUN_087d7b84");
void del087d7b94(char *) __asm__("FUN_0807e79c");
void f087d7b94(char *self) __asm__("FUN_087d7b94");
void f087d7b94(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 20 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 20;
            edtor087d7b94(e);
        }
        del087d7b94(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor087d7b94(self + 12);
}

void edtor087d92bc(char *) __asm__("FUN_087d92ac");
void del087d92bc(char *) __asm__("FUN_0807e79c");
void f087d92bc(char *self) __asm__("FUN_087d92bc");
void f087d92bc(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 20 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 20;
            edtor087d92bc(e);
        }
        del087d92bc(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor087d92bc(self + 12);
}

void edtor08953948(char *) __asm__("FUN_08921974");
void del08953948(char *) __asm__("FUN_0807e79c");
void f08953948(char *self) __asm__("FUN_08953948");
void f08953948(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 20 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 20;
            edtor08953948(e);
        }
        del08953948(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor08953948(self + 12);
}
