/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p099be6f8[] __asm__("s_099be6f8");
extern const char p099be718[] __asm__("s_099be718");
extern const char p099be734[] __asm__("s_099be734");
extern const char p099be74c[] __asm__("s_099be74c");
extern const char p099be768[] __asm__("s_099be768");
extern const char p099be784[] __asm__("s_099be784");
extern const char p099be7a8[] __asm__("s_099be7a8");
extern const char p099be7c4[] __asm__("s_099be7c4");
extern const char p099be7e0[] __asm__("s_099be7e0");
extern const char p099be800[] __asm__("s_099be800");
extern const char p099be818[] __asm__("s_099be818");
extern const char p099be834[] __asm__("s_099be834");
extern const char p099be850[] __asm__("s_099be850");
extern const char p099be870[] __asm__("s_099be870");
extern const char p099be88c[] __asm__("s_099be88c");
extern const char p099be8b4[] __asm__("s_099be8b4");
extern const char p099be8d4[] __asm__("s_099be8d4");
extern const char p099be8f4[] __asm__("s_099be8f4");
extern const char p099be914[] __asm__("s_099be914");
extern const char p099be92c[] __asm__("s_099be92c");
extern const char p099be948[] __asm__("s_099be948");
extern const char p099be968[] __asm__("s_099be968");
extern const char p099be984[] __asm__("s_099be984");
extern const char p099be9a4[] __asm__("s_099be9a4");
extern const char p099be9c4[] __asm__("s_099be9c4");
extern const char p099be9e4[] __asm__("s_099be9e4");
extern const char p099bea0c[] __asm__("s_099bea0c");
extern const char p099bea24[] __asm__("s_099bea24");
extern const char p099bea3c[] __asm__("s_099bea3c");
extern const char p099bea50[] __asm__("s_099bea50");
extern const char p099bea60[] __asm__("s_099bea60");
extern const char p099bea80[] __asm__("s_099bea80");
extern const char p099bea9c[] __asm__("s_099bea9c");
extern const char p099beabc[] __asm__("s_099beabc");
extern const char p099beadc[] __asm__("s_099beadc");
extern const char p099beaf4[] __asm__("s_099beaf4");
extern const char p099beb10[] __asm__("s_099beb10");
extern const char p099beb38[] __asm__("s_099beb38");
extern const char p099beb5c[] __asm__("s_099beb5c");
extern const char p099beb7c[] __asm__("s_099beb7c");
extern const char p099beb90[] __asm__("s_099beb90");
extern const char p099beba4[] __asm__("s_099beba4");
extern const char p099bebb8[] __asm__("s_099bebb8");
extern const char p099bebd4[] __asm__("s_099bebd4");
extern const char p099bebe8[] __asm__("s_099bebe8");
extern const char p099bec04[] __asm__("s_099bec04");
extern const char p099bec1c[] __asm__("s_099bec1c");
extern const char p099bec3c[] __asm__("s_099bec3c");
extern const char p099bec58[] __asm__("s_099bec58");
extern const char p099bec74[] __asm__("s_099bec74");
extern const char p099bec94[] __asm__("s_099bec94");
extern const char p099becb0[] __asm__("s_099becb0");
extern const char p099becd0[] __asm__("s_099becd0");
extern const char p099becf0[] __asm__("s_099becf0");
extern const char p099bed10[] __asm__("s_099bed10");
extern const char p099bed38[] __asm__("s_099bed38");
extern const char p099bed50[] __asm__("s_099bed50");
extern const char p099bed6c[] __asm__("s_099bed6c");
extern const char p099bed90[] __asm__("s_099bed90");

class CSPHSMSNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_090f4f90");
};

const char *CSPHSMSNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1007: return p099be6f8;
        case 7: return p099be718;
        case 3: return p099be734;
        case 1: return p099be74c;
        case 2: return p099be768;
        case 5: return p099be784;
        case 6: return p099be7a8;
        case 1003: return p099be7c4;
        case 1001: return p099be7e0;
        case 1002: return p099be800;
        case 1000: return p099be818;
        case 1005: return p099be834;
        case 1006: return p099be850;
        case 2003: return p099be870;
        case 1010: return p099be88c;
        case 1008: return p099be8b4;
        case 1009: return p099be8d4;
        case 2001: return p099be8f4;
        case 2002: return p099be914;
        case 2000: return p099be92c;
        case 2007: return p099be948;
        case 2005: return p099be968;
        case 2006: return p099be984;
        case 2009: return p099be9a4;
        case 2008: return p099be9c4;
        case 2010: return p099be9e4;
        case 1004: return p099bea0c;
        case 2004: return p099bea24;
        case 4: return p099bea3c;
        }
    } else {
        switch (id) {
        case static_cast<int>(0xc0000003u): return p099bea50;
        case static_cast<int>(0x80000006u): return p099bea60;
        case static_cast<int>(0x80000002u): return p099bea80;
        case static_cast<int>(0x80000000u): return p099bea9c;
        case static_cast<int>(0x80000001u): return p099beabc;
        case static_cast<int>(0x80000004u): return p099beadc;
        case static_cast<int>(0x80000005u): return p099beaf4;
        case static_cast<int>(0x8000000au): return p099beb10;
        case static_cast<int>(0x80000008u): return p099beb38;
        case static_cast<int>(0x80000009u): return p099beb5c;
        case static_cast<int>(0xc0000001u): return p099beb7c;
        case static_cast<int>(0xc0000002u): return p099beb90;
        case static_cast<int>(0xc0000000u): return p099beba4;
        case 3: return p099bebb8;
        case static_cast<int>(0xc0000006u): return p099bebd4;
        case static_cast<int>(0xc0000004u): return p099bebe8;
        case static_cast<int>(0xc0000005u): return p099bec04;
        case 1: return p099bec1c;
        case 2: return p099bec3c;
        case 0: return p099bec58;
        case 7: return p099bec74;
        case 5: return p099bec94;
        case 6: return p099becb0;
        case 9: return p099becd0;
        case 8: return p099becf0;
        case 10: return p099bed10;
        case 4: return p099bed38;
        case static_cast<int>(0x80000003u): return p099bed50;
        case static_cast<int>(0x80000007u): return p099bed6c;
        }
    }
    enumFail(enumLock, 8);
    return p099bed90;
}
