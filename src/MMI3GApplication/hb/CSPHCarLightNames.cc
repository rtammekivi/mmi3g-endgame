/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099a1054[] __asm__("s_099a1054");
extern const char p099a1080[] __asm__("s_099a1080");
extern const char p099a10a8[] __asm__("s_099a10a8");
extern const char p099a10d4[] __asm__("s_099a10d4");
extern const char p099a1104[] __asm__("s_099a1104");
extern const char p099a1134[] __asm__("s_099a1134");
extern const char p099a115c[] __asm__("s_099a115c");
extern const char p099a1184[] __asm__("s_099a1184");
extern const char p099a11b0[] __asm__("s_099a11b0");
extern const char p099a11d8[] __asm__("s_099a11d8");
extern const char p099a1208[] __asm__("s_099a1208");
extern const char p099a1240[] __asm__("s_099a1240");
extern const char p099a126c[] __asm__("s_099a126c");
extern const char p099a1298[] __asm__("s_099a1298");
extern const char p099a12cc[] __asm__("s_099a12cc");
extern const char p099a12f4[] __asm__("s_099a12f4");
extern const char p099a1320[] __asm__("s_099a1320");
extern const char p099a1350[] __asm__("s_099a1350");
extern const char p099a137c[] __asm__("s_099a137c");
extern const char p099a13ac[] __asm__("s_099a13ac");
extern const char p099a13d4[] __asm__("s_099a13d4");
extern const char p099a13fc[] __asm__("s_099a13fc");
extern const char p099a1420[] __asm__("s_099a1420");
extern const char p099a1444[] __asm__("s_099a1444");
extern const char p099a1468[] __asm__("s_099a1468");
extern const char p099a148c[] __asm__("s_099a148c");
extern const char p099a14b8[] __asm__("s_099a14b8");
extern const char p099a14e0[] __asm__("s_099a14e0");
extern const char p099a1508[] __asm__("s_099a1508");
extern const char p099a1530[] __asm__("s_099a1530");
extern const char p099a1560[] __asm__("s_099a1560");
extern const char p099a1580[] __asm__("s_099a1580");
extern const char p099a159c[] __asm__("s_099a159c");
extern const char p099a15bc[] __asm__("s_099a15bc");
extern const char p099a15e8[] __asm__("s_099a15e8");
extern const char p099a160c[] __asm__("s_099a160c");
extern const char p099a1630[] __asm__("s_099a1630");
extern const char p099a1650[] __asm__("s_099a1650");
extern const char p099a166c[] __asm__("s_099a166c");
extern const char p099a1688[] __asm__("s_099a1688");
extern const char p099a16a4[] __asm__("s_099a16a4");
extern const char p099a16c4[] __asm__("s_099a16c4");
extern const char p099a16e8[] __asm__("s_099a16e8");
extern const char p099a1708[] __asm__("s_099a1708");
extern const char p099a1730[] __asm__("s_099a1730");
extern const char p099a1760[] __asm__("s_099a1760");
extern const char p099a1788[] __asm__("s_099a1788");
extern const char p099a17ac[] __asm__("s_099a17ac");
extern const char p099a17d8[] __asm__("s_099a17d8");
extern const char p099a17fc[] __asm__("s_099a17fc");
extern const char p099a181c[] __asm__("s_099a181c");
extern const char p099a183c[] __asm__("s_099a183c");
extern const char p099a185c[] __asm__("s_099a185c");
extern const char p099a1880[] __asm__("s_099a1880");
extern const char p099a18a4[] __asm__("s_099a18a4");
extern const char p099a18cc[] __asm__("s_099a18cc");
extern const char p099a18f4[] __asm__("s_099a18f4");
extern const char p099a1918[] __asm__("s_099a1918");
extern const char p099a1938[] __asm__("s_099a1938");
extern const char p099a195c[] __asm__("s_099a195c");
extern const char p099a1980[] __asm__("s_099a1980");

class CSPHCarLightNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_090b1d2c");
};

const char *CSPHCarLightNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 15: return p099a1054;
        case 7: return p099a1080;
        case 3: return p099a10a8;
        case 1: return p099a10d4;
        case 2: return p099a1104;
        case 5: return p099a1134;
        case 6: return p099a115c;
        case 11: return p099a1184;
        case 9: return p099a11b0;
        case 10: return p099a11d8;
        case 13: return p099a1208;
        case 14: return p099a1240;
        case 1006: return p099a126c;
        case 1002: return p099a1298;
        case 1000: return p099a12cc;
        case 1001: return p099a12f4;
        case 16: return p099a1320;
        case 1004: return p099a1350;
        case 1005: return p099a137c;
        case 1010: return p099a13ac;
        case 1008: return p099a13d4;
        case 1009: return p099a13fc;
        case 1012: return p099a1420;
        case 1011: return p099a1444;
        case 1013: return p099a1468;
        case 1003: return p099a148c;
        case 1007: return p099a14b8;
        case 4: return p099a14e0;
        case 8: return p099a1508;
        case 12: return p099a1530;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc000000eu): return p099a1560;
        case static_cast<int>(0xc0000006u): return p099a1580;
        case static_cast<int>(0xc0000002u): return p099a159c;
        case static_cast<int>(0xc0000000u): return p099a15bc;
        case static_cast<int>(0xc0000001u): return p099a15e8;
        case static_cast<int>(0xc0000004u): return p099a160c;
        case static_cast<int>(0xc0000005u): return p099a1630;
        case static_cast<int>(0xc000000au): return p099a1650;
        case static_cast<int>(0xc0000008u): return p099a166c;
        case static_cast<int>(0xc0000009u): return p099a1688;
        case static_cast<int>(0xc000000cu): return p099a16a4;
        case static_cast<int>(0xc000000du): return p099a16c4;
        case 6: return p099a16e8;
        case 2: return p099a1708;
        case 0: return p099a1730;
        case 1: return p099a1760;
        case static_cast<int>(0xc000000fu): return p099a1788;
        case 4: return p099a17ac;
        case 5: return p099a17d8;
        case 10: return p099a17fc;
        case 8: return p099a181c;
        case 9: return p099a183c;
        case 12: return p099a185c;
        case 11: return p099a1880;
        case 13: return p099a18a4;
        case 3: return p099a18cc;
        case 7: return p099a18f4;
        case static_cast<int>(0xc0000007u): return p099a1918;
        case static_cast<int>(0xc000000bu): return p099a1938;
        case static_cast<int>(0xc0000003u): return p099a195c;
        }
    }
    enumFail(enumLock, 8);
    return p099a1980;
}
