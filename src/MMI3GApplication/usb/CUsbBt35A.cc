/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

int g089c24a8(char *, unsigned) __asm__("FUN_0806ee48");
char *h089c24a8(char *, int) __asm__("FUN_08060c80");
char *k089c24a8(int) __asm__("FUN_0807e738");
void m089c24a8(char *, char *, int, unsigned) __asm__("FUN_089becfc");
void n089c24a8(char *, int, char *) __asm__("FUN_0806f2a0");

void f089c24a8(char *self, unsigned id) __asm__("FUN_089c24a8");
void f089c24a8(char *self, unsigned id)
{
    int fl = 0;
    unsigned key = id;
    switch (id) {
    case 0xc0000000u:
        *(int *)(self + 0xd0) = 1;
        fl = 0x203;
        break;
    case 0xc0000001u:
        *(int *)(self + 0xd4) = 1;
        fl = 0x203;
        break;
    case 0xc0000002u:
        *(int *)(self + 0xd8) = 1;
        fl = 0x203;
        break;
    case 0xc0000003u:
        *(int *)(self + 0xdc) = 1;
        fl = 0x203;
        break;
    case 0x80000000u:
        fl = 0x201;
        break;
    case 0x80000001u:
        fl = 0x201;
        break;
    case 0x80000002u:
        fl = 0x201;
        break;
    case 0x80000003u:
        fl = 0x201;
        break;
    case 0:
        key = 0x80000000u;
        fl = 0x204;
        break;
    case 1:
        key = 0x80000002u;
        fl = 0x204;
        break;
    case 2:
        key = 0x80000003u;
        fl = 0x204;
        break;
    }
    int r = g089c24a8(self, key);
    if (r >= 0) {
        char *q = h089c24a8(self + 16, r) + 8;
        char *m = k089c24a8(0xc8);
        if (m)
            m089c24a8(m, q, fl, id);
        n089c24a8(self, r, m);
    }
}
