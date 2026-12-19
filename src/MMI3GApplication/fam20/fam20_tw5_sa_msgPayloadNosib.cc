/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

char *create085f55f8(void *self, int kind) __asm__("FUN_085f54d0");
void post085f55f8(void *self, char *m) __asm__("FUN_08093164");
void f085f55f8(void *self, const int *p1, int p2, int p3, int p4) __asm__("FUN_085f55f8");
void f085f55f8(void *self, const int *p1, int p2, int p3, const int p4)
{
    char *m = create085f55f8(self, 4);
    char *q = m + 56;
    *(int *)(q + 40) = *p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 52) = p3;
    *(int *)(q + 56) = p4;
    post085f55f8(self, m);
}
