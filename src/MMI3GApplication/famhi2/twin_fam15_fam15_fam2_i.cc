/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor0913d1b8(char *) __asm__("FUN_08077774");
void del0913d1b8(char *) __asm__("FUN_0807e79c");
void f0913d1b8(char *self) __asm__("FUN_0913d1b8");
void f0913d1b8(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 20 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 20;
            edtor0913d1b8(e + 8);
        }
        del0913d1b8(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor0913d1b8(self + 20);
}
