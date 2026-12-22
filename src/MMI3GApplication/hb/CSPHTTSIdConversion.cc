/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHTTSIdConversion {
public:
    int convert(int id, bool attribute) __asm__("FUN_09115144");
};

int CSPHTTSIdConversion::convert(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 14: return static_cast<int>(0xc000000cu);
        case 7: return static_cast<int>(0xc0000005u);
        case 3: return static_cast<int>(0xc0000000u);
        case 1: return static_cast<int>(0xc000000du);
        case 2: return static_cast<int>(0xc0000001u);
        case 5: return static_cast<int>(0xc0000003u);
        case 6: return static_cast<int>(0xc0000002u);
        case 10: return static_cast<int>(0xc0000008u);
        case 8: return static_cast<int>(0xc0000006u);
        case 9: return static_cast<int>(0xc0000007u);
        case 12: return static_cast<int>(0xc000000au);
        case 13: return static_cast<int>(0xc000000bu);
        case 1006: return 5;
        case 1002: return 1;
        case 1000: return 6;
        case 1001: return 0;
        case 1004: return 3;
        case 1005: return 2;
        case 2003: return static_cast<int>(0x80000003u);
        case 2001: return static_cast<int>(0x80000000u);
        case 2002: return static_cast<int>(0x80000004u);
        case 2000: return static_cast<int>(0x80000006u);
        case 2005: return static_cast<int>(0x80000001u);
        case 2004: return static_cast<int>(0x80000002u);
        case 2006: return static_cast<int>(0x80000005u);
        case 1003: return 4;
        case 4: return static_cast<int>(0xc0000004u);
        case 11: return static_cast<int>(0xc0000009u);
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000006u): return 8;
        case static_cast<int>(0x80000006u): return 2000;
        case static_cast<int>(0x80000002u): return 2004;
        case static_cast<int>(0x80000000u): return 2001;
        case static_cast<int>(0x80000001u): return 2005;
        case static_cast<int>(0x80000004u): return 2002;
        case static_cast<int>(0x80000005u): return 2006;
        case static_cast<int>(0xc0000002u): return 6;
        case static_cast<int>(0xc0000000u): return 3;
        case static_cast<int>(0xc0000001u): return 2;
        case static_cast<int>(0xc0000004u): return 4;
        case static_cast<int>(0xc0000005u): return 7;
        case static_cast<int>(0xc000000du): return 1;
        case static_cast<int>(0xc0000009u): return 11;
        case static_cast<int>(0xc0000007u): return 9;
        case static_cast<int>(0xc0000008u): return 10;
        case static_cast<int>(0xc000000bu): return 13;
        case static_cast<int>(0xc000000cu): return 14;
        case 3: return 1004;
        case 1: return 1002;
        case 2: return 1005;
        case 0: return 1001;
        case 5: return 1006;
        case 4: return 1003;
        case 6: return 1000;
        case static_cast<int>(0x80000003u): return 2003;
        case static_cast<int>(0xc0000003u): return 5;
        case static_cast<int>(0xc000000au): return 12;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
