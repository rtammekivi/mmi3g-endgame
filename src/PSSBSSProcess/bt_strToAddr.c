/* asmtree-cflags: -gcc=3.4 -Os -fno-gcse */

struct bt_bdaddr {
    unsigned char b[6];
};

void *memcpy(void *d, const void *s, unsigned n) __asm__("FUN_08047040");

struct bt_bdaddr bt_strToAddr(const char *s) __asm__("FUN_081e981c");

struct bt_bdaddr bt_strToAddr(const char *s)
{
    struct bt_bdaddr a;
    unsigned char v = 0;
    unsigned char n = 6;

    while ((*s != 0) & (n != 0)) {
        if ((unsigned char)(*s - 48) <= 9)
            v = v * 16 + *s - 48;
        else if ((unsigned char)(*s - 65) <= 5)
            v = v * 16 + *s - 55;
        else if ((unsigned char)(*s - 97) <= 5)
            v = v * 16 + *s - 87;
        else {
            n--;
            a.b[n] = v;
            v = 0;
        }
        s++;
    }
    if (n == 1)
        a.b[0] = v;
    return a;
}
