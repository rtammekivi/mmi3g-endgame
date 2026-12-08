/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CBTSingleBasenwEj=0x0807e738 _ZN12CBTSingletonC1Ev=0x08f8897c */

void hbCheckFailed(int line, const char *file, const char *text) __asm__("FUN_0807eea8");

extern const char nameA[] __asm__("s_0993a6e0");
extern const char nameB[] __asm__("s_0993a6ec");
extern const char nameC[] __asm__("s_0993a6f8");
extern const char nameD[] __asm__("s_0993a730");
extern const char fileName[] __asm__("s_0993a704");
extern const char checkText[] __asm__("s_0993a718");

const char *devStateName(int v) __asm__("FUN_08f888e4");
const char *devStateName(int v)
{
    const char *name;
    switch (v) {
    case 0:
        name = nameB;
        break;
    case 1:
        name = nameA;
        break;
    case 2:
        name = nameC;
        break;
    default:
        hbCheckFailed(104, fileName, checkText);
        name = nameD;
        break;
    }
    return name;
}

extern const char nameA2[] __asm__("s_0993a73c");
extern const char nameB2[] __asm__("s_0993a74c");
extern const char nameC2[] __asm__("s_0993a760");
extern const char nameD2[] __asm__("s_0993a768");

const char *devStateName2(int v) __asm__("FUN_08f8893c");
const char *devStateName2(int v)
{
    const char *name;
    switch (v) {
    case 0:
        name = nameB2;
        break;
    case 1:
        name = nameA2;
        break;
    case 2:
        name = nameC2;
        break;
    default:
        name = nameD2;
        break;
    }
    return name;
}

struct CBTSingleBase {
    static void *operator new(unsigned) throw();
};

struct CBTSingleton : CBTSingleBase {
    CBTSingleton();
    int m_0[4];
};

extern CBTSingleton *singletonInstance __asm__("d_09a5c8c4");

CBTSingleton *devSingleton() __asm__("FUN_08f889ec");
CBTSingleton *devSingleton()
{
    if (singletonInstance == 0)
        singletonInstance = new CBTSingleton;
    return singletonInstance;
}

struct CBTRegistry {
    void attach(CBTSingleton *s) __asm__("FUN_08fb2994");
    void add(unsigned code, CBTSingleton *s) __asm__("FUN_08fb2980");
};

void devRegister(CBTRegistry *r, int flag) __asm__("FUN_08f88a2c");
void devRegister(CBTRegistry *r, int flag)
{
    if (r == 0)
        return;
    r->attach(devSingleton());
    if (flag == 1) {
        r->add(0xc0000000, devSingleton());
        r->add(0xc0000001, devSingleton());
        r->add(0xc0000002, devSingleton());
        r->add(0xc0000003, devSingleton());
        r->add(0xc0000004, devSingleton());
        r->add(0xc0000005, devSingleton());
        r->add(0xc0000006, devSingleton());
        r->add(0xc0000007, devSingleton());
        r->add(0xc0000008, devSingleton());
        r->add(0xc0000009, devSingleton());
        r->add(0xc000000a, devSingleton());
        r->add(0xc000000b, devSingleton());
        r->add(0xc000000c, devSingleton());
        r->add(0x80000005, devSingleton());
        r->add(0x8000000b, devSingleton());
    }
}
