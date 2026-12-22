/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099cc150[] __asm__("s_099cc150");
extern const char p099cc168[] __asm__("s_099cc168");
extern const char p099cc188[] __asm__("s_099cc188");
extern const char p099cc19c[] __asm__("s_099cc19c");
extern const char p099cc1b8[] __asm__("s_099cc1b8");
extern const char p099cc1d0[] __asm__("s_099cc1d0");
extern const char p099cc1e4[] __asm__("s_099cc1e4");
extern const char p099cc1f8[] __asm__("s_099cc1f8");
extern const char p099cc210[] __asm__("s_099cc210");
extern const char p099cc228[] __asm__("s_099cc228");
extern const char p099cc240[] __asm__("s_099cc240");
extern const char p099cc258[] __asm__("s_099cc258");
extern const char p099cc270[] __asm__("s_099cc270");
extern const char p099cc288[] __asm__("s_099cc288");
extern const char p099cc2a4[] __asm__("s_099cc2a4");
extern const char p099cc2bc[] __asm__("s_099cc2bc");
extern const char p099cc2d8[] __asm__("s_099cc2d8");
extern const char p099cc2f0[] __asm__("s_099cc2f0");
extern const char p099cc308[] __asm__("s_099cc308");
extern const char p099cc320[] __asm__("s_099cc320");
extern const char p099cc33c[] __asm__("s_099cc33c");
extern const char p099cc358[] __asm__("s_099cc358");
extern const char p099cc370[] __asm__("s_099cc370");
extern const char p099cc388[] __asm__("s_099cc388");
extern const char p099cc3a0[] __asm__("s_099cc3a0");
extern const char p099cc3b8[] __asm__("s_099cc3b8");
extern const char p099cc3d0[] __asm__("s_099cc3d0");
extern const char p099cc3e4[] __asm__("s_099cc3e4");
extern const char p099cc3fc[] __asm__("s_099cc3fc");
extern const char p099cc410[] __asm__("s_099cc410");
extern const char p099cc428[] __asm__("s_099cc428");
extern const char p099cc444[] __asm__("s_099cc444");
extern const char p099cc460[] __asm__("s_099cc460");
extern const char p099cc478[] __asm__("s_099cc478");
extern const char p099cc494[] __asm__("s_099cc494");
extern const char p099cc4ac[] __asm__("s_099cc4ac");
extern const char p099cc4bc[] __asm__("s_099cc4bc");
extern const char p099cc4cc[] __asm__("s_099cc4cc");
extern const char p099cc4dc[] __asm__("s_099cc4dc");
extern const char p099cc4ec[] __asm__("s_099cc4ec");
extern const char p099cc508[] __asm__("s_099cc508");
extern const char p099cc51c[] __asm__("s_099cc51c");
extern const char p099cc52c[] __asm__("s_099cc52c");
extern const char p099cc540[] __asm__("s_099cc540");
extern const char p099cc554[] __asm__("s_099cc554");
extern const char p099cc564[] __asm__("s_099cc564");
extern const char p099cc574[] __asm__("s_099cc574");
extern const char p099cc58c[] __asm__("s_099cc58c");
extern const char p099cc5a8[] __asm__("s_099cc5a8");
extern const char p099cc5c0[] __asm__("s_099cc5c0");
extern const char p099cc5dc[] __asm__("s_099cc5dc");
extern const char p099cc5f4[] __asm__("s_099cc5f4");
extern const char p099cc60c[] __asm__("s_099cc60c");
extern const char p099cc624[] __asm__("s_099cc624");
extern const char p099cc63c[] __asm__("s_099cc63c");
extern const char p099cc64c[] __asm__("s_099cc64c");
extern const char p099cc65c[] __asm__("s_099cc65c");

class CSPHTTSNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_09114bb8");
};

const char *CSPHTTSNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 14: return p099cc150;
        case 7: return p099cc168;
        case 3: return p099cc188;
        case 1: return p099cc19c;
        case 2: return p099cc1b8;
        case 5: return p099cc1d0;
        case 6: return p099cc1e4;
        case 10: return p099cc1f8;
        case 8: return p099cc210;
        case 9: return p099cc228;
        case 12: return p099cc240;
        case 13: return p099cc258;
        case 1006: return p099cc270;
        case 1002: return p099cc288;
        case 1000: return p099cc2a4;
        case 1001: return p099cc2bc;
        case 1004: return p099cc2d8;
        case 1005: return p099cc2f0;
        case 2003: return p099cc308;
        case 2001: return p099cc320;
        case 2002: return p099cc33c;
        case 2000: return p099cc358;
        case 2005: return p099cc370;
        case 2004: return p099cc388;
        case 2006: return p099cc3a0;
        case 1003: return p099cc3b8;
        case 4: return p099cc3d0;
        case 11: return p099cc3e4;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000006u): return p099cc3fc;
        case static_cast<int>(0x80000006u): return p099cc410;
        case static_cast<int>(0x80000002u): return p099cc428;
        case static_cast<int>(0x80000000u): return p099cc444;
        case static_cast<int>(0x80000001u): return p099cc460;
        case static_cast<int>(0x80000004u): return p099cc478;
        case static_cast<int>(0x80000005u): return p099cc494;
        case static_cast<int>(0xc0000002u): return p099cc4ac;
        case static_cast<int>(0xc0000000u): return p099cc4bc;
        case static_cast<int>(0xc0000001u): return p099cc4cc;
        case static_cast<int>(0xc0000004u): return p099cc4dc;
        case static_cast<int>(0xc0000005u): return p099cc4ec;
        case static_cast<int>(0xc000000du): return p099cc508;
        case static_cast<int>(0xc0000009u): return p099cc51c;
        case static_cast<int>(0xc0000007u): return p099cc52c;
        case static_cast<int>(0xc0000008u): return p099cc540;
        case static_cast<int>(0xc000000bu): return p099cc554;
        case static_cast<int>(0xc000000cu): return p099cc564;
        case 3: return p099cc574;
        case 1: return p099cc58c;
        case 2: return p099cc5a8;
        case 0: return p099cc5c0;
        case 5: return p099cc5dc;
        case 4: return p099cc5f4;
        case 6: return p099cc60c;
        case static_cast<int>(0x80000003u): return p099cc624;
        case static_cast<int>(0xc0000003u): return p099cc63c;
        case static_cast<int>(0xc000000au): return p099cc64c;
        }
    }
    enumFail(enumLock, 8);
    return p099cc65c;
}
