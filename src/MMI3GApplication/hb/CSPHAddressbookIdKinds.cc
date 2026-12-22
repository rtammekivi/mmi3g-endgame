/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHAddressbookIdKinds {
public:
    int kind(int id, bool attribute) __asm__("FUN_0908ade4");
};

int CSPHAddressbookIdKinds::kind(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1023: return 0;
        case 1008: return 0;
        case 1001: return 0;
        case 3: return 4;
        case 1: return 4;
        case 2: return 4;
        case 5: return 4;
        case 4: return 4;
        case 1000: return 0;
        case 1004: return 0;
        case 1002: return 0;
        case 1003: return 0;
        case 1006: return 0;
        case 1007: return 0;
        case 1015: return 0;
        case 1011: return 0;
        case 1009: return 0;
        case 1010: return 0;
        case 1013: return 0;
        case 1014: return 0;
        case 1019: return 0;
        case 1017: return 0;
        case 1018: return 0;
        case 1021: return 0;
        case 1022: return 0;
        case 2008: return 3;
        case 2001: return 3;
        case 1026: return 0;
        case 1024: return 0;
        case 1025: return 1;
        case 1028: return 0;
        case 1027: return 0;
        case 2000: return 3;
        case 2004: return 3;
        case 2002: return 3;
        case 2003: return 3;
        case 2006: return 2;
        case 2007: return 3;
        case 2015: return 3;
        case 2011: return 3;
        case 2009: return 3;
        case 2010: return 3;
        case 2013: return 3;
        case 2014: return 3;
        case 2019: return 3;
        case 2017: return 3;
        case 2018: return 3;
        case 2021: return 3;
        case 2020: return 3;
        case 2022: return 3;
        case 1005: return 0;
        case 1012: return 0;
        case 1016: return 0;
        case 1020: return 0;
        case 2005: return 3;
        case 2012: return 3;
        case 2016: return 3;
        }
    } else {
        switch (id) {
        case 0: return 0;
        case static_cast<int>(0x8000000du): return 3;
        case static_cast<int>(0x80000006u): return 3;
        case static_cast<int>(0x80000002u): return 3;
        case static_cast<int>(0x80000000u): return 3;
        case static_cast<int>(0x80000001u): return 3;
        case static_cast<int>(0x80000004u): return 3;
        case static_cast<int>(0x80000005u): return 3;
        case static_cast<int>(0x80000009u): return 3;
        case static_cast<int>(0x80000007u): return 2;
        case static_cast<int>(0x80000008u): return 3;
        case static_cast<int>(0x8000000bu): return 3;
        case static_cast<int>(0x8000000cu): return 3;
        case static_cast<int>(0x80000014u): return 3;
        case static_cast<int>(0x80000010u): return 3;
        case static_cast<int>(0x8000000eu): return 3;
        case static_cast<int>(0x8000000fu): return 3;
        case static_cast<int>(0x80000012u): return 3;
        case static_cast<int>(0x80000013u): return 3;
        case static_cast<int>(0xc0000001u): return 4;
        case static_cast<int>(0x80000016u): return 3;
        case static_cast<int>(0x80000015u): return 3;
        case static_cast<int>(0xc0000000u): return 4;
        case static_cast<int>(0xc0000003u): return 4;
        case static_cast<int>(0xc0000002u): return 4;
        case static_cast<int>(0xc0000004u): return 4;
        case 14: return 0;
        case 7: return 0;
        case 3: return 0;
        case 1: return 0;
        case 2: return 0;
        case 5: return 0;
        case 6: return 0;
        case 10: return 0;
        case 8: return 0;
        case 9: return 0;
        case 12: return 0;
        case 13: return 0;
        case 21: return 0;
        case 17: return 0;
        case 15: return 0;
        case 16: return 0;
        case 19: return 0;
        case 20: return 0;
        case 25: return 1;
        case 23: return 0;
        case 24: return 0;
        case 27: return 0;
        case 26: return 0;
        case 28: return 0;
        case 4: return 0;
        case 11: return 0;
        case 18: return 0;
        case 22: return 0;
        case static_cast<int>(0x80000003u): return 3;
        case static_cast<int>(0x8000000au): return 3;
        case static_cast<int>(0x80000011u): return 3;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
