/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHSMSIdConversion {
public:
    int convert(int id, bool attribute) __asm__("FUN_090f5578");
};

int CSPHSMSIdConversion::convert(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1007: return 7;
        case 7: return static_cast<int>(0xc0000005u);
        case 3: return static_cast<int>(0xc0000002u);
        case 1: return static_cast<int>(0xc0000000u);
        case 2: return static_cast<int>(0xc0000001u);
        case 5: return static_cast<int>(0xc0000004u);
        case 6: return static_cast<int>(0xc0000006u);
        case 1003: return 3;
        case 1001: return 1;
        case 1002: return 2;
        case 1000: return 0;
        case 1005: return 5;
        case 1006: return 6;
        case 2003: return static_cast<int>(0x80000003u);
        case 1010: return 10;
        case 1008: return 8;
        case 1009: return 9;
        case 2001: return static_cast<int>(0x80000001u);
        case 2002: return static_cast<int>(0x80000002u);
        case 2000: return static_cast<int>(0x80000000u);
        case 2007: return static_cast<int>(0x80000007u);
        case 2005: return static_cast<int>(0x80000005u);
        case 2006: return static_cast<int>(0x80000006u);
        case 2009: return static_cast<int>(0x80000009u);
        case 2008: return static_cast<int>(0x80000008u);
        case 2010: return static_cast<int>(0x8000000au);
        case 1004: return 4;
        case 2004: return static_cast<int>(0x80000004u);
        case 4: return static_cast<int>(0xc0000003u);
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000003u): return 4;
        case static_cast<int>(0x80000006u): return 2006;
        case static_cast<int>(0x80000002u): return 2002;
        case static_cast<int>(0x80000000u): return 2000;
        case static_cast<int>(0x80000001u): return 2001;
        case static_cast<int>(0x80000004u): return 2004;
        case static_cast<int>(0x80000005u): return 2005;
        case static_cast<int>(0x8000000au): return 2010;
        case static_cast<int>(0x80000008u): return 2008;
        case static_cast<int>(0x80000009u): return 2009;
        case static_cast<int>(0xc0000001u): return 2;
        case static_cast<int>(0xc0000002u): return 3;
        case static_cast<int>(0xc0000000u): return 1;
        case 3: return 1003;
        case static_cast<int>(0xc0000006u): return 6;
        case static_cast<int>(0xc0000004u): return 5;
        case static_cast<int>(0xc0000005u): return 7;
        case 1: return 1001;
        case 2: return 1002;
        case 0: return 1000;
        case 7: return 1007;
        case 5: return 1005;
        case 6: return 1006;
        case 9: return 1009;
        case 8: return 1008;
        case 10: return 1010;
        case 4: return 1004;
        case static_cast<int>(0x80000003u): return 2003;
        case static_cast<int>(0x80000007u): return 2007;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
