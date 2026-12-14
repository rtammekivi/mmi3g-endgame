/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-optimize-sibling-calls */

char *create09185604(void *self, int kind) __asm__("FUN_09185548");
void post09185604(void *self, char *m) __asm__("FUN_08093164");
void f09185604(void *self, int p1, int p2, int p3) __asm__("FUN_09185604");
void f09185604(void *self, int p1, int p2, int p3)
{
    register void *s __asm__("r10") = self;
    char *m = create09185604(s, 0);
    char *q = m + 56;
    *(int *)(q + 8) = p1;
    *(int *)(q + 12) = p2;
    *(int *)(q + 16) = p3;
    post09185604(s, m);
}

char *create09185764(void *self, int kind) __asm__("FUN_09185548");
void post09185764(void *self, char *m) __asm__("FUN_08093164");
void f09185764(void *self, int p1, int p2, int p3) __asm__("FUN_09185764");
void f09185764(void *self, int p1, int p2, int p3)
{
    register void *s __asm__("r10") = self;
    char *m = create09185764(s, 16);
    char *q = m + 56;
    *(int *)(q + 32) = p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 40) = p3;
    post09185764(s, m);
}

char *create091858d0(void *self, int kind) __asm__("FUN_09185548");
void post091858d0(void *self, char *m) __asm__("FUN_08093164");
void f091858d0(void *self, int p1, int p2, int p3) __asm__("FUN_091858d0");
void f091858d0(void *self, int p1, int p2, int p3)
{
    register void *s __asm__("r10") = self;
    char *m = create091858d0(s, 3);
    char *q = m + 56;
    *(int *)(q + 32) = p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 40) = p3;
    post091858d0(s, m);
}

char *create09185918(void *self, int kind) __asm__("FUN_09185548");
void post09185918(void *self, char *m) __asm__("FUN_08093164");
void f09185918(void *self, int p1, int p2, int p3) __asm__("FUN_09185918");
void f09185918(void *self, int p1, int p2, int p3)
{
    register void *s __asm__("r10") = self;
    char *m = create09185918(s, 4);
    char *q = m + 56;
    *(int *)(q + 32) = p1;
    *(int *)(q + 36) = p2;
    *(int *)(q + 40) = p3;
    post09185918(s, m);
}

char *create09185b14(void *self, int kind) __asm__("FUN_09185548");
void post09185b14(void *self, char *m) __asm__("FUN_08093164");
void f09185b14(void *self, int p1, int p2) __asm__("FUN_09185b14");
void f09185b14(void *self, int p1, int p2)
{
    register void *s __asm__("r10") = self;
    char *m = create09185b14(s, 17);
    char *q = m + 56;
    *(int *)(q + 8) = p1;
    *(int *)(q + 12) = p2;
    post09185b14(s, m);
}

char *create0918d818(void *self, int kind) __asm__("FUN_0918d6e4");
void post0918d818(void *self, char *m) __asm__("FUN_08093164");
void f0918d818(void *self, int p1, int p2) __asm__("FUN_0918d818");
void f0918d818(void *self, int p1, int p2)
{
    register void *s __asm__("r10") = self;
    char *m = create0918d818(s, 3);
    char *q = m + 56;
    *(int *)(q + 12) = p1;
    *(int *)(q + 16) = p2;
    post0918d818(s, m);
}

struct D09191090 { int f0; int f4; int f8; };
struct M09191090 { char h[56]; D09191090 d; };
M09191090 *create09191090(void *self, int kind) __asm__("FUN_0919103c");
void post09191090(void *self, M09191090 *m) __asm__("FUN_08093164");
void f09191090(void *self, int p1, int p2, int p3) __asm__("FUN_09191090");
void f09191090(void *self, int p1, int p2, int p3)
{
    M09191090 *m = create09191090(self, 2);
    m->d.f0 = p1;
    m->d.f4 = p2;
    D09191090 &d = m->d;
    d.f8 = p3;
    post09191090(self, m);
}

struct D09191358 { int f0; int f4; int f8; };
struct M09191358 { char h[56]; D09191358 d; };
M09191358 *create09191358(void *self, int kind) __asm__("FUN_0919103c");
void post09191358(void *self, M09191358 *m) __asm__("FUN_08093164");
void f09191358(void *self, int p1, int p2, int p3) __asm__("FUN_09191358");
void f09191358(void *self, int p1, int p2, int p3)
{
    M09191358 *m = create09191358(self, 13);
    m->d.f0 = p1;
    m->d.f4 = p2;
    D09191358 &d = m->d;
    d.f8 = p3;
    post09191358(self, m);
}
