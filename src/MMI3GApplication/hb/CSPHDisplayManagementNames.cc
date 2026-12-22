/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099aac38[] __asm__("s_099aac38");
extern const char p099aac60[] __asm__("s_099aac60");
extern const char p099aac8c[] __asm__("s_099aac8c");
extern const char p099aacb4[] __asm__("s_099aacb4");
extern const char p099aace0[] __asm__("s_099aace0");
extern const char p099aad0c[] __asm__("s_099aad0c");
extern const char p099aad34[] __asm__("s_099aad34");
extern const char p099aad5c[] __asm__("s_099aad5c");
extern const char p099aad88[] __asm__("s_099aad88");
extern const char p099aadb4[] __asm__("s_099aadb4");
extern const char p099aade4[] __asm__("s_099aade4");
extern const char p099aae10[] __asm__("s_099aae10");
extern const char p099aae3c[] __asm__("s_099aae3c");
extern const char p099aae68[] __asm__("s_099aae68");
extern const char p099aae8c[] __asm__("s_099aae8c");
extern const char p099aaeb4[] __asm__("s_099aaeb4");
extern const char p099aaed8[] __asm__("s_099aaed8");
extern const char p099aaefc[] __asm__("s_099aaefc");
extern const char p099aaf20[] __asm__("s_099aaf20");
extern const char p099aaf48[] __asm__("s_099aaf48");
extern const char p099aaf74[] __asm__("s_099aaf74");
extern const char p099aaf9c[] __asm__("s_099aaf9c");
extern const char p099aafc8[] __asm__("s_099aafc8");
extern const char p099aafec[] __asm__("s_099aafec");
extern const char p099ab014[] __asm__("s_099ab014");
extern const char p099ab038[] __asm__("s_099ab038");
extern const char p099ab064[] __asm__("s_099ab064");
extern const char p099ab08c[] __asm__("s_099ab08c");
extern const char p099ab0bc[] __asm__("s_099ab0bc");
extern const char p099ab0e4[] __asm__("s_099ab0e4");
extern const char p099ab100[] __asm__("s_099ab100");
extern const char p099ab11c[] __asm__("s_099ab11c");
extern const char p099ab138[] __asm__("s_099ab138");
extern const char p099ab154[] __asm__("s_099ab154");
extern const char p099ab170[] __asm__("s_099ab170");
extern const char p099ab190[] __asm__("s_099ab190");
extern const char p099ab1b0[] __asm__("s_099ab1b0");
extern const char p099ab1cc[] __asm__("s_099ab1cc");
extern const char p099ab1e4[] __asm__("s_099ab1e4");
extern const char p099ab1fc[] __asm__("s_099ab1fc");
extern const char p099ab21c[] __asm__("s_099ab21c");
extern const char p099ab238[] __asm__("s_099ab238");
extern const char p099ab254[] __asm__("s_099ab254");
extern const char p099ab26c[] __asm__("s_099ab26c");
extern const char p099ab28c[] __asm__("s_099ab28c");
extern const char p099ab2ac[] __asm__("s_099ab2ac");
extern const char p099ab2d0[] __asm__("s_099ab2d0");
extern const char p099ab2ec[] __asm__("s_099ab2ec");
extern const char p099ab308[] __asm__("s_099ab308");
extern const char p099ab320[] __asm__("s_099ab320");
extern const char p099ab33c[] __asm__("s_099ab33c");
extern const char p099ab358[] __asm__("s_099ab358");
extern const char p099ab374[] __asm__("s_099ab374");
extern const char p099ab38c[] __asm__("s_099ab38c");
extern const char p099ab3a8[] __asm__("s_099ab3a8");
extern const char p099ab3c4[] __asm__("s_099ab3c4");
extern const char p099ab3e8[] __asm__("s_099ab3e8");
extern const char p099ab400[] __asm__("s_099ab400");
extern const char p099ab420[] __asm__("s_099ab420");

class CSPHDisplayManagementNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_090c600c");
};

const char *CSPHDisplayManagementNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1014: return p099aac38;
        case 1006: return p099aac60;
        case 1002: return p099aac8c;
        case 1000: return p099aacb4;
        case 1001: return p099aace0;
        case 1004: return p099aad0c;
        case 1005: return p099aad34;
        case 1010: return p099aad5c;
        case 1008: return p099aad88;
        case 1009: return p099aadb4;
        case 1012: return p099aade4;
        case 1013: return p099aae10;
        case 2001: return p099aae3c;
        case 1017: return p099aae68;
        case 1015: return p099aae8c;
        case 1016: return p099aaeb4;
        case 1019: return p099aaed8;
        case 1018: return p099aaefc;
        case 2000: return p099aaf20;
        case 2005: return p099aaf48;
        case 2003: return p099aaf74;
        case 2004: return p099aaf9c;
        case 2007: return p099aafc8;
        case 2006: return p099aafec;
        case 2008: return p099ab014;
        case 1003: return p099ab038;
        case 1007: return p099ab064;
        case 1011: return p099ab08c;
        case 2002: return p099ab0bc;
        }
    } else {
        switch (id) {
        case 5: return p099ab0e4;
        case static_cast<int>(0x80000006u): return p099ab100;
        case static_cast<int>(0x80000002u): return p099ab11c;
        case static_cast<int>(0x80000000u): return p099ab138;
        case static_cast<int>(0x80000001u): return p099ab154;
        case static_cast<int>(0x80000004u): return p099ab170;
        case static_cast<int>(0x80000005u): return p099ab190;
        case 1: return p099ab1b0;
        case static_cast<int>(0x80000008u): return p099ab1cc;
        case static_cast<int>(0x80000007u): return p099ab1e4;
        case 0: return p099ab1fc;
        case 3: return p099ab21c;
        case 4: return p099ab238;
        case 12: return p099ab254;
        case 8: return p099ab26c;
        case 6: return p099ab28c;
        case 7: return p099ab2ac;
        case 10: return p099ab2d0;
        case 11: return p099ab2ec;
        case 16: return p099ab308;
        case 14: return p099ab320;
        case 15: return p099ab33c;
        case 18: return p099ab358;
        case 17: return p099ab374;
        case 19: return p099ab38c;
        case 2: return p099ab3a8;
        case 9: return p099ab3c4;
        case 13: return p099ab3e8;
        case static_cast<int>(0x80000003u): return p099ab400;
        }
    }
    enumFail(enumLock, 8);
    return p099ab420;
}
