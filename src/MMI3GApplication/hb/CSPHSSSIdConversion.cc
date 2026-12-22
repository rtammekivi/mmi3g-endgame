/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHSSSIdConversion {
public:
    int convert(int id, bool toDsi) __asm__("FUN_090fe0a4");
};

int CSPHSSSIdConversion::convert(int id, bool toDsi)
{
    if (toDsi) {
        switch (id) {
        case 1000: return 0;
        case 1001: return 1;
        case 2000: return static_cast<int>(0x80000000u);
        case 2001: return static_cast<int>(0x80000001u);
        case 1: return static_cast<int>(0xc0000000u);
        case 2: return static_cast<int>(0xc0000001u);
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000000u): return 1;
        case static_cast<int>(0xc0000001u): return 2;
        case 0: return 1000;
        case 1: return 1001;
        case static_cast<int>(0x80000000u): return 2000;
        case static_cast<int>(0x80000001u): return 2001;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
