/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fno-optimize-sibling-calls */
/* asmtree-syms: */

struct E08434160 {
    int m_0;
    void *m_4;
};
E08434160 *at08434160(char *, int) __asm__("FUN_08433a58");
int eq08434160(E08434160 *, const void *) __asm__("FUN_0806d7e8");
void free08434160(void *) __asm__("FUN_0847ba88");
void remove08434160(char *, int, int) __asm__("FUN_084340e8");
void f08434160(char *self, const void *key) __asm__("FUN_08434160");
void f08434160(char *self, const void *key)
{
    char *l = self + 8;
    for (int i = 0; i < *(int *)(self + 8); i++) {
        if (eq08434160(at08434160(l, i), key)) {
            if (at08434160(l, i)->m_4)
                free08434160(at08434160(l, i)->m_4);
            remove08434160(l, i, i);
            i = 0;
        }
    }
}
