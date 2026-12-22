/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");

class CSPHTelephonyIdConversion {
public:
    int convert(int id, bool attribute) __asm__("FUN_0910de18");
};

int CSPHTelephonyIdConversion::convert(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1012: return 8;
        case 17: return static_cast<int>(0xc0000010u);
        case 8: return static_cast<int>(0xc000000bu);
        case 4: return static_cast<int>(0xc0000001u);
        case 2: return static_cast<int>(0xc0000009u);
        case 3: return static_cast<int>(0xc000000fu);
        case 1: return static_cast<int>(0xc0000000u);
        case 6: return static_cast<int>(0xc0000002u);
        case 7: return static_cast<int>(0xc0000004u);
        case 12: return static_cast<int>(0xc0000003u);
        case 10: return static_cast<int>(0xc0000007u);
        case 11: return static_cast<int>(0xc0000008u);
        case 14: return static_cast<int>(0xc0000006u);
        case 13: return static_cast<int>(0xc0000005u);
        case 15: return static_cast<int>(0xc000000eu);
        case 16: return static_cast<int>(0xc000000du);
        case 1003: return 11;
        case 21: return static_cast<int>(0xc0000014u);
        case 19: return static_cast<int>(0xc0000012u);
        case 20: return static_cast<int>(0xc0000013u);
        case 1001: return 24;
        case 1002: return 10;
        case 1000: return 9;
        case 1007: return 1;
        case 1005: return 3;
        case 1006: return 4;
        case 1009: return 5;
        case 1008: return 2;
        case 1010: return 6;
        case 1011: return 7;
        case 2003: return static_cast<int>(0x80000008u);
        case 1020: return 19;
        case 1016: return 13;
        case 1014: return 15;
        case 1015: return 20;
        case 1018: return 17;
        case 1019: return 18;
        case 1024: return 23;
        case 1022: return 22;
        case 1023: return 21;
        case 2000: return static_cast<int>(0x80000006u);
        case 1025: return 25;
        case 2001: return static_cast<int>(0x80000007u);
        case 2002: return static_cast<int>(0x80000013u);
        case 2011: return static_cast<int>(0x8000000cu);
        case 2007: return static_cast<int>(0x80000003u);
        case 2005: return static_cast<int>(0x80000005u);
        case 2006: return static_cast<int>(0x80000004u);
        case 2009: return static_cast<int>(0x80000001u);
        case 2010: return static_cast<int>(0x80000009u);
        case 2015: return static_cast<int>(0x8000000fu);
        case 2013: return static_cast<int>(0x8000000du);
        case 2014: return static_cast<int>(0x8000000eu);
        case 2017: return static_cast<int>(0x8000000bu);
        case 2016: return static_cast<int>(0x80000010u);
        case 2018: return static_cast<int>(0x80000012u);
        case 2019: return static_cast<int>(0x80000011u);
        case 1004: return 0;
        case 1013: return 12;
        case 1021: return 14;
        case 1017: return 16;
        case 2004: return static_cast<int>(0x80000000u);
        case 2008: return static_cast<int>(0x80000002u);
        case 2012: return static_cast<int>(0x8000000au);
        case 5: return static_cast<int>(0xc000000au);
        case 9: return static_cast<int>(0xc000000cu);
        case 18: return static_cast<int>(0xc0000011u);
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc000000du): return 16;
        case static_cast<int>(0x80000010u): return 2016;
        case static_cast<int>(0x80000007u): return 2001;
        case static_cast<int>(0x80000003u): return 2007;
        case static_cast<int>(0x80000001u): return 2009;
        case static_cast<int>(0x80000002u): return 2008;
        case static_cast<int>(0x80000005u): return 2005;
        case static_cast<int>(0x80000006u): return 2000;
        case static_cast<int>(0x8000000bu): return 2017;
        case static_cast<int>(0x80000009u): return 2010;
        case static_cast<int>(0x8000000au): return 2012;
        case static_cast<int>(0x8000000du): return 2013;
        case static_cast<int>(0x8000000cu): return 2011;
        case static_cast<int>(0x8000000eu): return 2014;
        case static_cast<int>(0x8000000fu): return 2015;
        case static_cast<int>(0xc0000004u): return 7;
        case static_cast<int>(0xc0000000u): return 1;
        case static_cast<int>(0x80000012u): return 2018;
        case static_cast<int>(0x80000011u): return 2019;
        case static_cast<int>(0x80000013u): return 2002;
        case static_cast<int>(0xc0000002u): return 6;
        case static_cast<int>(0xc0000003u): return 12;
        case static_cast<int>(0xc0000008u): return 11;
        case static_cast<int>(0xc0000006u): return 14;
        case static_cast<int>(0xc0000007u): return 10;
        case static_cast<int>(0xc000000au): return 5;
        case static_cast<int>(0xc0000009u): return 2;
        case static_cast<int>(0xc000000bu): return 8;
        case static_cast<int>(0xc000000cu): return 9;
        case 9: return 1000;
        case 0: return 1004;
        case static_cast<int>(0xc0000011u): return 18;
        case static_cast<int>(0xc000000fu): return 3;
        case static_cast<int>(0xc0000010u): return 17;
        case static_cast<int>(0xc0000013u): return 20;
        case static_cast<int>(0xc0000012u): return 19;
        case static_cast<int>(0xc0000014u): return 21;
        case 4: return 1006;
        case 2: return 1008;
        case 3: return 1005;
        case 6: return 1010;
        case 5: return 1009;
        case 7: return 1011;
        case 8: return 1012;
        case 17: return 1018;
        case 13: return 1016;
        case 11: return 1003;
        case 12: return 1013;
        case 15: return 1014;
        case 16: return 1017;
        case 21: return 1023;
        case 19: return 1020;
        case 20: return 1015;
        case 23: return 1024;
        case 22: return 1022;
        case 24: return 1001;
        case 25: return 1025;
        case 10: return 1002;
        case 14: return 1021;
        case 1: return 1007;
        case 18: return 1019;
        case static_cast<int>(0x80000008u): return 2003;
        case static_cast<int>(0x80000000u): return 2004;
        case static_cast<int>(0x80000004u): return 2006;
        case static_cast<int>(0xc0000001u): return 4;
        case static_cast<int>(0xc0000005u): return 13;
        case static_cast<int>(0xc000000eu): return 15;
        }
    }
    enumFail(enumLock, 8);
    return -1;
}
