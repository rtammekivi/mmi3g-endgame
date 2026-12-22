/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHSoundIdConversion {
public:
    int convert(int id, bool attribute) __asm__("FUN_090f9130");
};

int CSPHSoundIdConversion::convert(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1011: return 31;
        case 18: return static_cast<int>(0xc0000011u);
        case 9: return static_cast<int>(0xc0000006u);
        case 4: return static_cast<int>(0xc0000002u);
        case 2: return static_cast<int>(0xc0000000u);
        case 3: return static_cast<int>(0xc0000001u);
        case 1: return static_cast<int>(0xc0000009u);
        case 6: return static_cast<int>(0xc0000004u);
        case 5: return static_cast<int>(0xc0000003u);
        case 7: return static_cast<int>(0xc000000au);
        case 8: return static_cast<int>(0xc0000005u);
        case 13: return static_cast<int>(0xc000000eu);
        case 11: return static_cast<int>(0xc0000008u);
        case 12: return static_cast<int>(0xc000000bu);
        case 15: return static_cast<int>(0xc000000cu);
        case 14: return static_cast<int>(0xc000000fu);
        case 16: return static_cast<int>(0xc000000du);
        case 17: return static_cast<int>(0xc0000010u);
        case 1002: return 0;
        case 22: return static_cast<int>(0xc0000015u);
        case 20: return static_cast<int>(0xc0000013u);
        case 21: return static_cast<int>(0xc0000014u);
        case 24: return static_cast<int>(0xc0000017u);
        case 23: return static_cast<int>(0xc0000016u);
        case 1000: return 15;
        case 1001: return 6;
        case 1006: return 24;
        case 1004: return 2;
        case 1005: return 7;
        case 1008: return 3;
        case 1007: return 28;
        case 1009: return 8;
        case 1010: return 27;
        case 1029: return 17;
        case 1020: return 19;
        case 1015: return 30;
        case 1013: return 9;
        case 1014: return 26;
        case 1017: return 10;
        case 1016: return 5;
        case 1018: return 25;
        case 1019: return 29;
        case 1024: return 13;
        case 1022: return 12;
        case 1023: return 23;
        case 1026: return 14;
        case 1025: return 22;
        case 1027: return 21;
        case 1028: return 11;
        case 1038: return 40;
        case 1033: return 18;
        case 1031: return 33;
        case 1032: return 16;
        case 1035: return 35;
        case 1034: return 34;
        case 1036: return 36;
        case 1037: return 39;
        case 2001: return static_cast<int>(0x80000001u);
        case 1040: return 38;
        case 1039: return 37;
        case 2000: return static_cast<int>(0x80000000u);
        case 2003: return static_cast<int>(0x80000005u);
        case 2002: return static_cast<int>(0x80000004u);
        case 2004: return static_cast<int>(0x80000002u);
        case 2005: return static_cast<int>(0x80000003u);
        case 1003: return 1;
        case 1012: return 4;
        case 1021: return 20;
        case 1030: return 32;
        case 10: return static_cast<int>(0xc0000007u);
        case 19: return static_cast<int>(0xc0000012u);
        }
    } else {
        switch (id) {
        case 5: return 1016;
        case static_cast<int>(0xc000000bu): return 12;
        case static_cast<int>(0xc0000002u): return 4;
        case static_cast<int>(0x80000003u): return 2005;
        case static_cast<int>(0x80000001u): return 2001;
        case static_cast<int>(0x80000002u): return 2004;
        case static_cast<int>(0x80000005u): return 2003;
        case static_cast<int>(0x80000004u): return 2002;
        case static_cast<int>(0xc0000000u): return 2;
        case static_cast<int>(0xc0000001u): return 3;
        case static_cast<int>(0xc0000006u): return 9;
        case static_cast<int>(0xc0000004u): return 6;
        case static_cast<int>(0xc0000005u): return 8;
        case static_cast<int>(0xc0000008u): return 11;
        case static_cast<int>(0xc0000007u): return 10;
        case static_cast<int>(0xc0000009u): return 1;
        case static_cast<int>(0xc000000au): return 7;
        case static_cast<int>(0xc0000014u): return 21;
        case static_cast<int>(0xc000000fu): return 14;
        case static_cast<int>(0xc000000du): return 16;
        case static_cast<int>(0xc000000eu): return 13;
        case static_cast<int>(0xc0000011u): return 18;
        case static_cast<int>(0xc0000010u): return 17;
        case static_cast<int>(0xc0000012u): return 19;
        case static_cast<int>(0xc0000013u): return 20;
        case 0: return 1002;
        case static_cast<int>(0xc0000016u): return 23;
        case static_cast<int>(0xc0000015u): return 22;
        case static_cast<int>(0xc0000017u): return 24;
        case 2: return 1004;
        case 1: return 1003;
        case 3: return 1008;
        case 4: return 1012;
        case 23: return 1023;
        case 14: return 1026;
        case 9: return 1013;
        case 7: return 1005;
        case 8: return 1009;
        case 11: return 1028;
        case 10: return 1017;
        case 12: return 1022;
        case 13: return 1024;
        case 18: return 1033;
        case 16: return 1032;
        case 17: return 1029;
        case 20: return 1021;
        case 19: return 1020;
        case 21: return 1027;
        case 22: return 1025;
        case 32: return 1030;
        case 27: return 1010;
        case 25: return 1018;
        case 26: return 1014;
        case 29: return 1019;
        case 28: return 1007;
        case 30: return 1015;
        case 31: return 1011;
        case 36: return 1036;
        case 34: return 1034;
        case 35: return 1035;
        case 38: return 1040;
        case 37: return 1039;
        case 39: return 1037;
        case 40: return 1038;
        case 15: return 1000;
        case 6: return 1001;
        case 24: return 1006;
        case 33: return 1031;
        case static_cast<int>(0x80000000u): return 2000;
        case static_cast<int>(0xc0000003u): return 5;
        case static_cast<int>(0xc000000cu): return 15;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
