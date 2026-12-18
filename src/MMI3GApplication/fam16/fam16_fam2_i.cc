/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms:   _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */

void edtor0845c8f8(char *) __asm__("FUN_083e0958");
void del0845c8f8(char *) __asm__("FUN_0807e79c");
void f0845c8f8(char *self) __asm__("FUN_0845c8f8");
void f0845c8f8(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 36 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 36;
            edtor0845c8f8(e + 8);
        }
        del0845c8f8(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor0845c8f8(self + 20);
}

void edtor08962d90(char *) __asm__("FUN_08962d38");
void del08962d90(char *) __asm__("FUN_0807e79c");
void f08962d90(char *self) __asm__("FUN_08962d90");
void f08962d90(char *self)
{
    char *p = *(char **)(self + 8);
    if (p) {
        char *e = p + 44 * ((int *)(p + -64))[15];
        for (;;) {
            if (*(char **)(self + 8) == e)
                break;
            e -= 44;
            edtor08962d90(e + 16);
        }
        del08962d90(*(char **)(self + 8) -4);
    }
    *(int *)(self + 8) = 0;
    edtor08962d90(self + 28);
}
