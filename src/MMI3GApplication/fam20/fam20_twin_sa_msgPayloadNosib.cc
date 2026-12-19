/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

char *create085f55ac(void *self, int kind) __asm__("FUN_085f54d0");
void post085f55ac(void *self, char *m) __asm__("FUN_08093164");
void f085f55ac(void *self, const int *p1, int p2, int p3, int p4) __asm__("FUN_085f55ac");
void f085f55ac(void *self, const int *p1, int p2, int p3, const int p4)
{
    char *m = create085f55ac(self, 3);
    char *q = m + 56;
    *(int *)(q + 40) = *p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 44) = p3;
    *(int *)(q + 48) = p4;
    post085f55ac(self, m);
}

char *create085f575c(void *self, int kind) __asm__("FUN_085f54d0");
void post085f575c(void *self, char *m) __asm__("FUN_08093164");
void f085f575c(void *self, int p1, const int *p2) __asm__("FUN_085f575c");
void f085f575c(void *self, int p1, const int *p2)
{
    char *m = create085f575c(self, 7);
    char *q = m + 56;
    *(int *)(q + 36) = p1;
    *(int *)(q + 64) = *p2;
    post085f575c(self, m);
}
