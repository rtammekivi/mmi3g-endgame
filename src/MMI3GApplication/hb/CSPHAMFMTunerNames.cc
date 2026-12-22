/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099918fc[] __asm__("s_099918fc");
extern const char p09991924[] __asm__("s_09991924");
extern const char p09991948[] __asm__("s_09991948");
extern const char p0999196c[] __asm__("s_0999196c");
extern const char p09991990[] __asm__("s_09991990");
extern const char p099919b0[] __asm__("s_099919b0");
extern const char p099919d4[] __asm__("s_099919d4");
extern const char p099919f4[] __asm__("s_099919f4");
extern const char p09991a20[] __asm__("s_09991a20");
extern const char p09991a48[] __asm__("s_09991a48");
extern const char p09991a6c[] __asm__("s_09991a6c");
extern const char p09991a8c[] __asm__("s_09991a8c");
extern const char p09991aa8[] __asm__("s_09991aa8");
extern const char p09991ac8[] __asm__("s_09991ac8");
extern const char p09991ae4[] __asm__("s_09991ae4");
extern const char p09991b04[] __asm__("s_09991b04");
extern const char p09991b28[] __asm__("s_09991b28");
extern const char p09991b48[] __asm__("s_09991b48");
extern const char p09991b68[] __asm__("s_09991b68");
extern const char p09991b94[] __asm__("s_09991b94");
extern const char p09991bc0[] __asm__("s_09991bc0");
extern const char p09991be0[] __asm__("s_09991be0");
extern const char p09991c04[] __asm__("s_09991c04");
extern const char p09991c2c[] __asm__("s_09991c2c");
extern const char p09991c54[] __asm__("s_09991c54");
extern const char p09991c7c[] __asm__("s_09991c7c");
extern const char p09991ca0[] __asm__("s_09991ca0");
extern const char p09991cbc[] __asm__("s_09991cbc");
extern const char p09991ce0[] __asm__("s_09991ce0");
extern const char p09991d04[] __asm__("s_09991d04");
extern const char p09991d1c[] __asm__("s_09991d1c");
extern const char p09991d34[] __asm__("s_09991d34");
extern const char p09991d54[] __asm__("s_09991d54");
extern const char p09991d78[] __asm__("s_09991d78");
extern const char p09991d9c[] __asm__("s_09991d9c");
extern const char p09991dc4[] __asm__("s_09991dc4");
extern const char p09991de8[] __asm__("s_09991de8");
extern const char p09991e00[] __asm__("s_09991e00");
extern const char p09991e18[] __asm__("s_09991e18");
extern const char p09991e30[] __asm__("s_09991e30");
extern const char p09991e4c[] __asm__("s_09991e4c");
extern const char p09991e60[] __asm__("s_09991e60");
extern const char p09991e78[] __asm__("s_09991e78");
extern const char p09991e90[] __asm__("s_09991e90");
extern const char p09991ea4[] __asm__("s_09991ea4");
extern const char p09991eb4[] __asm__("s_09991eb4");
extern const char p09991ed4[] __asm__("s_09991ed4");
extern const char p09991ef0[] __asm__("s_09991ef0");
extern const char p09991f08[] __asm__("s_09991f08");
extern const char p09991f24[] __asm__("s_09991f24");
extern const char p09991f4c[] __asm__("s_09991f4c");
extern const char p09991f70[] __asm__("s_09991f70");
extern const char p09991f88[] __asm__("s_09991f88");
extern const char p09991fa8[] __asm__("s_09991fa8");
extern const char p09991fbc[] __asm__("s_09991fbc");
extern const char p09991fd4[] __asm__("s_09991fd4");
extern const char p09991ff0[] __asm__("s_09991ff0");
extern const char p09992004[] __asm__("s_09992004");
extern const char p0999201c[] __asm__("s_0999201c");

class CSPHAMFMTunerNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_090906a8");
};

const char *CSPHAMFMTunerNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1001: return p099918fc;
        case 7: return p09991924;
        case 3: return p09991948;
        case 1: return p0999196c;
        case 2: return p09991990;
        case 5: return p099919b0;
        case 6: return p099919d4;
        case 11: return p099919f4;
        case 9: return p09991a20;
        case 10: return p09991a48;
        case 13: return p09991a6c;
        case 12: return p09991a8c;
        case 1000: return p09991aa8;
        case 1008: return p09991ac8;
        case 1004: return p09991ae4;
        case 1002: return p09991b04;
        case 1003: return p09991b28;
        case 1006: return p09991b48;
        case 1007: return p09991b68;
        case 2001: return p09991b94;
        case 1010: return p09991bc0;
        case 1009: return p09991be0;
        case 2000: return p09991c04;
        case 2003: return p09991c2c;
        case 2002: return p09991c54;
        case 2004: return p09991c7c;
        case 1005: return p09991ca0;
        case 4: return p09991cbc;
        case 8: return p09991ce0;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000009u): return p09991d04;
        case static_cast<int>(0xc0000001u): return p09991d1c;
        case static_cast<int>(0x80000002u): return p09991d34;
        case static_cast<int>(0x80000000u): return p09991d54;
        case static_cast<int>(0x80000001u): return p09991d78;
        case static_cast<int>(0x80000004u): return p09991d9c;
        case static_cast<int>(0x80000003u): return p09991dc4;
        case static_cast<int>(0xc0000000u): return p09991de8;
        case static_cast<int>(0xc0000005u): return p09991e00;
        case static_cast<int>(0xc0000003u): return p09991e18;
        case static_cast<int>(0xc0000004u): return p09991e30;
        case static_cast<int>(0xc0000007u): return p09991e4c;
        case static_cast<int>(0xc0000008u): return p09991e60;
        case 3: return p09991e78;
        case static_cast<int>(0xc000000cu): return p09991e90;
        case static_cast<int>(0xc000000au): return p09991ea4;
        case static_cast<int>(0xc000000bu): return p09991eb4;
        case 1: return p09991ed4;
        case 2: return p09991ef0;
        case 0: return p09991f08;
        case 7: return p09991f24;
        case 5: return p09991f4c;
        case 6: return p09991f70;
        case 9: return p09991f88;
        case 8: return p09991fa8;
        case 10: return p09991fbc;
        case 4: return p09991fd4;
        case static_cast<int>(0xc0000002u): return p09991ff0;
        case static_cast<int>(0xc0000006u): return p09992004;
        }
    }
    enumFail(enumLock, 8);
    return p0999201c;
}
