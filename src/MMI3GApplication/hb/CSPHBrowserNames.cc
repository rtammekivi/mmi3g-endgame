/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099959e8[] __asm__("s_099959e8");
extern const char p09995a08[] __asm__("s_09995a08");
extern const char p09995a28[] __asm__("s_09995a28");
extern const char p09995a44[] __asm__("s_09995a44");
extern const char p09995a64[] __asm__("s_09995a64");
extern const char p09995a80[] __asm__("s_09995a80");
extern const char p09995aa4[] __asm__("s_09995aa4");
extern const char p09995ac0[] __asm__("s_09995ac0");
extern const char p09995adc[] __asm__("s_09995adc");
extern const char p09995af8[] __asm__("s_09995af8");
extern const char p09995b18[] __asm__("s_09995b18");
extern const char p09995b30[] __asm__("s_09995b30");
extern const char p09995b4c[] __asm__("s_09995b4c");
extern const char p09995b68[] __asm__("s_09995b68");
extern const char p09995b88[] __asm__("s_09995b88");
extern const char p09995ba8[] __asm__("s_09995ba8");
extern const char p09995bc4[] __asm__("s_09995bc4");
extern const char p09995be4[] __asm__("s_09995be4");
extern const char p09995bfc[] __asm__("s_09995bfc");
extern const char p09995c18[] __asm__("s_09995c18");
extern const char p09995c3c[] __asm__("s_09995c3c");
extern const char p09995c5c[] __asm__("s_09995c5c");
extern const char p09995c7c[] __asm__("s_09995c7c");
extern const char p09995c98[] __asm__("s_09995c98");
extern const char p09995cbc[] __asm__("s_09995cbc");
extern const char p09995cdc[] __asm__("s_09995cdc");
extern const char p09995cfc[] __asm__("s_09995cfc");
extern const char p09995d18[] __asm__("s_09995d18");
extern const char p09995d38[] __asm__("s_09995d38");
extern const char p09995d50[] __asm__("s_09995d50");
extern const char p09995d70[] __asm__("s_09995d70");
extern const char p09995d8c[] __asm__("s_09995d8c");
extern const char p09995da0[] __asm__("s_09995da0");
extern const char p09995dc4[] __asm__("s_09995dc4");
extern const char p09995de4[] __asm__("s_09995de4");
extern const char p09995e00[] __asm__("s_09995e00");
extern const char p09995e14[] __asm__("s_09995e14");
extern const char p09995e28[] __asm__("s_09995e28");
extern const char p09995e44[] __asm__("s_09995e44");
extern const char p09995e5c[] __asm__("s_09995e5c");
extern const char p09995e70[] __asm__("s_09995e70");
extern const char p09995e84[] __asm__("s_09995e84");
extern const char p09995ea0[] __asm__("s_09995ea0");
extern const char p09995eb8[] __asm__("s_09995eb8");
extern const char p09995ed4[] __asm__("s_09995ed4");
extern const char p09995ef0[] __asm__("s_09995ef0");
extern const char p09995f0c[] __asm__("s_09995f0c");
extern const char p09995f28[] __asm__("s_09995f28");
extern const char p09995f40[] __asm__("s_09995f40");
extern const char p09995f5c[] __asm__("s_09995f5c");
extern const char p09995f78[] __asm__("s_09995f78");
extern const char p09995f94[] __asm__("s_09995f94");
extern const char p09995fb0[] __asm__("s_09995fb0");
extern const char p09995fd0[] __asm__("s_09995fd0");
extern const char p09995fec[] __asm__("s_09995fec");
extern const char p09996008[] __asm__("s_09996008");
extern const char p09996020[] __asm__("s_09996020");
extern const char p09996038[] __asm__("s_09996038");
extern const char p09996050[] __asm__("s_09996050");
extern const char p09996068[] __asm__("s_09996068");
extern const char p0999607c[] __asm__("s_0999607c");

class CSPHBrowserNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_090996ac");
};

const char *CSPHBrowserNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1008: return p099959e8;
        case 1000: return p09995a08;
        case 3: return p09995a28;
        case 1: return p09995a44;
        case 2: return p09995a64;
        case 5: return p09995a80;
        case 4: return p09995aa4;
        case 6: return p09995ac0;
        case 1004: return p09995adc;
        case 1002: return p09995af8;
        case 1003: return p09995b18;
        case 1006: return p09995b30;
        case 1007: return p09995b4c;
        case 1016: return p09995b68;
        case 1012: return p09995b88;
        case 1010: return p09995ba8;
        case 1011: return p09995bc4;
        case 1014: return p09995be4;
        case 1015: return p09995bfc;
        case 2000: return p09995c18;
        case 1018: return p09995c3c;
        case 1017: return p09995c5c;
        case 1019: return p09995c7c;
        case 2002: return p09995c98;
        case 2001: return p09995cbc;
        case 2003: return p09995cdc;
        case 1001: return p09995cfc;
        case 1005: return p09995d18;
        case 1009: return p09995d38;
        case 1013: return p09995d50;
        }
    } else {
        switch (id) {
        case 4: return p09995d70;
        case static_cast<int>(0xc0000002u): return p09995d8c;
        case static_cast<int>(0x80000002u): return p09995da0;
        case static_cast<int>(0x80000000u): return p09995dc4;
        case static_cast<int>(0x80000001u): return p09995de4;
        case static_cast<int>(0xc0000000u): return p09995e00;
        case static_cast<int>(0xc0000001u): return p09995e14;
        case static_cast<int>(0x80000003u): return p09995e28;
        case 0: return p09995e44;
        case static_cast<int>(0xc0000004u): return p09995e5c;
        case static_cast<int>(0xc0000003u): return p09995e70;
        case static_cast<int>(0xc0000005u): return p09995e84;
        case 2: return p09995ea0;
        case 3: return p09995eb8;
        case 12: return p09995ed4;
        case 8: return p09995ef0;
        case 6: return p09995f0c;
        case 7: return p09995f28;
        case 10: return p09995f40;
        case 11: return p09995f5c;
        case 16: return p09995f78;
        case 14: return p09995f94;
        case 15: return p09995fb0;
        case 18: return p09995fd0;
        case 17: return p09995fec;
        case 19: return p09996008;
        case 1: return p09996020;
        case 13: return p09996038;
        case 5: return p09996050;
        case 9: return p09996068;
        }
    }
    enumFail(enumLock, 8);
    return p0999607c;
}
