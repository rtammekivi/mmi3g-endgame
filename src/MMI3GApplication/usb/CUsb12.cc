/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

int chk89c20c8(char *self, int x) __asm__("FUN_0806ee98");
void other89c20c8(char *self, int a, int b, int c) __asm__("FUN_0806f254");
void h89c2074(char *self, int *p) __asm__("FUN_089c2074");

int f089c20c8(char *self, int *p, int x, int y) __asm__("FUN_089c20c8");
int f089c20c8(char *self, int *p, int x, int y)
{
    int ret = 0;
    if (chk89c20c8(self, x)) {
        p[1] = y;
        h89c2074(self, p);
    } else {
        other89c20c8(self, (int)p, y, x);
        ret = 1;
    }
    return ret;
}
