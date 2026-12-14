/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

char *create0917b564(void *self, int kind) __asm__("FUN_0917b488");
void post0917b564(void *self, char *m) __asm__("FUN_08093164");
void f0917b564(void *self, const int *p1, int p2, int p3, int p4) __asm__("FUN_0917b564");
void f0917b564(void *self, const int *p1, int p2, int p3, const int p4)
{
    char *m = create0917b564(self, 3);
    char *q = m + 56;
    *(int *)(q + 40) = *p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 44) = p3;
    *(int *)(q + 48) = p4;
    post0917b564(self, m);
}

char *create0917b5b0(void *self, int kind) __asm__("FUN_0917b488");
void post0917b5b0(void *self, char *m) __asm__("FUN_08093164");
void f0917b5b0(void *self, const int *p1, int p2, int p3, int p4) __asm__("FUN_0917b5b0");
void f0917b5b0(void *self, const int *p1, int p2, int p3, const int p4)
{
    char *m = create0917b5b0(self, 4);
    char *q = m + 56;
    *(int *)(q + 40) = *p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 52) = p3;
    *(int *)(q + 56) = p4;
    post0917b5b0(self, m);
}

char *create0917b714(void *self, int kind) __asm__("FUN_0917b488");
void post0917b714(void *self, char *m) __asm__("FUN_08093164");
void f0917b714(void *self, int p1, const int *p2) __asm__("FUN_0917b714");
void f0917b714(void *self, int p1, const int *p2)
{
    char *m = create0917b714(self, 7);
    char *q = m + 56;
    *(int *)(q + 36) = p1;
    *(int *)(q + 64) = *p2;
    post0917b714(self, m);
}

char *create0917e7d0(void *self, int kind) __asm__("FUN_0917e3e4");
void post0917e7d0(void *self, char *m) __asm__("FUN_08093164");
void f0917e7d0(void *self, int p1, const int *p2) __asm__("FUN_0917e7d0");
void f0917e7d0(void *self, int p1, const int *p2)
{
    char *m = create0917e7d0(self, 14);
    char *q = m + 56;
    *(int *)(q + 68) = p1;
    *(int *)(q + 64) = *p2;
    post0917e7d0(self, m);
}
