/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099c3904[] __asm__("s_099c3904");
extern const char p099c392c[] __asm__("s_099c392c");
extern const char p099c3950[] __asm__("s_099c3950");
extern const char p099c3974[] __asm__("s_099c3974");
extern const char p099c399c[] __asm__("s_099c399c");
extern const char p099c39c4[] __asm__("s_099c39c4");
extern const char p099c39e8[] __asm__("s_099c39e8");
extern const char p099c3a10[] __asm__("s_099c3a10");
extern const char p099c3a34[] __asm__("s_099c3a34");
extern const char p099c3a5c[] __asm__("s_099c3a5c");
extern const char p099c3a8c[] __asm__("s_099c3a8c");
extern const char p099c3ab8[] __asm__("s_099c3ab8");
extern const char p099c3ae0[] __asm__("s_099c3ae0");
extern const char p099c3b08[] __asm__("s_099c3b08");
extern const char p099c3b2c[] __asm__("s_099c3b2c");
extern const char p099c3b54[] __asm__("s_099c3b54");
extern const char p099c3b7c[] __asm__("s_099c3b7c");
extern const char p099c3ba4[] __asm__("s_099c3ba4");
extern const char p099c3bc8[] __asm__("s_099c3bc8");
extern const char p099c3bf4[] __asm__("s_099c3bf4");
extern const char p099c3c18[] __asm__("s_099c3c18");
extern const char p099c3c44[] __asm__("s_099c3c44");
extern const char p099c3c6c[] __asm__("s_099c3c6c");
extern const char p099c3c94[] __asm__("s_099c3c94");
extern const char p099c3cbc[] __asm__("s_099c3cbc");
extern const char p099c3ce8[] __asm__("s_099c3ce8");
extern const char p099c3d0c[] __asm__("s_099c3d0c");
extern const char p099c3d30[] __asm__("s_099c3d30");
extern const char p099c3d54[] __asm__("s_099c3d54");
extern const char p099c3d84[] __asm__("s_099c3d84");
extern const char p099c3da0[] __asm__("s_099c3da0");
extern const char p099c3dc4[] __asm__("s_099c3dc4");
extern const char p099c3de0[] __asm__("s_099c3de0");
extern const char p099c3dfc[] __asm__("s_099c3dfc");
extern const char p099c3e18[] __asm__("s_099c3e18");
extern const char p099c3e40[] __asm__("s_099c3e40");
extern const char p099c3e5c[] __asm__("s_099c3e5c");
extern const char p099c3e78[] __asm__("s_099c3e78");
extern const char p099c3e94[] __asm__("s_099c3e94");
extern const char p099c3eb4[] __asm__("s_099c3eb4");
extern const char p099c3ecc[] __asm__("s_099c3ecc");
extern const char p099c3eec[] __asm__("s_099c3eec");
extern const char p099c3f04[] __asm__("s_099c3f04");
extern const char p099c3f24[] __asm__("s_099c3f24");
extern const char p099c3f40[] __asm__("s_099c3f40");
extern const char p099c3f5c[] __asm__("s_099c3f5c");
extern const char p099c3f74[] __asm__("s_099c3f74");
extern const char p099c3f90[] __asm__("s_099c3f90");
extern const char p099c3fb0[] __asm__("s_099c3fb0");
extern const char p099c3fd0[] __asm__("s_099c3fd0");
extern const char p099c3fec[] __asm__("s_099c3fec");
extern const char p099c4008[] __asm__("s_099c4008");
extern const char p099c4020[] __asm__("s_099c4020");
extern const char p099c4040[] __asm__("s_099c4040");
extern const char p099c4060[] __asm__("s_099c4060");
extern const char p099c4088[] __asm__("s_099c4088");
extern const char p099c40a4[] __asm__("s_099c40a4");
extern const char p099c40c0[] __asm__("s_099c40c0");
extern const char p099c40e4[] __asm__("s_099c40e4");

class CSPHSwdlDeviceInfoNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_091016d4");
};

const char *CSPHSwdlDeviceInfoNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1013: return p099c3904;
        case 1005: return p099c392c;
        case 1001: return p099c3950;
        case 1: return p099c3974;
        case 1000: return p099c399c;
        case 1003: return p099c39c4;
        case 1004: return p099c39e8;
        case 1009: return p099c3a10;
        case 1007: return p099c3a34;
        case 1008: return p099c3a5c;
        case 1011: return p099c3a8c;
        case 1012: return p099c3ab8;
        case 2004: return p099c3ae0;
        case 2000: return p099c3b08;
        case 1014: return p099c3b2c;
        case 1015: return p099c3b54;
        case 2002: return p099c3b7c;
        case 2003: return p099c3ba4;
        case 2008: return p099c3bc8;
        case 2006: return p099c3bf4;
        case 2007: return p099c3c18;
        case 2010: return p099c3c44;
        case 2009: return p099c3c6c;
        case 2011: return p099c3c94;
        case 1010: return p099c3cbc;
        case 1002: return p099c3ce8;
        case 1006: return p099c3d0c;
        case 2001: return p099c3d30;
        case 2005: return p099c3d54;
        }
    } else {
        switch (id) {
        case 1: return p099c3d84;
        case static_cast<int>(0x80000006u): return p099c3da0;
        case static_cast<int>(0x80000002u): return p099c3dc4;
        case static_cast<int>(0x80000000u): return p099c3de0;
        case static_cast<int>(0x80000001u): return p099c3dfc;
        case static_cast<int>(0x80000004u): return p099c3e18;
        case static_cast<int>(0x80000005u): return p099c3e40;
        case static_cast<int>(0x8000000au): return p099c3e5c;
        case static_cast<int>(0x80000008u): return p099c3e78;
        case static_cast<int>(0x80000009u): return p099c3e94;
        case static_cast<int>(0xc0000000u): return p099c3eb4;
        case static_cast<int>(0x8000000bu): return p099c3ecc;
        case 0: return p099c3eec;
        case 8: return p099c3f04;
        case 4: return p099c3f24;
        case 2: return p099c3f40;
        case 3: return p099c3f5c;
        case 6: return p099c3f74;
        case 7: return p099c3f90;
        case 12: return p099c3fb0;
        case 10: return p099c3fd0;
        case 11: return p099c3fec;
        case 14: return p099c4008;
        case 13: return p099c4020;
        case 15: return p099c4040;
        case 5: return p099c4060;
        case 9: return p099c4088;
        case static_cast<int>(0x80000003u): return p099c40a4;
        case static_cast<int>(0x80000007u): return p099c40c0;
        }
    }
    enumFail(enumLock, 8);
    return p099c40e4;
}
