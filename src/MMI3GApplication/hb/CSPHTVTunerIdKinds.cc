/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

enum Kind {
    KIND_NONE = -1,
    KIND_REQUEST = 1,
    KIND_REPLY = 2,
    KIND_ATTRIBUTE = 4
};

class CSPHTVTunerIdKinds {
public:
    Kind name(int id, bool attribute) __asm__("FUN_091197e0");
};

Kind CSPHTVTunerIdKinds::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 25: return KIND_ATTRIBUTE;
        case 12: return KIND_ATTRIBUTE;
        case 6: return KIND_ATTRIBUTE;
        case 3: return KIND_ATTRIBUTE;
        case 1: return KIND_ATTRIBUTE;
        case 2: return KIND_ATTRIBUTE;
        case 4: return KIND_ATTRIBUTE;
        case 5: return KIND_ATTRIBUTE;
        case 9: return KIND_ATTRIBUTE;
        case 7: return KIND_ATTRIBUTE;
        case 8: return KIND_ATTRIBUTE;
        case 10: return KIND_ATTRIBUTE;
        case 11: return KIND_ATTRIBUTE;
        case 18: return KIND_ATTRIBUTE;
        case 15: return KIND_ATTRIBUTE;
        case 13: return KIND_ATTRIBUTE;
        case 14: return KIND_ATTRIBUTE;
        case 16: return KIND_ATTRIBUTE;
        case 17: return KIND_ATTRIBUTE;
        case 21: return KIND_ATTRIBUTE;
        case 19: return KIND_ATTRIBUTE;
        case 20: return KIND_ATTRIBUTE;
        case 23: return KIND_ATTRIBUTE;
        case 24: return KIND_ATTRIBUTE;
        case 1011: return KIND_REQUEST;
        case 1004: return KIND_REQUEST;
        case 1001: return KIND_REQUEST;
        case 26: return KIND_ATTRIBUTE;
        case 1000: return KIND_REQUEST;
        case 1002: return KIND_REQUEST;
        case 1003: return KIND_REQUEST;
        case 1007: return KIND_REQUEST;
        case 1005: return KIND_REQUEST;
        case 1006: return KIND_REQUEST;
        case 1009: return KIND_REQUEST;
        case 1010: return KIND_REQUEST;
        case 1017: return KIND_REQUEST;
        case 1014: return KIND_REQUEST;
        case 1012: return KIND_REQUEST;
        case 1013: return KIND_REQUEST;
        case 1015: return KIND_REQUEST;
        case 1016: return KIND_REQUEST;
        case 2002: return KIND_REPLY;
        case 2000: return KIND_REPLY;
        case 2001: return KIND_REPLY;
        case 2004: return KIND_REPLY;
        case 2003: return KIND_REPLY;
        case 2005: return KIND_REPLY;
        case 1008: return KIND_REQUEST;
        case 22: return KIND_ATTRIBUTE;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000012u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000005u): return KIND_ATTRIBUTE;
        case static_cast<int>(0x80000005u): return KIND_REPLY;
        case static_cast<int>(0x80000002u): return KIND_REPLY;
        case static_cast<int>(0x80000000u): return KIND_REPLY;
        case static_cast<int>(0x80000001u): return KIND_REPLY;
        case static_cast<int>(0x80000003u): return KIND_REPLY;
        case static_cast<int>(0x80000004u): return KIND_REPLY;
        case static_cast<int>(0xc0000002u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000000u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000001u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000003u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000004u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc000000bu): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000008u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000006u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000007u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000009u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc000000au): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc000000eu): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc000000cu): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc000000du): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000010u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000011u): return KIND_ATTRIBUTE;
        case 5: return KIND_REQUEST;
        case static_cast<int>(0xc0000018u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000015u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000013u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000014u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000016u): return KIND_ATTRIBUTE;
        case static_cast<int>(0xc0000017u): return KIND_ATTRIBUTE;
        case 1: return KIND_REQUEST;
        case static_cast<int>(0xc0000019u): return KIND_ATTRIBUTE;
        case 0: return KIND_REQUEST;
        case 3: return KIND_REQUEST;
        case 4: return KIND_REQUEST;
        case 11: return KIND_REQUEST;
        case 8: return KIND_REQUEST;
        case 6: return KIND_REQUEST;
        case 7: return KIND_REQUEST;
        case 9: return KIND_REQUEST;
        case 10: return KIND_REQUEST;
        case 14: return KIND_REQUEST;
        case 12: return KIND_REQUEST;
        case 13: return KIND_REQUEST;
        case 16: return KIND_REQUEST;
        case 15: return KIND_REQUEST;
        case 17: return KIND_REQUEST;
        case 2: return KIND_REQUEST;
        case static_cast<int>(0xc000000fu): return KIND_ATTRIBUTE;
        }
    }
    enumFail(enumLock, 8);
    return KIND_NONE;
}
