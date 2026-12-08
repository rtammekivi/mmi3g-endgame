/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

typedef void (*Fn588)(char *, char *, const int &);
typedef void (*Fn588b)(char *, char *, int *);

void f08531588(char *self) __asm__("FUN_08531588");
void f08531588(char *self)
{
    int b;
    if (*(int *)(self + 0x224) == 0) {
        (*(Fn588 *)(*(char **)self + 124 + 16))(self, self + 0x238, 5);
    } else {
        b = 0;
        if (*(int *)(self + 0x1a8) == 0 || *(int *)(self + 0x254) == 0)
            b = 1;
        (*(Fn588b *)(*(char **)self + 124 + 16))(self, self + 0x238, &b);
    }
}
