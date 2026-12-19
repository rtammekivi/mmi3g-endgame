/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

char *create0808a2b8(void *self, int kind) __asm__("FUN_0808a0d4");
void post0808a2b8(void *self, char *m) __asm__("FUN_08093164");
void f0808a2b8(void *self, const char *p1, const int *p2) __asm__("FUN_0808a2b8");
void f0808a2b8(void *self, const char *p1, const int *p2)
{
    char *m = create0808a2b8(self, 7);
    char *q = m + 56;
    *(char *)(q + 68) = *p1;
    *(int *)(q + 92) = *p2;
    post0808a2b8(self, m);
}

char *create0808a2fc(void *self, int kind) __asm__("FUN_0808a0d4");
void post0808a2fc(void *self, char *m) __asm__("FUN_08093164");
void f0808a2fc(void *self, const short *p1, const int *p2) __asm__("FUN_0808a2fc");
void f0808a2fc(void *self, const short *p1, const int *p2)
{
    char *m = create0808a2fc(self, 5);
    char *q = m + 56;
    *(short *)(q + 86) = *p1;
    *(int *)(q + 96) = *p2;
    post0808a2fc(self, m);
}

char *create0808a344(void *self, int kind) __asm__("FUN_0808a0d4");
void post0808a344(void *self, char *m) __asm__("FUN_08093164");
void f0808a344(void *self, const char *p1) __asm__("FUN_0808a344");
void f0808a344(void *self, const char *p1)
{
    char *m = create0808a344(self, 8);
    char *q = m + 56;
    *(char *)(q + 68) = *p1;
    post0808a344(self, m);
}

char *create0808a37c(void *self, int kind) __asm__("FUN_0808a0d4");
void post0808a37c(void *self, char *m) __asm__("FUN_08093164");
void f0808a37c(void *self, const short *p1, const short *p2) __asm__("FUN_0808a37c");
void f0808a37c(void *self, const short *p1, const short *p2)
{
    char *m = create0808a37c(self, 9);
    char *q = m + 56;
    *(short *)(q + 124) = *p1;
    *(short *)(q + 126) = *p2;
    post0808a37c(self, m);
}

char *create0808a3c0(void *self, int kind) __asm__("FUN_0808a0d4");
void post0808a3c0(void *self, char *m) __asm__("FUN_08093164");
void f0808a3c0(void *self, const short *p1, const short *p2) __asm__("FUN_0808a3c0");
void f0808a3c0(void *self, const short *p1, const short *p2)
{
    char *m = create0808a3c0(self, 10);
    char *q = m + 56;
    *(short *)(q + 124) = *p1;
    *(short *)(q + 126) = *p2;
    post0808a3c0(self, m);
}

char *create0808a404(void *self, int kind) __asm__("FUN_0808a0d4");
void post0808a404(void *self, char *m) __asm__("FUN_08093164");
void f0808a404(void *self, const char *p1, const short *p2) __asm__("FUN_0808a404");
void f0808a404(void *self, const char *p1, const short *p2)
{
    char *m = create0808a404(self, 11);
    char *q = m + 56;
    *(char *)(q + 68) = *p1;
    *(short *)(q + 126) = *p2;
    post0808a404(self, m);
}

char *create08478304(void *self, int kind) __asm__("FUN_08478014");
void post08478304(void *self, char *m) __asm__("FUN_08093164");
void f08478304(void *self, const int *p1) __asm__("FUN_08478304");
void f08478304(void *self, const int *p1)
{
    char *m = create08478304(self, 11);
    char *q = m + 56;
    *(int *)(q + 64) = *p1;
    post08478304(self, m);
}

char *create0847e184(void *self, int kind) __asm__("FUN_0847dcec");
void post0847e184(void *self, char *m) __asm__("FUN_08093164");
void f0847e184(void *self, const char *p1, const char *p2, const int *p3) __asm__("FUN_0847e184");
void f0847e184(void *self, const char *p1, const char *p2, const int *p3)
{
    char *m = create0847e184(self, 16);
    char *q = m + 56;
    *(char *)(q + 4) = *p1;
    *(char *)(q + 5) = *p2;
    *(int *)(q + 24) = *p3;
    post0847e184(self, m);
}
