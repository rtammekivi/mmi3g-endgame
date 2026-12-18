/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */

unsigned long long now0804ce04(unsigned long long *t) __asm__("FUN_08046b08");
unsigned long long elapsed0804ce04(unsigned long long t) __asm__("FUN_0804ce04");

unsigned long long elapsed0804ce04(unsigned long long t)
{
    unsigned long long now = now0804ce04(0);
    if (t > now)
        return 0;
    return now - t;
}

struct M0804ba0c;
extern M0804ba0c *map0804ba0c __asm__("d_080505e0");
int indexOfKey0804ba0c(M0804ba0c *map, const int &key) __asm__("FUN_0804b9c8");
int *at0804ba0c(M0804ba0c *map, int i) __asm__("FUN_0804b5c8");
int fallback0804ba0c() __asm__("FUN_0804b3e4");
int lookup0804ba0c(const int &key) __asm__("FUN_0804ba0c");

int lookup0804ba0c(const int &key)
{
    if (map0804ba0c) {
        int i = indexOfKey0804ba0c(map0804ba0c, key);
        if (i != -1)
            return at0804ba0c(map0804ba0c, i)[1];
    }
    return fallback0804ba0c();
}
