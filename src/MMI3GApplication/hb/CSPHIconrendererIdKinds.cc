/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHIconrendererIdKinds {
public:
    int kind(int id, bool attribute) __asm__("FUN_090517c0");
};

int CSPHIconrendererIdKinds::kind(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1002: return 0;
        case 1000: return 0;
        case 1001: return 0;
        case 2001: return 3;
        case 2000: return 3;
        case 2002: return 3;
        }
    } else {
        switch (id) {
        case static_cast<int>(0x80000002u): return 3;
        case static_cast<int>(0x80000000u): return 3;
        case static_cast<int>(0x80000001u): return 3;
        case 1: return 0;
        case 0: return 0;
        case 2: return 0;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
