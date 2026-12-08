/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void pre088302f4(void *o) __asm__("FUN_08094a38");
void post088302f4(void *o, int a, int b) __asm__("FUN_08094afc");

void f088302f4(char *self, int a, unsigned b) __asm__("FUN_088302f4");
void f088302f4(char *self, int a, unsigned b)
{
    char *p = self + 64;
    pre088302f4(*(void **)(p + 44));
    int mapped;
    switch (b) {
    case 0:
        mapped = 0xff;
        break;
    case 1:
        mapped = 0;
        break;
    case 2:
        mapped = 1;
        break;
    case 3:
        mapped = 2;
        break;
    default:
        mapped = 0xff;
        break;
    }
    char *o = *(char **)(p + 36);
    (*(void (**)(char *, int, int))(*(char **)o + 156))(o, a, mapped);
    post088302f4(*(void **)(p + 44), 10000, 1);
}
