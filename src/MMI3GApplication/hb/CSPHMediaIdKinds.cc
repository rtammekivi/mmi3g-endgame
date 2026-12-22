/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHMediaIdKinds {
public:
    int kind(int id, bool attribute) __asm__("FUN_090cd994");
};

int CSPHMediaIdKinds::kind(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1005: return 0;
        case 16: return 4;
        case 8: return 4;
        case 4: return 4;
        case 2: return 4;
        case 3: return 4;
        case 1: return 4;
        case 6: return 4;
        case 7: return 4;
        case 12: return 4;
        case 10: return 4;
        case 11: return 4;
        case 14: return 4;
        case 15: return 4;
        case 24: return 4;
        case 20: return 4;
        case 18: return 4;
        case 19: return 4;
        case 22: return 4;
        case 23: return 4;
        case 1001: return 1;
        case 26: return 4;
        case 25: return 4;
        case 1000: return 1;
        case 1003: return 0;
        case 1004: return 1;
        case 1021: return 0;
        case 1013: return 1;
        case 1009: return 1;
        case 1007: return 1;
        case 1008: return 1;
        case 1011: return 1;
        case 1012: return 1;
        case 1017: return 1;
        case 1015: return 1;
        case 1016: return 1;
        case 1019: return 1;
        case 1020: return 1;
        case 1029: return 1;
        case 1025: return 1;
        case 1023: return 1;
        case 1024: return 1;
        case 1027: return 1;
        case 1028: return 0;
        case 2003: return 2;
        case 2001: return 3;
        case 2002: return 3;
        case 2000: return 2;
        case 2005: return 2;
        case 2004: return 3;
        case 2006: return 3;
        case 2007: return 2;
        case 1010: return 1;
        case 1014: return 1;
        case 1026: return 1;
        case 1018: return 1;
        case 1022: return 1;
        case 1002: return 1;
        case 1006: return 1;
        case 13: return 4;
        case 17: return 4;
        case 9: return 4;
        case 21: return 4;
        case 5: return 4;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000017u): return 4;
        case static_cast<int>(0xc0000007u): return 4;
        case static_cast<int>(0x80000007u): return 2;
        case static_cast<int>(0x80000003u): return 2;
        case static_cast<int>(0x80000001u): return 2;
        case static_cast<int>(0x80000002u): return 3;
        case static_cast<int>(0x80000005u): return 2;
        case static_cast<int>(0x80000006u): return 3;
        case static_cast<int>(0xc0000003u): return 4;
        case static_cast<int>(0xc0000001u): return 4;
        case static_cast<int>(0xc0000002u): return 4;
        case static_cast<int>(0xc0000000u): return 4;
        case static_cast<int>(0xc0000005u): return 4;
        case static_cast<int>(0xc0000006u): return 4;
        case static_cast<int>(0xc000000fu): return 4;
        case static_cast<int>(0xc000000bu): return 4;
        case static_cast<int>(0xc0000009u): return 4;
        case static_cast<int>(0xc000000au): return 4;
        case static_cast<int>(0xc000000du): return 4;
        case static_cast<int>(0xc000000eu): return 4;
        case static_cast<int>(0xc0000013u): return 4;
        case static_cast<int>(0xc0000011u): return 4;
        case static_cast<int>(0xc0000012u): return 4;
        case static_cast<int>(0xc0000015u): return 4;
        case static_cast<int>(0xc0000016u): return 4;
        case 13: return 1;
        case 5: return 1;
        case 1: return 1;
        case static_cast<int>(0xc0000019u): return 4;
        case static_cast<int>(0xc0000018u): return 4;
        case 0: return 1;
        case 3: return 1;
        case 4: return 1;
        case 9: return 1;
        case 7: return 1;
        case 8: return 1;
        case 11: return 1;
        case 12: return 0;
        case 21: return 1;
        case 17: return 1;
        case 15: return 1;
        case 16: return 1;
        case 19: return 1;
        case 20: return 1;
        case 25: return 1;
        case 23: return 1;
        case 24: return 0;
        case 27: return 1;
        case 26: return 0;
        case 28: return 1;
        case 29: return 0;
        case 18: return 1;
        case 2: return 1;
        case 6: return 1;
        case 22: return 1;
        case 14: return 1;
        case 10: return 1;
        case static_cast<int>(0x80000000u): return 3;
        case static_cast<int>(0x80000004u): return 3;
        case static_cast<int>(0xc0000004u): return 4;
        case static_cast<int>(0xc0000008u): return 4;
        case static_cast<int>(0xc0000010u): return 4;
        case static_cast<int>(0xc000000cu): return 4;
        case static_cast<int>(0xc0000014u): return 4;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
