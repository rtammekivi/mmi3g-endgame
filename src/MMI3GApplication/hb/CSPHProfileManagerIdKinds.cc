/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHProfileManagerIdKinds {
public:
    int kind(int id, bool attribute) __asm__("FUN_090efb98");
};

int CSPHProfileManagerIdKinds::kind(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1006: return 0;
        case 8: return 4;
        case 4: return 4;
        case 2: return 4;
        case 3: return 4;
        case 1: return 4;
        case 6: return 4;
        case 7: return 4;
        case 1001: return 0;
        case 10: return 4;
        case 9: return 4;
        case 1000: return 0;
        case 1003: return 0;
        case 1002: return 0;
        case 1004: return 0;
        case 1005: return 0;
        case 2003: return 2;
        case 1010: return 0;
        case 1008: return 1;
        case 1009: return 0;
        case 2000: return 2;
        case 1011: return 1;
        case 2001: return 3;
        case 2002: return 3;
        case 2007: return 3;
        case 2005: return 3;
        case 2006: return 3;
        case 2009: return 3;
        case 2008: return 3;
        case 2010: return 3;
        case 2011: return 3;
        case 1007: return 1;
        case 2004: return 2;
        case 5: return 4;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000004u): return 4;
        case static_cast<int>(0x80000007u): return 3;
        case static_cast<int>(0x80000003u): return 3;
        case static_cast<int>(0x80000001u): return 2;
        case static_cast<int>(0x80000002u): return 2;
        case static_cast<int>(0x80000005u): return 3;
        case static_cast<int>(0x80000006u): return 3;
        case static_cast<int>(0x8000000bu): return 3;
        case static_cast<int>(0x80000009u): return 3;
        case static_cast<int>(0x8000000au): return 3;
        case static_cast<int>(0xc0000001u): return 4;
        case static_cast<int>(0xc0000000u): return 4;
        case static_cast<int>(0xc0000002u): return 4;
        case static_cast<int>(0xc0000003u): return 4;
        case 3: return 0;
        case static_cast<int>(0xc0000008u): return 4;
        case static_cast<int>(0xc0000006u): return 4;
        case static_cast<int>(0xc0000007u): return 4;
        case 0: return 0;
        case static_cast<int>(0xc0000009u): return 4;
        case 1: return 0;
        case 2: return 0;
        case 7: return 0;
        case 5: return 1;
        case 6: return 0;
        case 9: return 0;
        case 8: return 0;
        case 10: return 1;
        case 11: return 1;
        case 4: return 0;
        case static_cast<int>(0x80000000u): return 2;
        case static_cast<int>(0x80000004u): return 3;
        case static_cast<int>(0x80000008u): return 3;
        case static_cast<int>(0xc0000005u): return 4;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
