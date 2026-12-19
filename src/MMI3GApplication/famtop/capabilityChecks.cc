/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -fno-omit-frame-pointer */
typedef int (*F0)(void *self);
typedef int (*F1)(void *self, void *a);
#define V0(o) (*(F0 *)(*(char **)(o) + 168))
#define V1(o, k) (*(F1 *)(*(char **)(o) + (k)))
int f092394c4(void *self, void *a) __asm__("FUN_092394c4");
int f092394c4(void *self, void *a)
{
    register void *b __asm__("r9") = a;
    int r1 = 0;
    if (V0(self)(self))
        r1 = 1;
    int r2 = r1 && V1(self, 160)(self, b);
    int r3 = r2 && V1(self, 164)(self, b);
    return r3;
}
