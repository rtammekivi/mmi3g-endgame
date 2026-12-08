/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor08642e50(char *) __asm__("FUN_0858ad58");
void del08642e50(char *) __asm__("FUN_0807e79c");
void f08642e50(char *self) __asm__("FUN_08642e50");
void f08642e50(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 16 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 16;
            edtor08642e50(e);
        }
        del08642e50(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor08642e50(self + 12);
}
