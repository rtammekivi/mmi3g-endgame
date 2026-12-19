/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
/* asmtree-syms:  _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
struct L19t { int count; int cap; int *data; };
int chk080772e0(void *, int, int, int) __asm__("FUN_08084924");
void f080772e0(L19t *l, int from, int to) __asm__("FUN_080772e0");
void f080772e0(L19t *l, int from, int to)
{
    if (chk080772e0(l, from, to, 779)) {
        int j = from;
        for (int i = to + 1; i < l->count; i++, j++)
            l->data[j] = l->data[i];
        l->count = l->count + (from - to) - 1;
    }
}
