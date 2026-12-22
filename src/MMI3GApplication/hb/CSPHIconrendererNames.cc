/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */

void enumFail(void *obj, int line) __asm__("FUN_086fb7b4");
extern char enumLock[] __asm__("d_09cf5e04");
extern const char p09985ed4[] __asm__("s_09985ed4");
extern const char p09985f0c[] __asm__("s_09985f0c");
extern const char p09985f3c[] __asm__("s_09985f3c");
extern const char p09985f68[] __asm__("s_09985f68");
extern const char p09985f94[] __asm__("s_09985f94");
extern const char p09985fc4[] __asm__("s_09985fc4");
extern const char p09985ffc[] __asm__("s_09985ffc");
extern const char p0998602c[] __asm__("s_0998602c");
extern const char p09986058[] __asm__("s_09986058");
extern const char p0998607c[] __asm__("s_0998607c");
extern const char p099860a0[] __asm__("s_099860a0");
extern const char p099860c8[] __asm__("s_099860c8");
extern const char p099860f8[] __asm__("s_099860f8");

class CSPHIconrendererNames {
public:
    const char *name(int id, bool attribute) __asm__("FUN_090516cc");
};

const char *CSPHIconrendererNames::name(int id, bool attribute)
{
    if (attribute) {
        switch (id) {
        case 1002: return p09985ed4;
        case 1000: return p09985f0c;
        case 1001: return p09985f3c;
        case 2001: return p09985f68;
        case 2000: return p09985f94;
        case 2002: return p09985fc4;
        }
    } else {
        switch (id) {
        case static_cast<int>(0x80000002u): return p09985ffc;
        case static_cast<int>(0x80000000u): return p0998602c;
        case static_cast<int>(0x80000001u): return p09986058;
        case 1: return p0998607c;
        case 0: return p099860a0;
        case 2: return p099860c8;
        }
    }
    enumFail(enumLock, 8);
    return p099860f8;
}
