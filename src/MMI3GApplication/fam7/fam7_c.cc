/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
int flagTest(char *a, int k) __asm__("FUN_0809b520");
void flagSet(char *a, int k) __asm__("FUN_0809b566");

#define SETONCE(addr) \
    int f##addr(char *self) __asm__("FUN_" #addr); \
    int f##addr(char *self) { int r = 0; if (!flagTest(self + 388, 0)) { flagSet(self + 388, 0); r = 1; } return r; }

SETONCE(084e4794)
SETONCE(084e61fc)
SETONCE(084ea9e0)
SETONCE(084eb19c)

char *castObj(char *, int, int, int, char **) __asm__("FUN_08c65998");
#define CASTSET(addr, k, fk, slot, off, arg) \
    int f##addr(char *self, int a, int c) __asm__("FUN_" #addr); \
    int f##addr(char *self, int a, int c) \
    { \
        int r = 0; \
        char *v = (char *)r; \
        char *o = castObj(self, a, k, 6, &v); \
        if (o && v) { \
            r = (*(int (**)(char *, int))(*(char **)o + slot))(o, arg); \
            if (!flagTest(v + off, fk) && r) \
                flagSet(v + off, fk); \
        } \
        return r; \
    }
CASTSET(084e6558, 0, 0, 56, 0x84, c)
CASTSET(084e6b30, 0, 0, 64, 0x84, c)
CASTSET(084e7fa4, 1, 1, 68, 0x84, c)
CASTSET(084e801c, 2, 2, 80, 0x84, c)
CASTSET(084e8094, 3, 3, 64, 0x84, c)
CASTSET(084e7f2c, 0, 0, 64, 0x84, (unsigned char)c)

int dflt0809be18() __asm__("FUN_0809be18");
int f084e6ba8(char *self, int a) __asm__("FUN_084e6ba8");
int f084e6ba8(char *self, int a)
{
    char *v = 0;
    char *o = castObj(self, a, 0, 13, &v);
    if (o && v)
        return (*(int (**)(char *))(*(char **)o + 88))(o);
    return dflt0809be18();
}
