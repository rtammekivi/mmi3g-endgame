struct M { char pad[20]; int kind; };
void a0(void *self, M *m) __asm__("FUN_086a4bd4");
void a1(void *self, M *m) __asm__("FUN_086a4c12");
void b0(void *self, M *m) __asm__("FUN_086a5214");
void b1(void *self, M *m) __asm__("FUN_086a44a0");
void f(void *self, M *m) __asm__("FUN_086a4c44");
void f(void *self, M *m)
{
    switch (m->kind) {
    case 0: a0(self, m); break;
    case 1: a1(self, m); break;
    }
}
void g(void *self, M *m) __asm__("FUN_086a52b8");
void g(void *self, M *m)
{
    switch (m->kind) {
    case 0: b0(self, m); break;
    case 1: b1(self, m); break;
    }
}
/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
