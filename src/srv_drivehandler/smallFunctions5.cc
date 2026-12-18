/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop */
/* asmtree-syms: _ZN9C0804375cC1Esiciss=0x0804375c */
void append080476e8(void *list, const int &v) __asm__("FUN_080476e8");
void addEntry0804cfc8(char *self, int v) __asm__("FUN_0804cfc8");
void addEntry0804cfc8(char *self, int v)
{
    append080476e8(self + 172, v);
}

struct C0804375c {
    short m0;
    int m4;
    int m8;
    int m12;
    short m16;
    short m18;
    C0804375c(short a, int b, char c, int d, short e, short f);
};

C0804375c::C0804375c(short a, int b, char c, int d, short e, short f)
{
    m0 = a;
    m4 = b;
    m8 = (unsigned char)c;
    m12 = d;
    m16 = e;
    m18 = f;
}

struct M0804d5c0;
extern M0804d5c0 *map0804d5c0 __asm__("d_0807f4f0");
int indexOfKey0804d5c0(M0804d5c0 *map, const int &key) __asm__("FUN_08044108");
int *at0804d5c0(M0804d5c0 *map, int i) __asm__("FUN_08043d38");
int fallback0804d5c0() __asm__("FUN_0804caf0");
int lookup0804d5c0(const int &key) __asm__("FUN_0804d5c0");

int lookup0804d5c0(const int &key)
{
    if (map0804d5c0) {
        int i = indexOfKey0804d5c0(map0804d5c0, key);
        if (i != -1)
            return at0804d5c0(map0804d5c0, i)[1];
    }
    return fallback0804d5c0();
}
