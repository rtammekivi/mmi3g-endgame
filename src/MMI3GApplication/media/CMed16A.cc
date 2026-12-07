/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void g0879cec8(void *a) __asm__("FUN_0879cec8");
void g0879cf80(void *a) __asm__("FUN_0879cf80");

void f087971cc(char *self, void *a) __asm__("FUN_087971cc");
void f087971cc(char *self, void *a)
{
    char *p = self + 64;
    int m = *(int *)(p + 48);
    if (m != 1) {
        if (m == 2) {
            g0879cec8(a);
            g0879cf80(a);
        }
    } else {
        g0879cf80(a);
    }
}

void a0879_918d6cc(void *a, void *b) __asm__("FUN_0918d6cc");
void a0879_8465b68(void *a, void *b) __asm__("FUN_08465b68");
void a0879_844cc9c(void *a, void *b) __asm__("FUN_0844cc9c");

void f08794328(char *self) __asm__("FUN_08794328");
void f08794328(char *self)
{
    char *x = self ? self + 48 : 0;
    a0879_918d6cc(*(void **)(self + 64 + 12), x);
    char *y = self ? self + 4 : 0;
    a0879_8465b68(*(void **)(self + 64 + 8), y);
    char *z = self ? self + 24 : 0;
    a0879_844cc9c(*(void **)(self + 64 + 16), z);
}
